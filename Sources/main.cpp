// Irokira, shiny counter for Pokemon Ultra Sun / Ultra Moon (1.0 and update 1.2)
// Counts wild encounters automatically, shows the shiny odds and the SOS chain.
// Not a cheat: Pokemon and save data are only read. What it changes in the game:
// waiting for the screen refresh (FixFlicker), hiding the shortcuts (HookPad),
// freeing the radio for OBS (HookUds), noticing the shiny animation (HookRare) and, in the emulator only, exiting (HookAppJump).

#include <3ds.h>
#include "CTRPluginFramework.hpp"
#include "pk7.hpp"
#include "species_de.hpp"
#include "species_en.hpp"
#include "hunt.hpp"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <fcntl.h>
#include "csvc.h"
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string>
#include <vector>

// Azahar crashes on a soft reset if a plugin has asked to be notified about
// memory changes: it keeps using the old handle in the new system
// (PLG_LDR::OnMemoryChanged, as of 2127.1.1). In the emulator CTRPF therefore
// gets a timer instead and rereads the memory regions twice per second.
// Only matters if ExitAfterJump (below) misses its time window.
// shortcut: both can go once Azahar fixes the bug
extern "C" Result __real_svcControlProcess(Handle process, ProcessOp op, u32 varg2, u32 varg3);
extern "C" Result __wrap_svcControlProcess(Handle process, ProcessOp op, u32 varg2, u32 varg3)
{
    if (op != PROCESSOP_GET_ON_MEMORY_CHANGE_EVENT || !CTRPluginFramework::System::IsCitra())
        return __real_svcControlProcess(process, op, varg2, varg3);

    Handle *timer = (Handle *)varg2;
    Result res = svcCreateTimer(timer, RESET_ONESHOT);
    if (R_SUCCEEDED(res))
        res = svcSetTimer(*timer, 500000000, 500000000);
    return res;
}

namespace CTRPluginFramework
{
    #include "ui.hpp"
    using namespace hunt;
    using ui::T;

    // ---------------------------------------------------------------
    // Memory addresses for USUM 1.2 (from PokeReader by zaksabeast)
    // ---------------------------------------------------------------
    static const u32 ADDR_WILD       = 0x3002F9A0; // battle slots, 484 bytes each, PK7 first
    static const u32 WILD_STRIDE     = 484;
    static const u32 WILD_SLOTS      = 4;
    static const u32 ADDR_SOS_HELPER = 0x30039888; // last helper that was called, PK7 (from 3DSShinyHunter)
    static const u32 ADDR_SOS_CHAIN  = 0x300397F9; // u8
    static const u32 ADDR_BATTLE     = 0x30000158; // u32 0x40001 and u8 3 at +0x28: in battle (from AlolanCTRPluginFramework)
    static const u32 ADDR_KEY_ITEMS  = 0x33011FE0; // key items, one u32 each: bits 0-9 number, 10-19 amount
    static const u32 KEY_ITEMS = 198, SHINY_CHARM = 632;
    static const u32 ADDR_TRAINER_ID = 0x33012818; // u32 TID/SID, 0 until a save is loaded

    static u8   g_pc[4] = {0};       // address of the PC for OBS, 0 = not entered yet
    static bool g_obsWanted = false; // "Send to OBS", stays on across restarts
    static bool g_obsKnown = false;  // has sent before, so no message on every start

    static const char *SAVE_DIR  = "/luma/plugins/Irokira";
    static const char *SAVE_FILE = "/luma/plugins/Irokira/hunts.txt";
    static const char *SAVE_TMP  = "/luma/plugins/Irokira/hunts.new";
    static const char *FIND_FILE = "/luma/plugins/Irokira/finds.txt";
    static const char *LOG_FILE  = "/luma/plugins/Irokira/log.txt";

    // Start log, shows how far the plugin gets
    static void Log(const std::string &msg, bool fresh = false)
    {
        Directory dir;
        Directory::Open(dir, SAVE_DIR, true);
        dir.Close();
        File f;
        int mode = File::RWC | (fresh ? File::TRUNCATE : File::APPEND);
        if (File::Open(f, LOG_FILE, mode) != 0)
            return;
        f.WriteLine(msg);
        f.Flush();
        f.Close();
    }

    // ---------------------------------------------------------------
    // Data
    // ---------------------------------------------------------------
    static std::vector<std::string> TypeNames(void)
    {
        return {T("Wilde Begegnungen", "Wild encounters"), T("SOS-Kette", "SOS chain"), T("Soft-Reset", "Soft reset"), T("Eier (Masuda)", "Eggs (Masuda)")};
    }

    static std::vector<Hunt> g_hunts;
    static int  g_active = -1;
    static int  g_overlayMode = 1;  // 0 = off, 1 = flat bar, 2 = big number
    static int  g_corner = 0;       // 0 = top left (free in battle), 1 = top right, 2 = bottom left, 3 = bottom right
    static bool g_paused = false;
    static MenuEntry *g_counter = nullptr;
    static bool g_lastHit = true;   // was the last encounter the target? Needed for -1
    static bool g_memOk = false;
    static bool g_rightVersion = false; // game with update 1.2
    static bool g_saveLocked = false; // hunts.txt could not be read, do not overwrite it
    static bool g_charm = false;    // Shiny Charm in the bag
    static bool g_ingame = false;   // save loaded? No counter before that (it flickers while loading)

    static u32  g_seen[16] = {0};   // encryption constants seen last
    static int  g_seenPos = 0;
    static u16  g_lastSpecies = 0;
    static SosChain g_chain;        // for the counter and the odds
    static u8   g_lastChain = 0;    // chain the last encounter was counted with. Needed for -1

    static Veil g_veil;             // hides a shiny until the player can see it
    static bool g_findLost = false; // archive not written, reported once the shiny is visible

    static Hunt *Active(void)
    {
        if (g_active < 0 || g_active >= (int)g_hunts.size())
            return nullptr;
        return &g_hunts[g_active];
    }

    static u64 Now(void) { return osGetTime() / 1000; }

    // Time before a break does not count as hunting time
    static void SetPaused(bool paused)
    {
        g_paused = paused;
        if (Hunt *h = Active())
            h->last = 0;
    }

    static void Activate(int hunt)
    {
        g_active = hunt;
        g_lastHit = true;
        g_lastChain = 0;
        g_veil.on = false;
        SetPaused(false);
    }

    static const char *SpeciesName(u16 s)
    {
        return s < 808 ? T(SPECIES_DE[s], SPECIES_EN[s]) : "?";
    }

    // Accepts both languages
    static u16 FindSpecies(const std::string &name)
    {
        u16 s = hunt::FindSpecies(SPECIES_DE, 808, name);
        return s ? s : hunt::FindSpecies(SPECIES_EN, 808, name);
    }

    // ---------------------------------------------------------------
    // Save / load (text file, one hunt per line)
    // active=<n>
    // Hunts: see ToLine in hunt.hpp
    // ---------------------------------------------------------------
    // "end" in the last line shows that the file was written completely
    static bool WriteHunts(const char *path)
    {
        File f;
        if (File::Open(f, path, File::RWC | File::TRUNCATE) != 0)
            return false;

        char line[160];
        snprintf(line, sizeof(line), "active=%d", g_active);
        bool ok = f.WriteLine(line) == 0;
        snprintf(line, sizeof(line), "display=%d", g_overlayMode);
        ok &= f.WriteLine(line) == 0;
        snprintf(line, sizeof(line), "corner=%d", g_corner);
        ok &= f.WriteLine(line) == 0;
        ok &= f.WriteLine(ui::g_english ? "language=en" : "language=de") == 0;
        snprintf(line, sizeof(line), "obs=%d", !g_obsWanted ? 0 : g_obsKnown ? 2 : 1);
        ok &= f.WriteLine(line) == 0;
        snprintf(line, sizeof(line), "pc=%u.%u.%u.%u", g_pc[0], g_pc[1], g_pc[2], g_pc[3]);
        ok &= f.WriteLine(line) == 0;
        for (const Hunt &h : g_hunts)
            ok &= f.WriteLine(ToLine(h)) == 0;
        ok &= f.WriteLine("end") == 0;
        ok &= f.Flush() == 0;
        f.Close();
        return ok;
    }

