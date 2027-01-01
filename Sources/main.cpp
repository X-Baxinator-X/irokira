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
#include "encounter.hpp"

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

    #include "state.hpp"
    #include "storage.hpp"
    #include "gen7.hpp"
    #include "hooks.hpp"
    #include "counting.hpp"
    #include "display.hpp"
    #include "obs.hpp"
    #include "menu.hpp"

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
    // Start
    // ---------------------------------------------------------------
    void PatchProcess(FwkSettings &settings)
    {
        settings.AllowActionReplay = false;
        settings.AllowSearchEngine = false;
        settings.CloseMenuWithB = true;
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