    // Reports a failure at every save, so about once per encounter: until it works again,
    // the counts are lost when the game ends
    static void SaveFailed(void)
    {
        Log("saving failed");
        OSD::Notify(T("Irokira: Speichern fehlgeschlagen! SD-Karte gesperrt oder voll?", "Irokira: saving failed! SD card locked or full?"), Color::Red);
    }

    // First the copy, then the original: one of them is always complete. Deleting or
    // renaming is no option, the plugin watcher of Nexus3DS would ask every time
    static void Save(void)
    {
        if (g_saveLocked)
            return;
        Directory dir;
        Directory::Open(dir, SAVE_DIR, true);
        dir.Close();
        if (!WriteHunts(SAVE_TMP) || !WriteHunts(SAVE_FILE))
            SaveFailed();
    }

    static std::string ReadText(const char *path)
    {
        File f;
        if (File::Open(f, path, File::READ) != 0)
            return "";
        u64 size = f.GetSize();
        std::string text(size > 64 * 1024 ? 0 : size, '\0');
        if (!text.empty() && f.Read(&text[0], size) != 0)
            text.clear();
        f.Close();
        return text;
    }

    // All shinies seen, append only
    static bool Archive(const std::string &line)
    {
        File f;
        if (File::Open(f, FIND_FILE, File::RWC | File::APPEND) != 0)
            return false;
        bool ok = f.WriteLine(line) == 0;
        ok &= f.Flush() == 0;
        f.Close();
        return ok;
    }

    static bool IsComplete(const std::string &text)
    {
        return text.size() >= 4 && text.compare(text.size() - 4, 4, "end\n") == 0;
    }

    static void Load(void)
    {
        g_hunts.clear();
        g_active = -1;

        std::string text = ReadText(SAVE_FILE);
        if (!IsComplete(text))
        {
            std::string copy = ReadText(SAVE_TMP);
            if (IsComplete(copy) || text.empty())
                text = copy;
        }

        g_saveLocked = text.empty() && File::Exists(SAVE_FILE) == 1;
        if (g_saveLocked)
            Log("cannot read hunts.txt, will not overwrite it");

        size_t pos = 0;
        while (pos < text.size())
        {
            size_t end = text.find('\n', pos);
            if (end == std::string::npos)
                end = text.size();
            std::string line = text.substr(pos, end - pos);
            pos = end + 1;
            if (!line.empty() && line.back() == '\r')
                line.pop_back();
            if (line.empty())
                continue;

            if (line.compare(0, 7, "active=") == 0)
            {
                g_active = atoi(line.c_str() + 7);
                continue;
            }
            if (line.compare(0, 8, "display=") == 0)
            {
                g_overlayMode = atoi(line.c_str() + 8) % 3;
                continue;
            }
            unsigned pc[4];
            if (sscanf(line.c_str(), "pc=%u.%u.%u.%u", &pc[0], &pc[1], &pc[2], &pc[3]) == 4)
            {
                for (int i = 0; i < 4; i++)
                    g_pc[i] = (u8)pc[i];
                continue;
            }
            if (line.compare(0, 4, "obs=") == 0)
            {
                g_obsWanted = line[4] == '1' || line[4] == '2';
                g_obsKnown = line[4] == '2';
                continue;
            }
            if (line.compare(0, 9, "language=") == 0)
            {
                ui::g_english = line.compare(9, 2, "en") == 0;
                continue;
            }
            if (line.compare(0, 7, "corner=") == 0)
            {
                g_corner = atoi(line.c_str() + 7) & 3;
                continue;
            }

            Hunt h;
            if (FromLine(line, h, 808))
                g_hunts.push_back(h);
        }
        if (g_active >= (int)g_hunts.size())
            g_active = g_hunts.empty() ? -1 : 0;
    }

    // ---------------------------------------------------------------
    // Detect encounters
    // ---------------------------------------------------------------
    static bool Seen(u32 ec)
    {
        for (u32 s : g_seen)
            if (s == ec)
                return true;
        return false;
    }

    static void Remember(u32 ec)
    {
        g_seen[g_seenPos] = ec;
        g_seenPos = (g_seenPos + 1) % 16;
    }

    // By hand: +1 counts as the target, -1 takes back the last encounter
    static void CountByHand(Hunt &h, bool up)
    {
        if (up)
            CountUp(h, g_lastChain = g_chain.length, true, Now());
        else
            CountDown(h, g_lastChain, g_lastHit);
        g_lastHit = true;
        Save();
    }

    static void OnEncounter(const pk7::Info &info)
    {
        g_lastSpecies = info.species;
        Hunt *h = Active();
        if (!h || g_paused || !AutoCount(*h, info.species))
        {
            if (info.shiny)
            {
                g_findLost |= !Archive(FindLine(DateText(Now()), SpeciesName(info.species), nullptr));
                g_veil.Hide(h ? *h : Hunt());
                Log("shiny hidden");
            }
            return;
        }

        g_lastHit = IsTarget(*h, info.species);
        CountUp(*h, g_lastChain = g_chain.length, g_lastHit, Now());

        if (info.shiny)
        {
            g_findLost |= !Archive(FindLine(DateText(Now()), SpeciesName(info.species), h));
            g_veil.Hide(*h);
            Log("shiny hidden");
            FoundShiny(*h, info.species);
        }
        Save();
    }

    // Shiny Charm in the bag? Keeps the old state until the bag is loaded
    static void CheckCharm(void)
    {
        const u32 *items = (const u32 *)ADDR_KEY_ITEMS;
        if (!items[0])
            return;
        g_charm = false;
        for (u32 i = 0; i < KEY_ITEMS && items[i]; i++)
            g_charm |= (items[i] & 0x3FF) == SHINY_CHARM && (items[i] >> 10 & 0x3FF);
        if (Hunt *h = Active())
            h->charm = g_charm;
    }

    // Strings that are only there with update 1.2 (from PokeReader)
    // 12 = update 1.2, 10 = no update, 0 = unknown. The same key sits 0x1518 bytes
    // earlier in 1.0 (found by comparing both versions of Ultra Sun in Azahar)
    static int GameVersion(void)
    {
        for (u32 shift : {0u, 0x1518u})
        {
            const u32 sun = 0x3E5884 - shift, moon = 0x3E5888 - shift;
            if (Process::CheckAddress(moon + 15, MEMPERM_READ)
                && (memcmp((const void *)sun, "fnCAH3KrGIl9dgSd", 16) == 0 || memcmp((const void *)moon, "b3Gq6LF6EqE1bvKy", 16) == 0))
                return shift ? 10 : 12;
        }
        return 0;
    }

    static bool InBattle(void)
    {
        u32 state = 0;
        u8 sub = 0;
        return Process::Read32(ADDR_BATTLE, state) && state == 0x40001
            && Process::Read8(ADDR_BATTLE + 0x28, sub) && sub == 3;
    }

    // CoreParam::IsRare. The battle asks it in three places. Two of them decide whether the
    // sparkle animation starts and are recognized by the code after the call, because the
    // battle module is loaded to a different address every time. Addresses: update 1.2
    static u32 IS_RARE = 0x3239F4;
    static Hook g_rareHook;
    static volatile bool g_sparkle = false;

    static u32 OnIsRare(void *pokemon)
    {
        const u32 *ret = (const u32 *)__builtin_return_address(0);
        const u32 rare = HookContext::GetCurrent().OriginalFunction<u32>(pokemon);
        if (rare && ret[0] == 0xE3500000 && (ret[1] == 0x13A05001 || (ret[2] == 0x0A000002 && ret[3] == 0xE0840005)))
            g_sparkle = true;
        return rare;
    }

    static void HookRare(void)
    {
        const u32 *code = (const u32 *)IS_RARE;
        const bool on = code[0] == 0xE92D4070 && code[2] == 0xE590000C
                     && g_rareHook.InitializeForMitm(IS_RARE, (u32)OnIsRare).Enable() == HookResult::Success;
        Log(on ? "shiny hook on" : "shiny hook missing, shinies show after the battle");
    }

    static void ScanBattle(void)
    {
        u8 chain = 0;
        Process::Read8(ADDR_SOS_CHAIN, chain);
        const bool inBattle = InBattle();
        g_chain.Update(inBattle, chain);
        const bool hidden = g_veil.on, sparkle = g_sparkle;
        g_sparkle = false;
        g_veil.Update(inBattle);
        if (sparkle)
            g_veil.on = false;
        if (hidden && !g_veil.on)
            Log(sparkle ? "shiny shown: animation" : "shiny shown: battle over");
        if (g_findLost && !g_veil.on)
        {
            g_findLost = false;
            SaveFailed();
        }

        u8 buf[pk7::STORED_SIZE];
        static u32 last[WILD_SLOTS + 1]; // old Pokemon stay in memory
        for (u32 slot = 0; slot <= WILD_SLOTS; slot++) // the last slot is the SOS helper
        {
            memcpy(buf, (const void *)(slot < WILD_SLOTS ? ADDR_WILD + slot * WILD_STRIDE : ADDR_SOS_HELPER), sizeof(buf));
            pk7::Info info;
            if (!pk7::Parse(buf, info))
                continue;
            if (info.ec == last[slot])
                continue;
            last[slot] = info.ec;
            if (Seen(info.ec))
                continue;
            Remember(info.ec);
            // Wild Pokemon carry the player's trainer ID, those of trainers do not
            u32 own = 0;
            Process::Read32(ADDR_TRAINER_ID, own);
            static int logged = 0;
            if (logged < 20)
            {
                logged++;
                Log(Utils::Format("battle: slot %u, species %u, %s", (unsigned)slot, (unsigned)info.species,
                                  info.id == own ? "wild" : "trainer"));
            }
            if (info.id != own)
                continue;
            if (slot == 0) // a new battle, so the last one is over
                g_veil.on = false;
            g_chain.Encounter(slot == WILD_SLOTS, chain);
            OnEncounter(info);
        }
    }

    static void SwitchHunt(MenuEntry *entry);

    static std::string OddsText(const Hunt &h)
    {
        return Utils::Format("1/%d", (int)(1.0 / ShinyChance(h, g_chain.length) + 0.5));
    }

    static std::string PercentText(const Hunt &h)
    {
        std::string s = Utils::Format("%.1f", (1.0 - h.miss) * 100.0);
        if (ui::g_english)
            return s + "%";
        s[s.size() - 2] = ',';
        return s + " %";
    }

    static std::string PaceText(const Hunt &h)
    {
        return Pace(h) ? Utils::Format(T("%lu/Std.", "%lu/h"), (unsigned long)Pace(h)) : "";
    }

    static std::string TimeText(const Hunt &h)
    {
        return Pace(h) ? Utils::Format(T("%lu:%02lu Std.", "%lu:%02lu h"), (unsigned long)(h.seconds / 3600), (unsigned long)(h.seconds / 60 % 60)) : "";
    }

    // Only what differs from the big number
    static std::string ProgressText(const Hunt &h)
    {
        std::string s;
        if (h.target && h.hits != h.count)
            s = Utils::Format(T("Alle %lu", "All %lu"), (unsigned long)h.count);
        if (h.phase > 1)
            s += (s.empty() ? "" : "  ") + Utils::Format("Phase %lu: %lu", (unsigned long)h.phase, (unsigned long)(h.count - h.phaseStart));
        return s;
    }

    // Button panel on the touch screen, the game is paused meanwhile
    static void OpenPanel(void)
    {
        int  action = ui::NONE;
        bool wasDown = true;    // react only after the first release
        int  drawn = -1;        // pressed button drawn last

        Process::Pause(false);
        while (action != ui::HUNTS && action != ui::OPTIONS && action != ui::BACK)
        {
            Controller::Update();
            bool down = Touch::IsDown();
            UIntVector pos = Touch::GetPosition();
            int pressed = down ? ui::Hit(pos.x, pos.y) : (int)ui::NONE;
            action = down && !wasDown ? pressed : (int)ui::NONE;
            wasDown = down;
            if (Controller::IsKeyPressed(Key::B))
                action = ui::BACK;

            Hunt *h = Active();
            if (action == ui::PAUSE)
                SetPaused(!g_paused);
            else if (h && (action == ui::PLUS || action == ui::MINUS))
                CountByHand(*h, action == ui::PLUS);

            // draw only on changes; every action also changes the pressed button
            if (pressed != drawn)
            {
                const Hunt v = h ? g_veil.View(*h) : Hunt();
                ui::Panel(OSD::GetBottomScreen(), h ? v.name : T("Keine Jagd", "No hunt"), Shown(v),
                          h ? OddsText(v) : "", h ? PercentText(v) + T(" erwartet", " by now") : "",
                          h ? PaceText(v) : "", h ? TimeText(v) : "", h ? ProgressText(v) : "", g_paused, pressed);
                OSD::SwapBuffers();
                drawn = pressed;
            }
            Sleep(Milliseconds(16));
        }
        // Wait for the release and another 100 ms: the game also reads the last
        // 8 inputs, otherwise the tap ends up there
        for (int up = 0; up < 6; up++)
        {
            Sleep(Milliseconds(16));
            Controller::Update();
            if (Touch::IsDown() || Controller::IsKeyDown(Key::B))
                up = -1;
        }
        Process::Play();

        if (action == ui::HUNTS)
        {
            // Stay paused from the list to the keyboard. Otherwise the game only runs for a
            // moment in between, and the screens flicker between the two windows
            Process::Pause(false);
            SwitchHunt(nullptr);
            Process::Play();
        }
        else if (action == ui::OPTIONS)
            PluginMenu::ForceOpen();
    }

    // Runs every frame while the entry "Counter active" is on
    static void CounterLoop(MenuEntry *entry)
    {
        static u32 frame = 0;
        static u32 panelIn = 0;

        // Wait a moment in case R follows: L + R + Start is the soft reset of the game
        if (Controller::IsKeyDown(Key::R))
            panelIn = 0;
        else if (panelIn && --panelIn == 0)
            OpenPanel();

        // Shortcuts: hold L + D-Pad
        if (Controller::IsKeyDown(Key::L))
        {
            Hunt *h = Active();
            if (Controller::IsKeyPressed(Key::DPadDown))
            {
                g_overlayMode = (g_overlayMode + 1) % 3;
                Save();
            }
            else if (Controller::IsKeyPressed(Key::DPadUp))
            {
                SetPaused(!g_paused);
                OSD::Notify(g_paused ? T("Zaehlen pausiert", "Counting paused") : T("Zaehlen laeuft", "Counting"));
            }
            else if (h && Controller::IsKeyPressed(Key::DPadRight))
                CountByHand(*h, true);
            else if (h && Controller::IsKeyPressed(Key::DPadLeft))
                CountByHand(*h, false);
            else if (g_ingame && Controller::IsKeyPressed(Key::Start) && !Controller::IsKeyDown(Key::R))
                panelIn = 6;
        }

        ++frame;
        // The game memory may still be missing at the start: check again regularly
        if (!g_memOk && (frame % 60) == 0)
            g_memOk = Process::CheckAddress(ADDR_WILD, MEMPERM_READ)
                   && Process::CheckAddress(ADDR_SOS_HELPER + pk7::STORED_SIZE - 1, MEMPERM_READ);

        // Save loaded? Only then show the counter
        if ((frame % 30) == 0)
        {
            u32 tid = 0;
            g_ingame = Process::CheckAddress(ADDR_TRAINER_ID, MEMPERM_READ)
                    && Process::Read32(ADDR_TRAINER_ID, tid) && tid != 0;
            if (g_ingame)
                CheckCharm(); // same memory block as the trainer ID
        }

        if (g_memOk && g_rightVersion && (frame % 6) == 0)
            ScanBattle();
    }

    // ---------------------------------------------------------------
    // Counter on the top screen
    // ---------------------------------------------------------------
    static std::string StatusLine(const Hunt &h)
    {
        std::string s = h.name + Utils::Format("  %lu", (unsigned long)Shown(h));
        if (h.type == TYPE_SOS)
            s += Utils::Format(T("  K%u", "  C%u"), (unsigned)g_chain.length);
        s += "  " + OddsText(h);
        if (!ProgressText(h).empty())
            s += "  " + ProgressText(h);
        if (g_paused)
            s += "  ||";
        return s;
    }

    static std::string ShinyLine(const Hunt &h)
    {
        return Utils::Format(T("Shiny %s\nbei %lu", "Shiny %s\nat %lu"), SpeciesName(h.shinySpecies), (unsigned long)h.shinyAt);
    }

    static bool DrawOverlay(const Screen &screen)
    {
        // without the update the trainer ID is elsewhere, so do not wait for a save
        if (!screen.IsTop || (g_rightVersion && !g_ingame) || !g_counter->IsActivated() || g_overlayMode == 0)
            return false;

        const Hunt *h = Active();
        const Hunt view = h ? g_veil.View(*h) : Hunt();
        if (h)
            h = &view;
        std::vector<std::string> lines;

        if (!g_rightVersion)
            lines.push_back(T("Irokira: Spielversion unbekannt (1.0 oder 1.2 nötig)", "Irokira: unknown game version (needs 1.0 or 1.2)"));
        else if (!g_memOk)
            lines.push_back(T("Irokira: Speicher nicht lesbar", "Irokira: memory not readable"));
        else if (g_saveLocked)
            lines.push_back(T("Irokira: hunts.txt nicht lesbar, Spiel neu starten", "Irokira: cannot read hunts.txt, restart the game"));
        else if (!h)
            lines.push_back(T("Irokira: keine Jagd (L + Start)", "Irokira: no hunt (L + Start)"));
        else
        {
            const Color &color = h->shinyAt ? ui::GOLD : Color::White;
            const std::string chain = h->type == TYPE_SOS ? Utils::Format(T("Kette %u", "Chain %u"), (unsigned)g_chain.length) : "";
            const std::string odds = g_paused ? T("Pause", "Paused") : OddsText(*h);
            if (g_overlayMode == 2)
                ui::Counter(screen, g_corner, Ascii(h->name), Shown(*h), g_paused || chain.empty() ? odds : chain + "  " + odds,
                            ProgressText(*h), 1.0 - h->miss, color);
            else
                ui::Strip(screen, g_corner, chain.empty() ? Ascii(h->name) : chain, Shown(*h), odds,
                          h->shinyAt ? Ascii(ShinyLine(*h)) : ProgressText(*h), 1.0 - h->miss, h->shinyAt != 0);
            return true;
        }

        // Linux font: 6 x 10 pixels per character
        const u32 cw = 6, lh = 10, pad = 2, margin = 3;
        u32 maxLen = 0;
        for (std::string &l : lines)
        {
            if (l.size() > 65) // no more fits on the screen
                l.resize(65);
            if (l.size() > maxLen)
                maxLen = l.size();
        }
        u32 w = maxLen * cw + pad * 2;
        u32 hgt = lines.size() * lh + pad * 2;

        u32 x = (g_corner & 1) ? 400 - margin - w : margin;
        u32 y = (g_corner & 2) ? 240 - margin - hgt : margin;

        const Color bg(16, 16, 20);
        const Color fg = Color(170, 170, 180);
        screen.DrawRect(x, y, w, hgt, bg);
        for (size_t i = 0; i < lines.size(); i++)
            screen.Draw(lines[i], x + pad, y + pad + i * lh, fg, bg);
        return true;
    }

    // ---------------------------------------------------------------
    // OBS: values via UDP to the PC, where obs/receiver.py is running
    // ---------------------------------------------------------------
    static const u16 OBS_PORT = 5005;

    static const MemOp OBS_MEM_ALLOC = (MemOp)(MEMOP_REGION_SYSTEM | MEMOP_ALLOC);
    static const MemOp OBS_MEM_FREE  = (MemOp)(MEMOP_REGION_SYSTEM | MEMOP_FREE);

    // svcCreateMemoryBlock rejects the plugin's memory (E0A01BF5). So this uses its
    // own block in the heap area, far above the game's heap, like minisoc in Nexus3DS
    static const u32 SOC_ADDR = 0x0FF00000, SOC_SIZE = 0x20000;
    static MenuEntry *g_obs = nullptr;
    static bool g_socOn = false;
    static int  g_sock = -1;
    static bool g_acOn = false;
    static Handle g_acEvent = 0;
    static bool g_ndmOn = false;
    static int  g_acTries = 0;
    static volatile bool g_exit = false;
    static u32  g_obsFrame = 0;
    static bool g_obsSent = false, g_obsFailed = false;

    // At the start the game claims the radio for nearby players, then the 3DS
    // refuses Wi-Fi (003-4199). While OBS is on, the game therefore gets the answer
    // it would also get with Wi-Fi turned off. Addresses: update 1.2
    static u32 UDS_INIT = 0x260F68, UDS_STATE = 0x261020, UDS_WIFI_OFF = 0x261028;
    static Hook g_udsHook;
    static bool g_udsHooked = false;

    static u32 OnUdsInit(u32 a, u32 b, u32 c, u32 d)
    {
        if (g_obsWanted)
            return *(u32 *)UDS_WIFI_OFF;
        return HookContext::GetCurrent().OriginalFunction<u32>(a, b, c, d);
    }

    static void HookUds(void)
    {
        if (*(u32 *)UDS_INIT == 0xE92D47F0 && *(u32 *)UDS_WIFI_OFF == 0xC8A113EA)
            g_udsHooked = g_udsHook.InitializeForMitm(UDS_INIT, (u32)OnUdsInit).Enable() == HookResult::Success;
        Log(g_udsHooked ? "radio hook on" : "radio hook missing");
    }

    // L + D-Pad and L + Start belong to the plugin. The game reads its buttons in
    // two places (list and current state, 16 bytes each: held, pressed, released,
    // Circle Pad), there they are removed until they are released.
    // With R, Start stays visible: L + R + Start is the soft reset.
    // After a plugin window this applies to all buttons, otherwise the game would
    // also get the A that confirmed something there
    static u32 PAD_LIST = 0x17A108, PAD_LATEST = 0x179FD8;
    static Hook g_padListHook, g_padLatestHook;

    static volatile bool g_swallowList = false, g_swallowLatest = false;

    static void OnPause(bool paused)
    {
        if (!paused)
            g_swallowList = g_swallowLatest = true;
    }

    static void HidePad(u32 &hidden, u32 *pad)
    {
        const u32 hold = pad[0];
        u32 mask = hidden;
        if ((hold & KEY_L) && !(hold & KEY_R) && g_counter && g_counter->IsActivated())
            mask |= hold & (KEY_DUP | KEY_DDOWN | KEY_DLEFT | KEY_DRIGHT | KEY_START);
        if (hold & KEY_R)
            mask &= ~KEY_START;
        hidden = mask & hold;
        for (int i = 0; i < 3; i++)
            pad[i] &= ~mask;
    }

    static u32 OnPadList(u32 self, u32 *list, s32 *num, s32 max)
    {
        static u32 hidden = 0;
        u32 ret = HookContext::GetCurrent().OriginalFunction<u32>(self, list, num, max);
        if (*num > 0 && g_swallowList)
        {
            g_swallowList = false;
            hidden = list[0]; // what is still being held
            memset(list, 0, *num * 16);
            return ret;
        }
        for (s32 i = *num - 1; i >= 0; i--) // the newest entry comes first
            HidePad(hidden, list + i * 4);
        return ret;
    }

    static u32 OnPadLatest(u32 self, u32 *pad)
    {
        static u32 hidden = 0;
        u32 ret = HookContext::GetCurrent().OriginalFunction<u32>(self, pad);
        if (g_swallowLatest)
        {
            g_swallowLatest = false;
            hidden = pad[0];
        }
        HidePad(hidden, pad);
        return ret;
    }

    static void HookPad(void)
    {
        const u32 *list = (const u32 *)PAD_LIST, *latest = (const u32 *)PAD_LATEST;
        bool ok = list[0] == 0xE92D47F0 && list[1] == 0xE24DD008 && list[2] == 0xE1A07000
            && latest[0] == 0xE92D4070 && latest[1] == 0xE1A05000 && latest[2] == 0xE24DD018
            && g_padListHook.InitializeForMitm(PAD_LIST, (u32)OnPadList).Enable() == HookResult::Success
            && g_padLatestHook.InitializeForMitm(PAD_LATEST, (u32)OnPadLatest).Enable() == HookResult::Success;
        if (ok)
            Process::OnPauseResume = OnPause;
        Log(ok ? "button hook on" : "button hook missing");
    }

    // Soft reset in Azahar: the emulator carries "plugin loaded" over to the new
    // system and therefore does not load it again, unless the game has exited
    // before. Azahar only performs the reset after all cores had their turn: core 0
    // triggers it, the thread on core 1 sees the reply in the command buffer and
    // exits the game within the same round.
    static u32 APT_JUMP = 0x27DE90, APT_JUMP_CMD = 0x27DEEC;
    static Hook g_jumpHook;
    static Handle g_jumpEvent;
    static volatile u32 *volatile g_jumpReply = nullptr;
    static volatile bool g_jumpWatched = false;
    static u32 g_jumpStack[0x100] __attribute__((aligned(8)));

    static void ExitAfterJump(void *)
    {
        svcWaitSynchronization(g_jumpEvent, U64_MAX);
        g_jumpWatched = true;
        while (*g_jumpReply != 0x00320040) {} // reply to DoApplicationJump
        svcExitProcess();
    }

    static u32 OnAppJump(u32 a, u32 b, u32 c, u32 d)
    {
        g_jumpReply = getThreadCommandBuffer();
        *g_jumpReply = 0;
        svcSignalEvent(g_jumpEvent);
        for (int i = 0; i < 100 && !g_jumpWatched; i++)
            svcSleepThread(1000000);
        return HookContext::GetCurrent().OriginalFunction<u32>(a, b, c, d);
    }

    static void HookAppJump(void)
    {
        if (!System::IsCitra())
            return;
        Handle thread;
        bool ok = *(u32 *)APT_JUMP == 0xE92D4070 && *(u32 *)APT_JUMP_CMD == 0x00320084
            && R_SUCCEEDED(svcCreateEvent(&g_jumpEvent, RESET_ONESHOT))
            && R_SUCCEEDED(svcCreateThread(&thread, ExitAfterJump, 0, g_jumpStack + 0x100, 0x30, 1))
            && g_jumpHook.InitializeForMitm(APT_JUMP, (u32)OnAppJump).Enable() == HookResult::Success;
        Log(ok ? "reset hook on" : "reset hook missing");
    }

    static bool UdsBusy(void) { return g_udsHooked && *(u8 *)(*(u32 *)UDS_STATE + 2) != 0; }

    static void ObsStop(void)
    {
        if (g_sock >= 0)
            close(g_sock);
        g_sock = -1;
        if (g_acOn)
            acExit(); // also drops the connection we requested
        if (g_acEvent)
            svcCloseHandle(g_acEvent);
        if (g_ndmOn)
        {
            NDMU_LeaveExclusiveState();
            ndmuExit();
        }
        g_acOn = g_ndmOn = false;
        g_acEvent = 0;
        g_acTries = 0;
        g_obsFrame = 0;
        g_obsSent = false;
        if (!g_socOn)
            return;
        Result res = socExit();
        g_socOn = false;
        u32 mem;
        svcControlMemoryUnsafe(&mem, SOC_ADDR, SOC_SIZE, OBS_MEM_FREE, (MemPerm)0);
        Log(Utils::Format("OBS: off, socExit %08lX", (unsigned long)res));
    }

    // Runs every frame: CTRPF no longer calls ObsLoop once it is turned off, but the
    // network has to be freed so that the game can go online again
    static void ObsStopIfOff(void)
    {
        if (g_exit)
            return;
        bool on = g_obs->IsActivated();
        if (on != g_obsWanted)
        {
            g_obsWanted = on;
            g_obsKnown = g_obsFailed = false;
            Save();
        }
        if (g_socOn && !on)
            ObsStop();
    }

    // Also free it on exit and soft reset, otherwise the network keeps holding
    // memory of the game
    static void OnEvent(Process::Event event)
    {
        if (event != Process::Event::EXIT)
            return;
        g_exit = true;
        if (g_socOn)
        {
            Sleep(Milliseconds(50)); // let a running ObsLoop finish
            ObsStop();
        }
        Log("exit");
    }

    static void RequestWifi(void)
    {
        if (g_acTries == 1 && R_SUCCEEDED(ndmuInit())) // second try: priority over StreetPass
        {
            g_ndmOn = true;
            Result ndm = NDMU_EnterExclusiveState(NDM_EXCLUSIVE_STATE_INFRASTRUCTURE);
            Log(Utils::Format("OBS: priority %08lX", (unsigned long)ndm));
        }
        static acuConfig config;
        Result res = ACU_CreateDefaultConfig(&config);
        if (R_SUCCEEDED(res))
            res = ACU_SetNetworkArea(&config, 2);
        if (R_SUCCEEDED(res))
            res = ACU_SetAllowApType(&config, AC_AP_TYPE_SLOT1 | AC_AP_TYPE_SLOT2 | AC_AP_TYPE_SLOT3);
        if (R_SUCCEEDED(res))
            res = ACU_SetRequestEulaVersion(&config);
        if (R_SUCCEEDED(res))
            res = svcCreateEvent(&g_acEvent, RESET_STICKY);
        if (R_SUCCEEDED(res))
            res = ACU_ConnectAsync(&config, g_acEvent);
        g_acTries++;
        Log(Utils::Format("OBS: Wi-Fi requested %08lX", (unsigned long)res));
        if (!g_obsKnown)
            OSD::Notify(T("OBS: verbinde mit WLAN ...", "OBS: connecting to Wi-Fi ..."));
    }

    // Wi-Fi is often disconnected in the game, then there is no socket: request a
    // connection and try again every two seconds
    static void ObsOpen(u32 tries)
    {
        int s = socket(AF_INET, SOCK_DGRAM, 0);
        int err = s < 0 ? errno : 0;
        g_sock = s < 0 ? -1 : s;
        if (g_sock >= 0) // a real 3DS rejects MSG_DONTWAIT when sending (errno 95)
            fcntl(g_sock, F_SETFL, fcntl(g_sock, F_GETFL, 0) | O_NONBLOCK);

        u32 status = 0;
        if (!g_acOn)
            g_acOn = R_SUCCEEDED(acInit());
        if (g_acOn)
            ACU_GetStatus(&status);
        if (tries == 0 || tries == 15 || g_sock >= 0)
            Log(Utils::Format("OBS: socket %d, errno %d, Wi-Fi status %u", g_sock, err, (unsigned)status));
        if (g_sock >= 0 || !g_acOn)
            return;

        if (g_acEvent && svcWaitSynchronization(g_acEvent, 0) == 0)
        {
            u32 code = 0, detail = 0;
            ACU_GetLastErrorCode(&code);
            ACU_GetLastDetailErrorCode(&detail);
            Log(Utils::Format("OBS: Wi-Fi done, status %u, error %u / %u", (unsigned)status, (unsigned)code, (unsigned)detail));
            svcCloseHandle(g_acEvent);
            g_acEvent = 0;
        }
        if (!g_acEvent && status != 3 && g_acTries < 2)
            RequestWifi();
        if (tries == 15)
            OSD::Notify(Utils::Format(T("OBS: kein Netzwerk (errno %d, WLAN %u)", "OBS: no network (errno %d, Wi-Fi %u)"), err, (unsigned)status), Color::Red);
    }

    // One line per value: name, tab, content. receiver.py turns them into text files
    static std::string ObsMessage(void)
    {
        const Hunt *h = Active();
        const Hunt v = h ? g_veil.View(*h) : Hunt();
        auto num = [](u32 n) { return std::to_string(n); };
        std::string line = h ? StatusLine(v) : T("keine Jagd", "no hunt");
        const std::string values[][2] = {
            {T("zeile", "line"), line},
            {"name", v.name},
            {T("zahl", "count"), num(v.count)},
            {T("ziel", "target"), num(v.hits)},
            {"phase", num(v.phase)},
            {T("seit_shiny", "since_shiny"), num(v.count - v.phaseStart)},
            {T("chance", "odds"), h ? OddsText(v) : ""},
            {T("erwartet", "probability"), h ? PercentText(v) : ""},
            {T("tempo", "pace"), Pace(v) ? num(Pace(v)) : ""},
            {T("zeit", "time"), Utils::Format("%lu:%02lu", (unsigned long)(v.seconds / 3600), (unsigned long)(v.seconds / 60 % 60))},
            {T("kette", "chain"), num(v.type == TYPE_SOS ? g_chain.length : 0)},
            {"status", g_paused ? T("Pause", "Paused") : ""},
            {T("letztes_shiny", "last_shiny"), v.shinyAt ? SpeciesName(v.shinySpecies) : ""},
        };
        std::string msg = "SHINY2";
        for (const auto &p : values)
            msg += "\n" + p[0] + "\t" + p[1];
        return msg;
    }

    static void ObsLoop(MenuEntry *entry)
    {
        // only once a save is loaded, the game is busy enough at the start
        if (g_exit || !g_ingame || g_obsFailed)
            return;
        if (!g_pc[0])
        {
            g_obsFailed = true;
            OSD::Notify(T("OBS: erst im Menue die PC-Adresse eintragen", "OBS: enter the PC address in the menu first"), Color::Yellow);
            return;
        }
        if (!g_socOn)
        {
            if (UdsBusy())
            {
                g_obsFailed = true;
                Log("OBS: radio used by the game, restart needed");
                OSD::Notify(T("OBS: ab dem naechsten Spielstart aktiv", "OBS: active from the next game start"), Color::Yellow);
                return;
            }
            u32 mem = 0;
            Result alloc = svcControlMemoryUnsafe(&mem, SOC_ADDR, SOC_SIZE, OBS_MEM_ALLOC, MEMPERM_READWRITE);
            Result res = alloc;
            if (R_SUCCEEDED(alloc))
            {
                res = socInit((u32 *)mem, SOC_SIZE);
                g_socOn = R_SUCCEEDED(res);
                if (!g_socOn)
                    svcControlMemoryUnsafe(&mem, SOC_ADDR, SOC_SIZE, OBS_MEM_FREE, (MemPerm)0);
            }
            Log(Utils::Format("OBS: memory %08lX, socInit %08lX", (unsigned long)alloc, (unsigned long)res));
            g_obsFailed = !g_socOn;
            if (g_obsFailed)
                OSD::Notify(Utils::Format(T("OBS: kein Netzwerk (%08lX)", "OBS: no network (%08lX)"), (unsigned long)res), Color::Red);
        }

        if (g_socOn && g_sock < 0 && (g_obsFrame++ % 60) == 0)
        {
            ObsOpen(g_obsFrame / 60);
            if (g_sock >= 0)
                g_obsFrame = 0;
        }

        // Always send all values: lost packets do not matter then
        if (g_sock < 0 || (g_obsFrame++ % 30) != 0)
            return;

        const std::string msg = ObsMessage();

        sockaddr_in to = {};
        to.sin_family = AF_INET;
        to.sin_port = htons(OBS_PORT);
        memcpy(&to.sin_addr.s_addr, g_pc, sizeof(g_pc));
        int r = sendto(g_sock, msg.data(), msg.size(), 0, (sockaddr *)&to, sizeof(to));
        if (!g_obsSent && (r >= 0 || g_obsFrame == 1))
        {
            g_obsSent = r >= 0;
            Log(Utils::Format("OBS: sendto %d, errno %d", r, r < 0 ? errno : 0));
            if (!g_obsSent)
                OSD::Notify(T("OBS: Senden fehlgeschlagen (WLAN an?)", "OBS: sending failed (Wi-Fi on?)"));
            else if (!g_obsKnown)
            {
                OSD::Notify(T("OBS: sendet", "OBS: sending"));
                g_obsKnown = true;
                Save();
            }
        }
    }

    // ---------------------------------------------------------------
    // Menu (Select)
    // ---------------------------------------------------------------
    static bool AskName(std::string &name)
    {
        Keyboard kb(T("Name der Jagd (z. B. das Ziel-Pokémon):", "Name of the hunt (e.g. the target Pokémon):"));
        if (kb.Open(name, name) < 0 || name.empty())
            return false;
        size_t len = std::min(name.size(), (size_t)40);
        while (len < name.size() && (name[len] & 0xC0) == 0x80) // do not cut a UTF-8 character in half
            len--;
        name.resize(len);
        for (char &c : name)
            if (c == '\t')
                c = ' ';
        return true;
    }

    static void NewHunt(MenuEntry *entry)
    {
        Hunt h;
        h.name = g_lastSpecies ? SpeciesName(g_lastSpecies) : "";
        for (;;)
        {
            if (!AskName(h.name))
                return;
            h.target = FindSpecies(h.name);
            if (h.target)
                break;
            Keyboard kb("\"" + h.name + T("\" ist kein Pokémon, das ich kenne.\nOhne Ziel zählt jedes Pokémon.", "\" is not a Pokémon I know.\nWithout a target, every Pokémon counts."));
            kb.Populate(std::vector<std::string>{T("Namen ändern", "Change the name"), T("Trotzdem anlegen", "Create it anyway")});
            if (kb.Open() == 1)
                break;
        }
        Keyboard typeKb(T("Was für eine Jagd?", "What kind of hunt?"));
        typeKb.Populate(TypeNames());
        int type = typeKb.Open();
        if (type < 0)
            return;
        h.type = type;
        h.charm = g_charm;
        g_hunts.push_back(h);
        Activate(g_hunts.size() - 1);
        Save();
        OSD::Notify(T("Neue Jagd: ", "New hunt: ") + h.name + (h.target ? T(" (Ziel erkannt)", " (target recognized)") : T(" (kein Ziel, alles zaehlt)", " (no target, everything counts)")));
    }

    static void SwitchHunt(MenuEntry *entry)
    {
        std::vector<std::string> names;
        for (const Hunt &h : g_hunts)
            names.push_back(Utils::Format("%s  (%lu)%s", h.name.c_str(), (unsigned long)Shown(h), (&h == Active() ? g_veil.View(h) : h).shinyAt ? "  *Shiny*" : ""));
        names.push_back(T("+ Neue Jagd", "+ New hunt"));
        Keyboard kb(T("Welche Jagd?", "Which hunt?"));
        kb.Populate(names);
        int r = kb.Open();
        if (r == (int)g_hunts.size())
            NewHunt(entry);
        else if (r >= 0)
        {
            Activate(r);
            Save();
        }
    }

    static void ShowFinds(MenuEntry *entry)
    {
        std::vector<std::vector<std::string>> finds;
        for (const std::string &line : Split(ReadText(FIND_FILE), '\n'))
        {
            std::vector<std::string> p = Split(line, '\t');
            if (p.size() < 2)
                continue;
            if (u16 s = FindSpecies(p[1])) // may be saved in the other language
                p[1] = SpeciesName(s);
            finds.insert(finds.begin(), p);
        }
        if (g_veil.on && !g_findLost && !finds.empty()) // the newest one is not revealed yet
            finds.erase(finds.begin());
        if (finds.empty())
        {
            MessageBox(T("Noch keine Shinys im Archiv.", "No shinies in the archive yet."))();
            return;
        }
        std::vector<std::string> names;
        for (const auto &p : finds)
            names.push_back(p[1] + (p.size() >= 7 ? T("  nach ", "  after ") + p[4] : ""));
        Keyboard kb(Utils::Format(T("Deine Shinys (%d), neueste zuerst:", "Your shinies (%d), newest first:"), (int)finds.size()));
        kb.Populate(names);
        int r;
        while ((r = kb.Open()) >= 0)
        {
            const auto &p = finds[r];
            std::string text = p[0] + "\n\n";
            if (p.size() >= 7)
            {
                u32 sec = strtoul(p[6].c_str(), nullptr, 10);
                text += T("Jagd: ", "Hunt: ") + p[2] + T("\nBegegnungen: ", "\nEncounters: ") + p[4] + T(" in Phase ", " in phase ") + p[5] + T("\nInsgesamt: ", "\nTotal: ") + p[3];
                if (sec >= 60)
                    text += Utils::Format(T("\nJagdzeit: %lu:%02lu Std.", "\nHunting time: %lu:%02lu h"), (unsigned long)(sec / 3600), (unsigned long)(sec / 60 % 60));
            }
            else
                text += T("Keine Jagd hat mitgezählt.", "No hunt counted this one.");
            MessageBox("Shiny " + p[1], text)();
        }
    }

    static void SetTarget(Hunt &h, u16 target)
    {
        if (target && target != h.target && h.count)
            SetHits(h, MessageBox(Utils::Format(T("Waren die bisherigen %lu Begegnungen schon %s?", "Were the %lu encounters so far already %s?"), (unsigned long)h.count,
                    SpeciesName(target)), DialogType::DialogYesNo)() ? h.count : 0);
        else if (!target)
            SetHits(h, h.count);
        h.target = target;
        Save();
        OSD::Notify(target ? std::string(T("Ziel: ", "Target: ")) + SpeciesName(target) : T("Kein Ziel, alles zaehlt", "No target, everything counts"));
    }

    static void RenameHunt(MenuEntry *entry)
    {
        Hunt *h = Active();
        if (!h)
            return;
        std::string name = h->name;
        if (!AskName(name))
            return;
        h->name = name;
        Save();
        const u16 target = h->target ? 0 : FindSpecies(name);
        if (target && MessageBox(Utils::Format(T("%s auch als Ziel setzen?", "Set %s as the target too?"), SpeciesName(target)), DialogType::DialogYesNo)())
            SetTarget(*h, target);
    }

    static void ChangeType(MenuEntry *entry)
    {
        Hunt *h = Active();
        if (!h)
            return;
        Keyboard kb(T("Art der Jagd \"", "Kind of hunt \"") + h->name + "\":");
        kb.Populate(TypeNames());
        int type = kb.Open();
        if (type < 0)
            return;
        h->type = type;
        Save();
    }

    static void ChooseTarget(MenuEntry *entry)
    {
        Hunt *h = Active();
        if (!h)
            return;
        const u16 guess = h->target ? h->target : g_lastSpecies;
        std::string name = guess ? SpeciesName(guess) : "";
        Keyboard kb(T("Ziel-Pokémon (leer = jedes zählt):", "Target Pokémon (empty = every one counts):"));
        kb.CanAbort(true);
        if (kb.Open(name, name) < 0)
            return;
        u16 target = FindSpecies(name);
        if (!target && !name.empty())
        {
            MessageBox("\"" + name + T("\" kenne ich nicht. Bitte den deutschen oder englischen Namen eingeben.", "\" is unknown. Please enter the English or German name."))();
            return;
        }
        SetTarget(*h, target);
    }

    static void SetCount(MenuEntry *entry)
    {
        Hunt *h = Active();
        if (!h)
            return;
        u32 value = Shown(*h);
        Keyboard kb(T("Neuer Zählerstand:", "New count:"));
        kb.IsHexadecimal(false);
        if (kb.Open(value, value) < 0)
            return;
        hunt::SetCount(*h, value);
        Save();
    }

    static void ResetShiny(MenuEntry *entry)
    {
        Hunt *h = Active();
        if (!h)
            return;
        if (MessageBox(T("Shiny-Fund dieser Jagd zurücksetzen? Das Archiv bleibt.", "Clear the shiny found in this hunt? The archive is kept."), DialogType::DialogYesNo)())
        {
            h->shinyAt = 0;
            h->shinySpecies = 0;
            g_veil.on = false;
            Save();
        }
    }

    static void DeleteHunt(MenuEntry *entry)
    {
        Hunt *h = Active();
        if (!h)
            return;
        if (!MessageBox(T("Jagd \"", "Delete hunt \"") + h->name + T("\" wirklich löschen?", "\"?"), DialogType::DialogYesNo)())
            return;
        g_hunts.erase(g_hunts.begin() + g_active);
        Activate(g_hunts.empty() ? -1 : 0);
        Save();
    }

    static void ChooseCorner(MenuEntry *entry)
    {
        Keyboard kb(T("Wo soll die Anzeige stehen?", "Where should the counter be?"));
        kb.Populate({T("Oben links", "Top left"), T("Oben rechts", "Top right"), T("Unten links", "Bottom left"), T("Unten rechts", "Bottom right")});
        int r = kb.Open();
        if (r >= 0)
        {
            g_corner = r;
            if (g_overlayMode == 0)
                g_overlayMode = 1;
            Save();
        }
    }

    static void SetPcAddress(MenuEntry *entry)
    {
        u8 pc[4] = {192, 168, 178, 0}; // common in Germany (FRITZ!Box)
        if (g_pc[0])
            memcpy(pc, g_pc, sizeof(pc));
        for (int i = 0; i < 4; i++)
        {
            Keyboard kb(Utils::Format(T("PC-Adresse %u.%u.%u.%u\n\nZahl %d von 4 (zeigt das Programm am PC an):",
                                        "PC address %u.%u.%u.%u\n\nNumber %d of 4 (shown by the program on the PC):"),
                                      pc[0], pc[1], pc[2], pc[3], i + 1));
            kb.IsHexadecimal(false);
            if (kb.Open(pc[i], pc[i]) < 0)
                return;
        }
        memcpy(g_pc, pc, sizeof(g_pc));
        g_obsKnown = g_obsFailed = g_obsSent = false; // report again for a new address
        Save();
        OSD::Notify(Utils::Format("OBS: PC %u.%u.%u.%u", pc[0], pc[1], pc[2], pc[3]));
    }

    static void SwitchLanguage(MenuEntry *entry)
    {
        ui::g_english = !ui::g_english;
        Save();
        MessageBox(T("Deutsch. Das Menü wechselt beim nächsten Spielstart.", "English. The menu changes at the next game start."))();
    }

    static int g_gameVersion = 0; // 12, 10 or 0, see GameVersion()

    static void ShowHelp(MenuEntry *entry)
    {
        const bool moon = Process::GetTitleID() == 0x00040000001B5100;
        const std::string game = std::string(moon ? T("Ultramond", "Ultra Moon") : T("Ultrasonne", "Ultra Sun")) + " "
            + (g_gameVersion == 12 ? "1.2" : g_gameVersion == 10 ? "1.0" : T("(Version unbekannt)", "(unknown version)"));
        MessageBox("Irokira", T("Spiel: ", "Game: ") + game + "\n\n" + T(
            "Zählt Begegnungen automatisch (wild, SOS, Soft-Reset).\n"
            "Eier (Masuda) und Geschenk-Pokémon: von Hand mit L + Rechts.\n\n"
            "L + Start  : Tasten-Panel\n"
            "L + Runter : flache Leiste / große Zahl / aus\n"
            "L + Hoch   : Zählen pausieren/fortsetzen\n"
            "L + Rechts : +1 von Hand\n"
            "L + Links  : -1 von Hand\n\n"
            "Jedes Shiny beginnt eine neue Phase und kommt ins Archiv.\n"
            "Gespeichert in /luma/plugins/Irokira/hunts.txt",
            "Counts encounters automatically (wild, SOS, soft reset).\n"
            "Eggs (Masuda) and gift Pokémon: by hand with L + Right.\n\n"
            "L + Start : button panel\n"
            "L + Down  : flat bar / big number / off\n"
            "L + Up    : pause/resume counting\n"
            "L + Right : +1 by hand\n"
            "L + Left  : -1 by hand\n\n"
            "Every shiny starts a new phase and goes to the archive.\n"
            "Saved in /luma/plugins/Irokira/hunts.txt"))();
    }

    // ---------------------------------------------------------------
    // Start
    // ---------------------------------------------------------------
    void PatchProcess(FwkSettings &settings)
    {
        settings.AllowActionReplay = false;
        settings.AllowSearchEngine = false;
        settings.CloseMenuWithB = true;
    }

    // While loading, the game does not wait for the screen refresh and draws into the
    // visible image, which makes the counter flash. So wait here instead, but 34 ms at
    // most: no refresh comes any more during a soft reset. Found in PokeReader
    static u32 WAIT_VBLANK = 0x54A544, FLICKER_SUN = 0x402D38, MOON_WAIT_SHIFT = 0; // wait routine of the game, waits forever
    static Hook g_frameHook;

    static u32 OnGameFrame(u32 self)
    {
        bool skipsWait = *(u8 *)(self + 0x46) != 0;
        u32 ret = HookContext::GetCurrent().OriginalFunction<u32>(self);
        if (!skipsWait || g_exit)
            return ret;

        const vu32 *count = (const vu32 *)(*(u32 *)(WAIT_VBLANK + 0xAC) + 0x154);
        u32 top = count[0], bottom = count[1];
        for (int i = 0; i < 68 && (count[0] == top || count[1] == bottom); i++)
            svcSleepThread(500000);
        return ret;
    }

    static void FixFlicker(void)
    {
        for (u32 moon : {0, 1}) // Ultra Sun, Ultra Moon
        {
            const u32 at = FLICKER_SUN + moon * 4;
            if (moon)
                WAIT_VBLANK += MOON_WAIT_SHIFT;
            const u32 *code = (const u32 *)at;
            if (code[0] != 0xE92D5FF0 || code[2] != 0xE3A09000 || code[3] != 0xE5D00046
                || *(u32 *)WAIT_VBLANK != 0xE92D41F0)
                continue;
            HookResult res = g_frameHook.InitializeForMitm(at, (u32)OnGameFrame).Enable();
            Log(Utils::Format("flicker fix %d", (int)res));
            return;
        }
        Log("flicker fix: code not found");
    }

    // Addresses in the game without update, found by comparing the code of 1.0 and 1.2.
    // Every hook still checks its instructions before it is set.
    static void UseCodeOf10(void)
    {
        for (u32 *at : {&UDS_INIT, &UDS_STATE, &UDS_WIFI_OFF, &PAD_LIST, &PAD_LATEST, &APT_JUMP, &APT_JUMP_CMD})
            *at -= 0x120;
        IS_RARE = 0x3232D0;
        WAIT_VBLANK = 0x548854;
        FLICKER_SUN = 0x401710;
        MOON_WAIT_SHIFT = 8; // in Ultra Moon 1.0 the wait routine sits 8 bytes later
    }

    int main(void)
    {
        Log("main started", true);
        ui::g_english = System::GetSystemLanguage() != LanguageId::German;
        Load();
        Log(Utils::Format("loaded: %d hunts", (int)g_hunts.size()));
        PluginMenu *menu = new PluginMenu("Irokira", IROKIRA_MAJOR, IROKIRA_MINOR, IROKIRA_REVISION,
            T("Zählt Begegnungen für Shiny-Jagden in Ultrasonne/Ultramond.", "Counts encounters for shiny hunts in Ultra Sun/Ultra Moon."));
        menu->SynchronizeWithFrame(true);
        menu->ShowWelcomeMessage(false);

        g_memOk = Process::CheckAddress(ADDR_WILD, MEMPERM_READ)
               && Process::CheckAddress(ADDR_SOS_HELPER + pk7::STORED_SIZE - 1, MEMPERM_READ);

        const int version = g_gameVersion = GameVersion();
        g_rightVersion = version != 0;
        if (version == 10)
            UseCodeOf10();
        Log(version == 12 ? "update 1.2 found" : version == 10 ? "version 1.0 found" : "unknown game version");
        Log(g_memOk ? "memory readable" : "memory not readable (yet)");
        FixFlicker();
        HookUds();
        HookAppJump();
        HookPad();
        HookRare();
        Process::SetProcessEventCallback(OnEvent);
        g_counter = new MenuEntry(T("Zähler aktiv", "Counter active"), CounterLoop,
            T("Erkennt wilde Begegnungen und zeigt den Stand auf dem oberen Bildschirm.", "Detects wild encounters and shows the counter."));
        *menu += g_counter;
        *menu += new MenuEntry(T("Neue Jagd anlegen", "New hunt"), nullptr, NewHunt);
        *menu += new MenuEntry(T("Jagd wechseln", "Switch hunt"), nullptr, SwitchHunt);
        *menu += new MenuEntry(T("Gefundene Shinys", "Shinies found"), nullptr, ShowFinds);
        *menu += new MenuEntry(T("Ziel-Pokémon wählen", "Choose target Pokémon"), nullptr, ChooseTarget);
        *menu += new MenuEntry(T("Jagd umbenennen", "Rename hunt"), nullptr, RenameHunt);
        *menu += new MenuEntry(T("Art der Jagd ändern", "Change kind of hunt"), nullptr, ChangeType);
        *menu += new MenuEntry(T("Zählerstand setzen", "Set count"), nullptr, SetCount);
        *menu += new MenuEntry(T("Shiny-Fund zurücksetzen", "Clear shiny found"), nullptr, ResetShiny);
        *menu += new MenuEntry(T("Jagd löschen", "Delete hunt"), nullptr, DeleteHunt);
        *menu += new MenuEntry(T("Anzeige-Ecke wählen", "Choose counter corner"), nullptr, ChooseCorner);
        g_obs = new MenuEntry(T("An OBS senden", "Send to OBS"), ObsLoop,
            T("Schickt den Zählerstand übers WLAN an den PC. Gilt ab dem nächsten Spielstart. Solange es an ist, geht im Spiel kein Funk mit anderen Spielern.", "Sends the count to the PC over Wi-Fi. Takes effect at the next game start. While it is on, the game cannot connect to other players."));
        *menu += g_obs;
        *menu += ObsStopIfOff;
        *menu += new MenuEntry(T("PC-Adresse für OBS", "PC address for OBS"), nullptr, SetPcAddress);
        *menu += new MenuEntry("Sprache / Language", nullptr, SwitchLanguage);
        *menu += new MenuEntry(T("Hilfe / Tasten", "Help / buttons"), nullptr, ShowHelp);

        g_counter->Enable();
        if (g_obsWanted)
            g_obs->Enable();
        OSD::Run(DrawOverlay);

        if (g_hunts.empty()) // otherwise it gets in the way on every soft reset
            OSD::Notify(T("Irokira geladen (L + Start = Panel)", "Irokira loaded (L + Start = panel)"), Color::Yellow);
        Log(Utils::Format("menu starts, version %u", (unsigned)Process::GetVersion()));

        menu->Run();

        delete menu;
        return 0;
    }
}
