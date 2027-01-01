<p align="center">
  <img src="docs/banner.png" width="880" alt="Irokira: shiny counter for Pokémon Ultra Sun and Ultra Moon">
</p>

<p align="center">
  <a href="https://github.com/X-Baxinator-X/irokira/releases/latest"><img src="https://img.shields.io/github/v/release/X-Baxinator-X/irokira?color=c49a1a" alt="Latest version"></a>
  <a href="https://github.com/X-Baxinator-X/irokira/releases"><img src="https://img.shields.io/github/downloads/X-Baxinator-X/irokira/total?color=3b4274" alt="Downloads"></a>
  <a href="LICENSE"><img src="https://img.shields.io/github/license/X-Baxinator-X/irokira?color=3b4274" alt="License"></a>
</p>

<p align="center">
  <b><a href="https://github.com/X-Baxinator-X/irokira/releases/latest">⬇ Download</a></b>
</p>

<p align="center">
  <b><a href="#english">English</a> · <a href="#deutsch">Deutsch</a></b>
</p>

<p align="center">
  <img src="docs/screenshot.png" alt="Counter in the game, button panel on the touch screen">
</p>

# English

The name combines the Japanese words *iro* (color) and *kira* (sparkle), just like a shiny.

3DS plugin (`.3gx`) for Pokémon Ultra Sun and Ultra Moon (version 1.0 or update 1.2). It counts wild encounters and SOS calls automatically, eggs by hand. Not a cheat: it only watches and never changes your Pokémon or your save.

**Status:** Ultra Sun and Ultra Moon with update 1.2 were tested on a real 3DS (Nexus3DS) and in the Azahar emulator. Version 1.0 of both games and the shiny animation were only tested in the emulator. SOS chains were tested in the game up to 11 helpers, longer chains only by automatic tests.

**The two files to download**

| File | What it does | Do you need it? |
|---|---|---|
| [`Irokira.3gx`](../../releases/latest/download/Irokira.3gx) | The counter itself. It runs together with the game on the 3DS or in the emulator, counts for you and shows the numbers on the screen. | Always |
| [`receiver.py`](../../releases/latest/download/receiver.py) | A small program for the PC. It receives the numbers from the game and saves them as text files, so OBS can show them in your stream. | Only for streaming with OBS |

## Contents

**First, for both**
1. [Preparation](#1-preparation)

**Then one of these**

2. [Set up on the 3DS](#2-set-up-on-the-3ds)
3. [Set up in the Azahar emulator](#3-set-up-in-the-azahar-emulator)

**Then for both again**

4. [Your first hunt](#4-your-first-hunt)
5. [Controls](#5-controls)
6. [Show the numbers in OBS](#6-show-the-numbers-in-obs) (only for streaming)
7. [Troubleshooting](#7-troubleshooting)

**For developers**

8. [Build](#8-build)
9. [Sources and license](#9-sources-and-license)

## 1. Preparation

You always need this, on the 3DS as well as in the emulator:

1. **Pokémon Ultra Sun or Ultra Moon, version 1.0 (no update) or update 1.2.** With update 1.2, the main menu of the game shows "Ver. 1.2" at the top right of the lower screen. If nothing is shown there, you have version 1.0. Update 1.1 is untested.
2. **The plugin:** Download [`Irokira.3gx`](../../releases/latest/download/Irokira.3gx).

On the 3DS you also need a modded console, step 2 explains how to check.

Continue with [step 2 for the 3DS](#2-set-up-on-the-3ds) or [step 3 for the emulator](#3-set-up-in-the-azahar-emulator).

## 2. Set up on the 3DS

**Your 3DS must be modded.** A 3DS straight from the shop cannot load plugins. It needs the custom firmware **Luma3DS version 13 or newer**, or **Nexus3DS**, a variant of Luma3DS. This works on every 3DS and 2DS.

**How to check:** Turn on the 3DS and press **L + D-Pad Down + Select** on the home menu. If a menu called "Rosalina" opens, your console is modded and you can go on. If nothing happens, it is not. [3ds.hacks.guide](https://3ds.hacks.guide) explains how to change that.

**You also need** a way to put the SD card into your PC, for example a card reader.

**Older models:** On consoles without "New" in the name (3DS, 3DS XL, 2DS), Luma3DS handles the memory for plugins differently. Irokira has not been tested there. If the game does not start, turn the plugin loader off again.

### Copy the plugin

1. Turn off the 3DS and put the SD card into your PC. It shows up like a USB stick.
2. On the SD card, create these folders one inside the other, if they don't exist yet. The folder `luma` is usually already there:

   | Game | Folders |
   |---|---|
   | Ultra Sun | `luma` → `plugins` → `00040000001B5000` |
   | Ultra Moon | `luma` → `plugins` → `00040000001B5100` |

3. Copy `Irokira.3gx` into the innermost folder, the one with the long number. It must be the only `.3gx` file there, because only one plugin runs per game.
4. Put the SD card back into the 3DS and turn it on.

### Turn on the plugin loader

1. Press **L + D-Pad Down + Select** to open the Rosalina menu.
2. Set **Plugin Loader** to **Enabled**.
3. Choose **Save settings** in the same menu, otherwise it is off again after a restart.
4. Close the menu with **B** and start the game.

### Update and remove

- **Update:** Replace the old `Irokira.3gx` on the SD card. Your hunts are kept.
- **Turn off for a while:** Set the plugin loader to **Disabled** in the Rosalina menu.
- **Remove:** Delete `Irokira.3gx`.

Continue with [step 4: Your first hunt](#4-your-first-hunt).

## 3. Set up in the Azahar emulator

This part is complete on its own, you don't need to read the 3DS part. Azahar is a program that runs 3DS games on your PC. Everything here was tested with Azahar 2127.1.1.

### Install the game and the update

Skip this if Ultra Sun or Ultra Moon already runs in Azahar.

1. In Azahar, choose **File → Install CIA...** and pick the file of your game.
2. If you have update 1.2, install it the same way. The counter also works without an update.
3. If Azahar says that the file is encrypted, it cannot use it. The message links to an explanation by the Azahar team.
4. Start the game once and check that it runs. With update 1.2, the main menu of the game shows "Ver. 1.2" on the lower screen, with version 1.0 nothing.

### Copy the plugin

A plugin is a small extra program that runs together with the game. Azahar looks for it on its "SD card", which is just a folder on your PC.

1. Download [`Irokira.3gx`](../../releases/latest/download/Irokira.3gx).
2. Close the game. In Azahar, choose **File → Open Azahar Folder → SDMC Folder**. A folder opens, this is the emulator's SD card.
3. In it, create these folders one inside the other, if they don't exist yet:

   | Game | Folders |
   |---|---|
   | Ultra Sun | `luma` → `plugins` → `00040000001B5000` |
   | Ultra Moon | `luma` → `plugins` → `00040000001B5100` |

4. Copy `Irokira.3gx` into the innermost folder, the one with the long number. It must be the only `.3gx` file there.

### Turn on the plugin loader

Azahar only loads plugins if you allow it once:

1. Choose **Emulation → Configure...** and open **System**.
2. Tick **Enable 3GX plugin loader** and confirm with **OK**.
3. Start the game and load your save.

While the game starts, "Irokira loaded" appears briefly at the bottom right of the upper screen, and "Irokira: no hunt (L + Start)" at the top left. That means the plugin works.

### Which keys to press

This guide uses the names of the 3DS buttons. With Azahar's default keyboard settings they are:

| 3DS | Keyboard | What it does in the plugin |
|---|---|---|
| L + Start | Q + M | open the button panel |
| L + Down | Q + G | switch the counter: flat bar, big number, off |
| L + Up | Q + T | pause / resume |
| L + Right | Q + H | +1 |
| L + Left | Q + F | −1 |
| Select | N | plugin menu |
| A / B | A / S | confirm / back in the plugin menu |
| D-Pad | T, G, F, H | move up, down, left, right in the plugin menu |
| L + R + Start | Q + W + M | soft reset of the game |

"Up", "Down", "Left" and "Right" mean the D-Pad, not the Circle Pad you walk with. Hold Q and then press the other key. The touch screen is the lower screen, you tap it by clicking with the mouse. If you use a controller or changed the keys, look them up under **Emulation → Configure... → Controls**.

### Update and remove

- **Update:** Close the game, replace the old `Irokira.3gx` with the new one and start the game normally. Don't use **Load State** the first time, because Azahar's savestates still contain the old plugin. Your hunts are kept.
- **Turn off for a while:** Untick **Enable 3GX plugin loader**.
- **Remove:** Delete `Irokira.3gx`.

Continue with [step 4: Your first hunt](#4-your-first-hunt).

## 4. Your first hunt

From here on, everything is the same on the 3DS and in the emulator. In the emulator, [this table](#which-keys-to-press) shows the matching keys.

**Before you start:** When the game starts, the top left corner says "no hunt (L + Start)". That means the plugin works. In the plugin menu you move with the **D-Pad**, confirm with **A** and go back with **B**. Load your save first.

![1: button panel, 2: list of hunts, 3: entering the name, 4: kind of hunt](docs/hunt-en.png)

The numbers in the picture match the steps:

1. Press **L + Start** in the game. The button panel appears on the touch screen.
2. Tap **Hunts** on the panel, then **+ New hunt**.
3. Type the name of the Pokémon on the touch screen, for example `Inkay`, and tap **⏎** on the right. This makes it your target automatically. German names work too.
4. Tap the kind of hunt:

   | Kind | For | What counts |
   |---|---|---|
   | Wild encounters | grass, caves, surfing | your target as the big number, all wild Pokémon next to it |
   | SOS chain | Pokémon called for help | the same, with better odds in long chains |
   | Soft reset | static encounters, legendaries | only the target |
   | Eggs (Masuda) | breeding | by hand only, with **L + Right** |

At the bottom right you briefly see "New hunt: Inkay (target recognized)".

- **Name not known?** The plugin asks first. Choose "Change the name" to fix a typo.
- **Change it later:** Press **Select**. "Rename hunt" changes the name and can set the target too. "Choose target Pokémon" changes only the target.

Done. From now on the plugin counts for you and saves after every encounter. Trainer battles don't count. It detects the Shiny Charm in your bag by itself. In an SOS chain, the odds shown are those for the next helper.

**Already counted before?** Press **Select** and enter your number under "Set count".

**Wrong language?** The plugin is German on a German system and English on all others. To switch, press **Select** and choose "Sprache / Language". The menu changes at the next game start.

## 5. Controls

| Buttons | Function |
|---|---|
| **L + Start** | Button panel with pace and hunting time |
| **L + Down** | Switch the counter: flat bar, big number, off |
| **L + Up** | Pause / resume |
| **L + Right** | +1 by hand |
| **L + Left** | −1, takes back the last encounter. A shiny found stays, "Clear shiny found" in the menu removes the gold |
| **Select** | Menu with all options |

The three displays you switch between with **L + Down**: big number, flat bar, off.

![Big number, flat bar and no display in a battle](docs/counter-en.png)

How to read the counter:

| Part | Meaning |
|---|---|
| `38` | encounters with your target, gold once a shiny was found, just like the red edge of the flat bar |
| `Chain 11` | SOS chain, 11 helpers so far (in SOS hunts, the flat bar shows it instead of the name) |
| `1/586` | shiny odds of the next encounter |
| `All 131` | all wild Pokémon together |
| `Phase 2: 19` | second phase, 19 encounters since the last shiny |
| `Paused` | counting is paused |
| line at the bottom | how likely a shiny would have been by now, full means almost certain |

If the counter is in the way, move it to another corner with **Select** under "Choose counter corner".

The menu, and a shiny in the archive ("Shinies found"):

![Plugin menu and an entry in the archive](docs/menu-en.png)

The game does not see the L shortcuts. **L + R + Start** is still the normal soft reset.

### Target, phases and pace

- **Target Pokémon:** If a new hunt is named after a Pokémon, that Pokémon is the target. Change it in the menu under "Choose target Pokémon". English and German names work.
- **Counting:** The big number is how often you met your target. "All" next to it is the number of all wild Pokémon, because any of them can be shiny. For soft resets only the target counts. Without a target, the big number counts every Pokémon.
- **Phases:** Every shiny starts a new phase and the hunt goes on.
- **Archive:** Every shiny is listed with date, count and hunting time in the menu under "Shinies found" and in `finds.txt`.
- **Shiny Charm:** Detected in your bag.
- **Where the odds shown are wrong:** Ordinary Pokémon in Ultra Wormholes have [their own odds of up to 36%](https://www.smogon.com/ingame/guides/ultra_space_guide), the plugin still shows the normal ones. For legendaries and Ultra Beasts there, the display is right. For gift Pokémon the Shiny Charm most likely does not help, so it stays at 1/4096.
- **Pace:** Encounters per hour and hunting time, shown in the panel. Gaps of more than 10 minutes count as a break.

**When you find a shiny**, it is added to the archive and a new phase begins. You can see the list in the menu under "Shinies found". If it is your target, the number turns gold. **No spoilers:** The display and OBS only change when the sparkle animation starts, or after the battle at the latest. There is no alarm, so look closely before you run or reset.

All data is on the SD card in `luma/plugins/Irokira/`, in the emulator inside the folder `sdmc`. Copy it somewhere else now and then to have a backup. Only delete it if you want to get rid of your counts.

## 6. Show the numbers in OBS

The plugin sends its numbers to a small program on your PC, the receiver. The receiver writes each number to its own text file, and OBS displays these files. You set up three things, in this order:

| Part | Where | What you do there |
|---|---|---|
| **A** | on the PC | start the receiver `receiver.py` |
| **B** | in the game, on the 3DS or in the emulator | enter the PC address and turn on sending |
| **C** | in OBS, on the PC | choose which numbers you want to show and how they look |

You do nothing in OBS for parts A and B, and nothing in the game for part C. The game video itself is not transferred, only the numbers.

### Part A: on the PC (once)

1. Install [Python](https://www.python.org/downloads/) 3.10 or newer.
2. Create a new folder where you can easily find it, for example `Documents\Irokira`. Download [`receiver.py`](../../releases/latest/download/receiver.py) and put it in there. **The text files for OBS will appear in this folder later.**
3. Double-click it to start. A window with text opens. If the file opens in an editor instead, or Windows asks which app to use, right-click it and choose **Open with → Python**. On Linux and macOS: `python3 receiver.py`.
4. If the Windows firewall asks, allow access for **private networks**.
5. The window shows "Address for the plugin", for example `192.168.178.20`. You will need it in a moment. Keep the window open.

### Part B: in the game, on the 3DS or in the emulator (once)

You do all of this in the plugin menu while the game is running, not in OBS.

![Entering the PC address, then "Send to OBS" with a check mark](docs/obs-en.png)

1. **3DS:** It must be on the same home network as the PC. **Emulator:** Use the address from part A as well, even if everything runs on one PC.
2. Press **Select** and open **PC address for OBS**.
3. The address has four numbers. Enter them one by one and tap **⏎** after each one. If a number is already correct, just tap **⏎**. `⌫` deletes.
4. Select **Send to OBS** in the same menu and press **A**. A check mark appears.
5. Close the menu with **B**. "OBS: active from the next game start" appears. Restart the game, for example with **L + R + Start**.
6. After the restart, load your save. "OBS: sending" appears. This message only comes the first time, so it does not get in the way later.

You are done in the game now.

### Where are the text files?

On the PC, in the folder where you put `receiver.py`. As soon as the first numbers arrive, a new folder `values` appears there with all the text files:

```
Documents\Irokira
├── receiver.py
└── values
    ├── encounters-total.txt
    ├── encounters-target-pokemon.txt
    ├── hunt-name.txt
    └── ...
```

- **Can't find the folder?** The window of `receiver.py` shows its path after "Files for OBS".
- **No `values` folder?** Then no numbers have arrived yet. Check part B, or see [Troubleshooting](#7-troubleshooting).
- **With the German plugin** the folder is called `werte` and the files have German names.

### Part C: in OBS, on the PC (once)

You do all of this in the OBS program. The 3DS or the emulator just keeps running.

1. Click **+** under "Sources" and choose **Text (GDI+)**, or **Text (FreeType 2)** on Linux and macOS.
2. Tick **Read from file**, click **Browse** and go to the folder `values` ([where is it?](#where-are-the-text-files)). Pick a file, for example `encounters-total.txt`.
3. Set the font, color and size, and drag the text into place.
4. Repeat this for every value you want to show.

These are the files in the folder `values`:

| File | Content | Example |
|---|---|---|
| `hunt-name.txt` | name of the hunt | Virizion |
| `encounters-total.txt` | all encounters | 405 |
| `encounters-target-pokemon.txt` | target Pokémon only | 38 |
| `phase-number.txt` | phase | 2 |
| `encounters-since-last-shiny.txt` | encounters since the last shiny | 20 |
| `shiny-odds.txt` | odds per encounter | 1/1366 |
| `probability-so-far.txt` | chance of having found one by now | 1.5% |
| `encounters-per-hour.txt` | encounters per hour | 62 |
| `hunting-time.txt` | hunting time (hours:minutes) | 6:30 |
| `sos-chain.txt` | SOS chain | 31 |
| `pause-status.txt` | "Paused" or empty | |
| `last-shiny-pokemon.txt` | last shiny of this hunt | Virizion |
| `all-in-one-line.txt` | the essentials in one line | Virizion  405  1/1366 |

### For every stream

Once everything is set up, only this is left:

1. **PC:** Start `receiver.py` and keep the window open.
2. **3DS or emulator:** Start the game and load your save. "Send to OBS" is still on.
3. **OBS:** Nothing to do, the numbers update by themselves.

**While sending is on, the game cannot connect to other players.** To trade or battle, turn it off and restart the game.

## 7. Troubleshooting

### On both

| Problem | Solution |
|---|---|
| Nothing happens when the game starts | Is the plugin loader on? Is the file in the right folder? Is it the only `.3gx` there? |
| "unknown game version" | The counter needs version 1.0 (no update) or update 1.2. With update 1.1, install update 1.2 |
| The number is not visible | Load your save first, then press **L + Down** |
| Nothing is counted | Does it say "Paused"? Press **L + Up**. For soft resets only the target counts, check it under "Choose target Pokémon". |
| "saving failed" | Switch the console off and check the lock switch on the SD card and the free space. Until then, new counts are lost when the game ends |
| One Pokémon too many or too few | **L + Left** or **L + Right** |
| "cannot read hunts.txt" | Restart the game. If it stays that way, check the SD card. The plugin does not overwrite the file in this state |
| "OBS: enter the PC address in the menu first" | Step 6, [part B](#part-b-in-the-game-on-the-3ds-or-in-the-emulator-once) |
| "OBS: active from the next game start" | Restart the game once |
| "OBS: sending", but nothing arrives on the PC | Is the PC address still correct? Did you allow it in the firewall? |
| I can't find the text files for OBS | They are in the folder `values` next to `receiver.py`, see [Where are the text files?](#where-are-the-text-files) |
| "Port 5005 is in use" | The program is already running in another window |
| The window of `receiver.py` closes right away | Python is missing or too old. Install it, see [part A](#part-a-on-the-pc-once) |

### Only on the 3DS

| Problem | Solution |
|---|---|
| The plugin does not load on Nexus3DS, or another one loads | Nexus3DS remembers the chosen plugin for each game. Hold **Select** while the game starts and choose `Irokira.3gx` |
| The plugin loader is off after every restart | Choose **Save settings** in the Rosalina menu |
| "OBS: no network" | Is Wi-Fi turned on? Test the connection in the system settings |
| "OBS: sending", but nothing arrives on the PC | Are the 3DS and the PC on the same network? Not on a guest Wi-Fi? |

### Only in the emulator

| Problem | Solution |
|---|---|
| The old version still runs after an update | Don't load a savestate, start normally from your save |

If that doesn't help, look at `luma/plugins/Irokira/log.txt`. It shows how far the plugin got at the last start.

**Still stuck, or found a bug?** Open an [issue](../../issues) and attach `log.txt`. Please also write which console or emulator, which game and which version of Irokira you use. English and German are both fine.

## 8. Build

You need [devkitPro](https://devkitpro.org/wiki/Getting_Started) with the package group `3ds-dev`, plus `libctrpf` and `3gxtool` from [ThePixellizerOSS](https://gitlab.com/thepixellizeross/ctrpluginframework). Tested with devkitARM r68, libctru 2.7.1, libctrpf 0.8.0 and 3gxtool 1.3.

The `libctrpf` package lacks a few headers this plugin needs, such as `csvc.h`. Copy the missing files from `Library/include` of the [CTRPluginFramework source](https://gitlab.com/thepixellizeross/ctrpluginframework) to `/opt/devkitpro/libctrpf/include`.

Then run this in the project folder. On Windows, use the MSYS2 shell that comes with devkitPro:

```
./build.sh
```

The result is `irokira-release.3gx`.

Tests on the PC:

```
g++ -o /tmp/test_pk7 test_pk7.cpp && /tmp/test_pk7
g++ -o /tmp/test_hunt test_hunt.cpp && /tmp/test_hunt
g++ -o /tmp/test_ui test_ui.cpp && /tmp/test_ui > /dev/null
python test_receiver.py
```

## 9. Sources and license

Copyright (C) 2026 X-Baxinator-X. This project is licensed under the [GNU General Public License v3.0](LICENSE). You may use, change and share it. If you share it, you must include the source code under the same license.

| Project | Used for | License |
|---|---|---|
| [pkm-rs](https://github.com/zaksabeast/pkm-rs) | PK7 decryption and test data | GPL-3.0 |
| [PokeReader](https://github.com/zaksabeast/PokeReader) | memory addresses | GPL-3.0 |
| [PKHeX](https://github.com/kwsch/PKHeX) | lists of Pokémon names | GPL-3.0 |
| [3DSShinyHunter](https://github.com/SirSnorealot/3DSShinyHunter) | address of the SOS helper | GPL-2.0 |
| [AlolanCTRPluginFramework](https://github.com/biometrix76/AlolanCTRPluginFramework) | address of the battle state | GPL-3.0 |
| [CTRPluginFramework](https://gitlab.com/thepixellizeross/ctrpluginframework) | plugin framework, part of the `.3gx` | own license, see its `LICENSE.txt` |
| [libctru](https://github.com/devkitPro/libctru) | 3DS library, part of the `.3gx` | zlib |

The plugin was written with the help of Claude Code.

This is an unofficial fan project. It is not affiliated with or endorsed by Nintendo, Game Freak, Creatures or The Pokémon Company. Pokémon and the names of Pokémon are trademarks of their owners. The project contains no game files. Use it at your own risk.

[Back to top / nach oben](#readme)

---

# Deutsch

Irokira ist ein englisches Projekt mit deutscher Unterstützung: Plugin, OBS-Dateien und diese Anleitung gibt es auch auf Deutsch.

Der Name verbindet die japanischen Wörter *iro* (Farbe) und *kira* (funkeln), genau wie bei einem Shiny.

3DS-Plugin (`.3gx`) für Pokémon Ultrasonne und Ultramond (Version 1.0 oder Update 1.2). Es zählt wilde Begegnungen und SOS-Rufe automatisch, Eier von Hand. Kein Cheat: Es liest nur mit und ändert weder deine Pokémon noch deinen Spielstand.

**Stand:** Ultrasonne und Ultramond mit Update 1.2 wurden auf einem echten 3DS (Nexus3DS) und im Emulator Azahar getestet. Version 1.0 beider Spiele und die Shiny-Animation wurden nur im Emulator getestet. SOS-Ketten wurden im Spiel bis 11 Helfer getestet, längere nur mit automatischen Tests.

**Die beiden Dateien zum Herunterladen**

| Datei | Was sie macht | Brauchst du sie? |
|---|---|---|
| [`Irokira.3gx`](../../releases/latest/download/Irokira.3gx) | Der Zähler selbst. Er läuft zusammen mit dem Spiel auf dem 3DS oder im Emulator, zählt für dich und zeigt die Zahlen auf dem Bildschirm. | Immer |
| [`receiver.py`](../../releases/latest/download/receiver.py) | Ein kleines Programm für den PC. Es empfängt die Zahlen vom Spiel und speichert sie als Textdateien, damit OBS sie in deinem Stream zeigen kann. | Nur zum Streamen mit OBS |

## Inhalt

**Zuerst, für beide**
1. [Vorbereiten](#1-vorbereiten)

**Dann eins von beiden**

2. [Auf dem 3DS einrichten](#2-auf-dem-3ds-einrichten)
3. [Im Emulator Azahar einrichten](#3-im-emulator-azahar-einrichten)

**Danach wieder für beide**

4. [Deine erste Jagd](#4-deine-erste-jagd)
5. [Bedienung](#5-bedienung)
6. [Zahlen in OBS anzeigen](#6-zahlen-in-obs-anzeigen) (nur zum Streamen)
7. [Wenn etwas nicht geht](#7-wenn-etwas-nicht-geht)

**Für Entwickler**

8. [Bauen](#8-bauen)
9. [Quellen und Lizenz](#9-quellen-und-lizenz)

## 1. Vorbereiten

Das brauchst du immer, egal ob 3DS oder Emulator:

1. **Pokémon Ultrasonne oder Ultramond, Version 1.0 (ohne Update) oder Update 1.2.** Mit Update 1.2 steht im Hauptmenü des Spiels auf dem unteren Bildschirm oben rechts „Ver. 1.2“. Steht dort nichts, hast du Version 1.0. Update 1.1 ist ungetestet.
2. **Das Plugin:** Lade [`Irokira.3gx`](../../releases/latest/download/Irokira.3gx) herunter.

Auf dem 3DS brauchst du außerdem ein gemoddetes Gerät, wie du das prüfst, steht in Schritt 2.

Weiter geht es mit [Schritt 2 für den 3DS](#2-auf-dem-3ds-einrichten) oder [Schritt 3 für den Emulator](#3-im-emulator-azahar-einrichten).

## 2. Auf dem 3DS einrichten

**Dein 3DS muss gemoddet sein.** Ein 3DS, wie er aus dem Laden kommt, kann keine Plugins laden. Er braucht die Custom Firmware **Luma3DS ab Version 13** oder **Nexus3DS**, eine Variante von Luma3DS. Das geht auf jedem 3DS und 2DS.

**So prüfst du es:** Schalte den 3DS ein und drücke im Home-Menü **L + Steuerkreuz runter + Select**. Geht ein Menü namens „Rosalina“ auf, ist dein Gerät gemoddet und es kann weitergehen. Passiert nichts, ist es das nicht. Wie man das ändert, steht auf [3ds.hacks.guide](https://3ds.hacks.guide) (englisch).

**Außerdem brauchst du** eine Möglichkeit, die SD-Karte an den PC zu stecken, zum Beispiel einen Kartenleser.

**Ältere Modelle:** Auf Geräten ohne „New“ im Namen (3DS, 3DS XL, 2DS) geht Luma3DS mit dem Speicher für Plugins anders um. Dort ist Irokira nicht getestet. Startet das Spiel nicht, schalte den Plugin Loader wieder aus.

### Plugin kopieren

1. Schalte den 3DS aus und stecke die SD-Karte in den PC. Sie erscheint wie ein USB-Stick.
2. Lege auf der SD-Karte diese Ordner ineinander an, falls es sie noch nicht gibt. Den Ordner `luma` gibt es meist schon:

   | Spiel | Ordner |
   |---|---|
   | Ultrasonne | `luma` → `plugins` → `00040000001B5000` |
   | Ultramond | `luma` → `plugins` → `00040000001B5100` |

3. Kopiere `Irokira.3gx` in den innersten Ordner, also den mit der langen Nummer. Dort darf keine andere `.3gx`-Datei liegen, denn es läuft immer nur ein Plugin pro Spiel.
4. Stecke die SD-Karte wieder in den 3DS und schalte ihn ein.

### Plugin-Loader einschalten

1. Drücke **L + Steuerkreuz runter + Select**. Das Rosalina-Menü geht auf.
2. Stelle **Plugin Loader** auf **Enabled**.
3. Wähle im selben Menü **Save settings**, sonst ist er nach einem Neustart wieder aus.
4. Schließe das Menü mit **B** und starte das Spiel.

### Aktualisieren und entfernen

- **Aktualisieren:** Ersetze die alte `Irokira.3gx` auf der SD-Karte. Deine Jagden bleiben erhalten.
- **Kurz ausschalten:** Stelle den Plugin Loader im Rosalina-Menü auf **Disabled**.
- **Entfernen:** Lösche `Irokira.3gx`.

Weiter mit [Schritt 4: Deine erste Jagd](#4-deine-erste-jagd).

## 3. Im Emulator Azahar einrichten

Dieser Teil ist für sich allein vollständig, den 3DS-Teil musst du dafür nicht lesen. Azahar ist ein Programm, das 3DS-Spiele am PC ausführt. Getestet ist alles mit Azahar 2127.1.1.

### Spiel und Update installieren

Läuft Ultrasonne oder Ultramond schon in Azahar, überspringst du das.

1. Wähle in Azahar **Datei → CIA installieren...** und dann die Datei deines Spiels.
2. Hast du das Update 1.2, installierst du es genauso. Der Zähler läuft auch ohne Update.
3. Meldet Azahar, dass die Datei verschlüsselt ist, kann es sie nicht benutzen. In der Meldung steht ein Link mit einer Erklärung der Azahar-Entwickler.
4. Starte das Spiel einmal und schau, ob es läuft. Mit Update 1.2 steht im Hauptmenü des Spiels auf dem unteren Bildschirm „Ver. 1.2“, bei Version 1.0 nichts.

### Plugin kopieren

Ein Plugin ist ein kleines Zusatzprogramm, das zusammen mit dem Spiel läuft. Azahar sucht es auf seiner „SD-Karte“. Das ist einfach ein Ordner auf deinem PC.

1. Lade [`Irokira.3gx`](../../releases/latest/download/Irokira.3gx) herunter.
2. Beende das Spiel. Wähle in Azahar **Datei → Öffne den Azahar-Ordner → SDMC Ordner**. Ein Ordner geht auf, das ist die SD-Karte des Emulators.
3. Lege darin diese Ordner ineinander an, falls es sie noch nicht gibt:

   | Spiel | Ordner |
   |---|---|
   | Ultrasonne | `luma` → `plugins` → `00040000001B5000` |
   | Ultramond | `luma` → `plugins` → `00040000001B5100` |

4. Kopiere `Irokira.3gx` in den innersten Ordner, also den mit der langen Nummer. Dort darf keine andere `.3gx`-Datei liegen.

### Plugin-Loader einschalten

Azahar lädt Plugins nur, wenn du es einmal erlaubst:

1. Wähle **Emulation → Konfigurieren...** und öffne **System**.
2. Hake **3GX-Plugin-Loader aktivieren** an und bestätige mit **OK**.
3. Starte das Spiel und lade deinen Spielstand.

Beim Start erscheint auf dem oberen Bildschirm unten rechts kurz „Irokira geladen“ und oben links „Irokira: keine Jagd (L + Start)“. Dann läuft das Plugin.

**Steht dort alles auf Englisch** („Irokira: no hunt“)? Das ist normal, solange Azahar auf Englisch eingestellt ist. So wird es deutsch:

1. Lade deinen Spielstand und drücke **Select** (Taste N).
2. Gehe mit dem Steuerkreuz (Taste G) nach unten zu **Sprache / Language** und bestätige mit **A**.
3. Starte das Spiel neu, dann ist auch das Menü deutsch.

### Welche Tasten du drückst

Diese Anleitung nennt die Tasten so, wie sie auf dem 3DS heißen. Mit der Standardbelegung von Azahar sind das auf der Tastatur:

| 3DS | Tastatur | Was es im Plugin macht |
|---|---|---|
| L + Start | Q + M | Tasten-Panel öffnen |
| L + Runter | Q + G | Anzeige wechseln: flache Leiste, große Zahl, aus |
| L + Hoch | Q + T | Pause / weiter |
| L + Rechts | Q + H | +1 |
| L + Links | Q + F | −1 |
| Select | N | Plugin-Menü |
| A / B | A / S | bestätigen / zurück im Plugin-Menü |
| Steuerkreuz | T, G, F, H | im Plugin-Menü hoch, runter, links, rechts |
| L + R + Start | Q + W + M | Soft-Reset des Spiels |

Mit „Hoch“, „Runter“, „Links“ und „Rechts“ ist das Steuerkreuz gemeint, nicht das Schiebepad, mit dem du läufst. Halte Q gedrückt und drücke dann die andere Taste. Der Touchscreen ist der untere Bildschirm, tippen heißt dort mit der Maus klicken. Benutzt du einen Controller oder hast du die Tasten geändert, findest du sie unter **Emulation → Konfigurieren... → Steuerung**.

### Aktualisieren und entfernen

- **Aktualisieren:** Beende das Spiel, ersetze die alte `Irokira.3gx` durch die neue und starte das Spiel normal. Benutze beim ersten Mal nicht **Emulation → Spielstand laden**, denn in diesen Speicherständen von Azahar steckt noch das alte Plugin. Der normale Spielstand im Spiel ist in Ordnung. Deine Jagden bleiben erhalten.
- **Kurz ausschalten:** Nimm den Haken bei **3GX-Plugin-Loader aktivieren** weg.
- **Entfernen:** Lösche `Irokira.3gx`.

Weiter mit [Schritt 4: Deine erste Jagd](#4-deine-erste-jagd).

## 4. Deine erste Jagd

Ab hier ist auf dem 3DS und im Emulator alles gleich. Welche Tasten das im Emulator sind, zeigt [diese Tabelle](#welche-tasten-du-drückst).

**Vorab:** Steht beim Start des Spiels oben links „keine Jagd (L + Start)“, läuft das Plugin. Im Plugin-Menü bewegst du dich mit dem **Steuerkreuz**, bestätigst mit **A** und gehst mit **B** zurück. Lade zuerst deinen Spielstand.

![1: Tasten-Panel, 2: Liste der Jagden, 3: Name eingeben, 4: Art der Jagd](docs/hunt-de.png)

Die Nummern im Bild passen zu den Schritten:

1. Drücke im Spiel **L + Start**. Auf dem Touchscreen erscheint das Tasten-Panel.
2. Tippe im Panel auf **Jagden** und dann auf **+ Neue Jagd**.
3. Tippe auf dem Touchscreen den Namen des Pokémon ein, zum Beispiel `Iscalar`, und dann rechts auf **⏎**. Damit ist es automatisch dein Ziel. Umlaute schreibst du als ae, oe, ue, und englische Namen gehen auch.
4. Tippe auf die Art der Jagd:

   | Art | Wofür | Was zählt |
   |---|---|---|
   | Wilde Begegnungen | Gras, Höhle, Surfen | dein Ziel als große Zahl, alle wilden Pokémon daneben |
   | SOS-Kette | herbeigerufene Pokémon | genauso, mit besseren Chancen bei langer Kette |
   | Soft-Reset | feste Begegnungen, Legendäre | nur das Ziel |
   | Eier (Masuda) | Zucht | nur von Hand mit **L + Rechts** |

Unten rechts steht kurz „Neue Jagd: Iscalar (Ziel erkannt)“.

- **Name unbekannt?** Das Plugin fragt vorher nach. Mit „Namen ändern“ verbesserst du einen Tippfehler.
- **Später ändern:** Drücke **Select**. „Jagd umbenennen“ ändert den Namen und kann auch gleich das Ziel setzen. „Ziel-Pokémon wählen“ ändert nur das Ziel.

Fertig. Ab jetzt zählt das Plugin mit und speichert nach jeder Begegnung. Trainerkämpfe zählen nicht. Den Schillerpin erkennt es selbst in deinem Beutel. In einer SOS-Kette gilt die angezeigte Chance für den nächsten Helfer.

**Du hast schon vorher gezählt?** Drücke **Select** und trage deinen Stand unter „Zählerstand setzen“ ein.

**Andere Sprache?** Das Plugin ist auf einem deutschen Gerät deutsch, sonst englisch. Umstellen kannst du es mit **Select** unter „Sprache / Language“. Das Menü wechselt beim nächsten Spielstart.

## 5. Bedienung

| Tasten | Funktion |
|---|---|
| **L + Start** | Tasten-Panel mit Tempo und Jagdzeit |
| **L + Runter** | Anzeige wechseln: flache Leiste, große Zahl, aus |
| **L + Hoch** | Pause / weiter |
| **L + Rechts** | +1 von Hand |
| **L + Links** | −1, nimmt die letzte Begegnung zurück. Ein Shiny-Fund bleibt, „Shiny-Fund zurücksetzen“ im Menü entfernt das Gold |
| **Select** | Menü mit allen Optionen |

Zwischen diesen drei Anzeigen wechselst du mit **L + Runter**: große Zahl, flache Leiste, aus.

![Große Zahl, flache Leiste und keine Anzeige im Kampf](docs/counter-de.png)

So liest du die Anzeige:

| Teil | Bedeutung |
|---|---|
| `38` | Begegnungen mit deinem Ziel, nach einem Shiny golden, genau wie der rote Rand der flachen Leiste |
| `Kette 11` | SOS-Kette, bisher 11 Helfer (bei SOS-Jagden steht sie in der flachen Leiste statt des Namens) |
| `1/586` | Shiny-Chance der nächsten Begegnung |
| `Alle 131` | alle wilden Pokémon zusammen |
| `Phase 2: 19` | zweite Phase, 19 Begegnungen seit dem letzten Shiny |
| `Pause` | Zählen ist pausiert |
| Strich unten | wie wahrscheinlich ein Shiny bis jetzt gewesen wäre, voll heißt fast sicher |

Ist die Anzeige im Weg, verschiebst du sie mit **Select** unter „Anzeige-Ecke wählen“ in eine andere Ecke.

Das Menü und ein Shiny im Archiv („Gefundene Shinys“):

![Plugin-Menü und ein Eintrag im Archiv](docs/menu-de.png)

Das Spiel selbst bekommt die L-Kürzel nicht mit. **L + R + Start** ist weiter der normale Soft-Reset.

### Ziel, Phasen und Tempo

- **Ziel-Pokémon:** Heißt eine neue Jagd wie ein Pokémon, ist es das Ziel. Ändern im Menü unter „Ziel-Pokémon wählen“ (Umlaute als ae, oe, ue; englische Namen gehen auch).
- **Zählung:** Die große Zahl sagt, wie oft du dein Ziel getroffen hast. „Alle“ daneben ist die Zahl aller wilden Pokémon, denn jedes davon kann shiny sein. Beim Soft-Reset zählt nur das Ziel. Ohne Ziel zählt die große Zahl jedes Pokémon.
- **Phasen:** Jedes Shiny beginnt eine neue Phase, die Jagd läuft weiter.
- **Archiv:** Jedes Shiny steht mit Datum, Anzahl und Jagdzeit im Menü unter „Gefundene Shinys“ und in `finds.txt`.
- **Schillerpin:** Wird im Beutel erkannt.
- **Wo die angezeigte Chance nicht stimmt:** Gewöhnliche Pokémon in Ultrapforten haben [eigene Chancen bis 36 %](https://www.smogon.com/ingame/guides/ultra_space_guide), das Plugin zeigt trotzdem die normale. Bei Legendären und Ultrabestien dort stimmt die Anzeige. Bei Geschenk-Pokémon hilft der Schillerpin sehr wahrscheinlich nicht, es bleibt also bei 1/4096.
- **Tempo:** Begegnungen pro Stunde und Jagdzeit. Lücken über 10 Minuten gelten als Pause.

**Findest du ein Shiny**, wird es im Archiv eingetragen, und eine neue Phase beginnt. Die Liste steht im Menü unter „Gefundene Shinys“. Ist es dein Ziel, wird die Zahl golden. **Ohne Spoiler:** Anzeige und OBS ändern sich erst, wenn die Funkel-Animation beginnt, spätestens nach dem Kampf. Einen Alarm gibt es nicht, also schau hin, bevor du flüchtest oder neu startest.

Alle Daten liegen auf der SD-Karte in `luma/plugins/Irokira/`, im Emulator im Ordner `sdmc`. Kopiere den Ordner ab und zu woandershin, dann hast du eine Sicherung. Lösche ihn nur, wenn du deine Zählerstände loswerden willst.

## 6. Zahlen in OBS anzeigen

Das Plugin schickt seine Zahlen an ein kleines Programm auf deinem PC, den Empfänger. Der schreibt jede Zahl in eine eigene Textdatei, und OBS zeigt diese Dateien an. Du richtest drei Dinge ein, in dieser Reihenfolge:

| Teil | Wo | Was du dort machst |
|---|---|---|
| **A** | am PC | den Empfänger `receiver.py` starten |
| **B** | im Spiel, auf dem 3DS oder im Emulator | PC-Adresse eintragen und das Senden einschalten |
| **C** | in OBS, am PC | auswählen, welche Zahlen du zeigst und wie sie aussehen |

Für Teil A und B musst du nichts in OBS machen, für Teil C nichts im Spiel. Das Spielbild wird dabei nicht übertragen, nur die Zahlen.

### Teil A: am PC (einmalig)

1. Installiere [Python](https://www.python.org/downloads/), Version 3.10 oder neuer.
2. Lege einen neuen Ordner an, den du leicht wiederfindest, zum Beispiel `Dokumente\Irokira`. Lade [`receiver.py`](../../releases/latest/download/receiver.py) herunter und lege die Datei dort hinein. **In diesem Ordner erscheinen später die Textdateien für OBS.**
3. Starte sie per Doppelklick. Ein Fenster mit Text geht auf. Öffnet sich die Datei stattdessen in einem Editor, oder fragt Windows, mit welcher App, klicke sie mit der rechten Maustaste an und wähle **Öffnen mit → Python**. Unter Linux und macOS: `python3 receiver.py`.
4. Fragt die Windows-Firewall nach, erlaube den Zugriff für **private Netzwerke**.
5. Das Fenster zeigt „Adresse für das Plugin“, zum Beispiel `192.168.178.20`. Die brauchst du gleich. Lass das Fenster offen.

### Teil B: im Spiel, auf dem 3DS oder im Emulator (einmalig)

Das machst du alles im Plugin-Menü, während das Spiel läuft, nicht in OBS.

![PC-Adresse eingeben, dann „An OBS senden“ mit Haken](docs/obs-de.png)

1. **3DS:** Er muss im selben Heimnetz sein wie der PC. **Emulator:** Auch hier nimmst du die Adresse aus Teil A, selbst wenn alles auf einem PC läuft.
2. Drücke **Select** und öffne **PC-Adresse für OBS**.
3. Die Adresse besteht aus vier Zahlen. Gib sie nacheinander ein und tippe nach jeder auf **⏎**. Stimmt eine Zahl schon, tippst du nur auf **⏎**. Mit `⌫` löschst du.
4. Wähle im selben Menü **An OBS senden** und drücke **A**. Ein Haken erscheint.
5. Schließe das Menü mit **B**. Es erscheint „OBS: ab dem naechsten Spielstart aktiv“. Starte das Spiel neu, zum Beispiel mit **L + R + Start**.
6. Lade nach dem Neustart deinen Spielstand. Es erscheint „OBS: sendet“. Diese Meldung kommt nur beim ersten Mal, damit sie später nicht stört.

Im Spiel bist du damit fertig.

### Wo liegen die Textdateien?

Am PC, in dem Ordner, in den du `receiver.py` gelegt hast. Sobald die ersten Zahlen ankommen, erscheint dort ein neuer Ordner `werte` mit allen Textdateien:

```
Dokumente\Irokira
├── receiver.py
└── werte
    ├── begegnungen-gesamt.txt
    ├── begegnungen-ziel-pokemon.txt
    ├── jagd-name.txt
    └── ...
```

- **Du findest den Ordner nicht?** Das Fenster von `receiver.py` zeigt seinen Pfad hinter „Dateien für OBS“ an.
- **Es gibt keinen Ordner `werte`?** Dann sind noch keine Zahlen angekommen. Prüfe Teil B oder schau unter [Wenn etwas nicht geht](#7-wenn-etwas-nicht-geht).
- **Beim englischen Plugin** heißt der Ordner `values`, und die Dateien haben englische Namen.

### Teil C: in OBS, am PC (einmalig)

Das machst du alles im Programm OBS. Der 3DS oder der Emulator läuft einfach weiter.

1. Klicke bei „Quellen“ auf **+** und wähle **Text (GDI+)**, unter Linux und macOS **Text (FreeType 2)**.
2. Hake **Aus Datei lesen** an, klicke auf **Durchsuchen** und gehe in den Ordner `werte` ([wo ist der?](#wo-liegen-die-textdateien)). Wähle eine Datei, zum Beispiel `begegnungen-gesamt.txt`.
3. Stelle Schrift, Farbe und Größe ein und zieh den Text an seinen Platz.
4. Wiederhole das für jeden Wert, den du zeigen willst.

Diese Dateien liegen im Ordner `werte`:

| Datei | Inhalt | Beispiel |
|---|---|---|
| `jagd-name.txt` | Name der Jagd | Viridium |
| `begegnungen-gesamt.txt` | alle Begegnungen | 405 |
| `begegnungen-ziel-pokemon.txt` | nur das Ziel-Pokémon | 38 |
| `phase-nummer.txt` | Phase | 2 |
| `begegnungen-seit-letztem-shiny.txt` | Begegnungen seit dem letzten Shiny | 20 |
| `shiny-chance.txt` | Chance pro Begegnung | 1/1366 |
| `wahrscheinlichkeit-bis-jetzt.txt` | Wahrscheinlichkeit bis hierhin | 1,5 % |
| `begegnungen-pro-stunde.txt` | Begegnungen pro Stunde | 62 |
| `jagdzeit.txt` | Jagdzeit (Stunden:Minuten) | 6:30 |
| `sos-kette.txt` | SOS-Kette | 31 |
| `pause-status.txt` | „Pause“ oder leer | |
| `letztes-shiny-pokemon.txt` | letzter Fund dieser Jagd | Viridium |
| `alles-in-einer-zeile.txt` | das Wichtigste in einer Zeile | Viridium  405  1/1366 |

### Bei jedem Stream

Ist alles eingerichtet, bleibt nur noch das:

1. **PC:** `receiver.py` starten und das Fenster offen lassen.
2. **3DS oder Emulator:** Spiel starten und Spielstand laden. „An OBS senden“ ist noch eingeschaltet.
3. **OBS:** Nichts zu tun, die Zahlen ändern sich von selbst.

**Solange das Senden an ist, geht im Spiel kein Funk mit anderen Spielern.** Zum Tauschen oder Kämpfen schalte es aus und starte das Spiel neu.

## 7. Wenn etwas nicht geht

### Auf beiden

| Problem | Lösung |
|---|---|
| Beim Spielstart passiert nichts | Plugin-Loader an? Datei im richtigen Ordner? Nur eine `.3gx` darin? |
| „Spielversion unbekannt“ | Der Zähler braucht Version 1.0 (ohne Update) oder Update 1.2. Mit Update 1.1 installiere das Update 1.2 |
| Die Zahl ist nicht zu sehen | Erst den Spielstand laden, dann **L + Runter** drücken |
| Es wird nichts gezählt | Steht „Pause“ da? **L + Hoch** drücken. Beim Soft-Reset zählt nur das Ziel, prüfe es unter „Ziel-Pokémon wählen“. |
| „Speichern fehlgeschlagen“ | Schalte das Gerät aus und prüfe den Sperrschieber der SD-Karte und den freien Platz. Bis dahin gehen neue Zählungen beim Beenden des Spiels verloren |
| Ein Pokémon zu viel oder zu wenig | **L + Links** oder **L + Rechts** |
| „hunts.txt nicht lesbar“ | Spiel neu starten. Bleibt es so, prüfe die SD-Karte. Das Plugin überschreibt die Datei in diesem Zustand nicht |
| „OBS: erst im Menue die PC-Adresse eintragen“ | Schritt 6, [Teil B](#teil-b-im-spiel-auf-dem-3ds-oder-im-emulator-einmalig) |
| „OBS: ab dem naechsten Spielstart aktiv“ | Spiel einmal neu starten |
| „OBS: sendet“, aber am PC kommt nichts an | Stimmt die PC-Adresse noch? Firewall erlaubt? |
| Ich finde die Textdateien für OBS nicht | Sie liegen im Ordner `werte` neben `receiver.py`, siehe [Wo liegen die Textdateien?](#wo-liegen-die-textdateien) |
| „Port 5005 ist belegt“ | Das Programm läuft schon in einem anderen Fenster |
| Das Fenster von `receiver.py` geht sofort wieder zu | Python fehlt oder ist zu alt. Installiere es, siehe [Teil A](#teil-a-am-pc-einmalig) |

### Nur auf dem 3DS

| Problem | Lösung |
|---|---|
| Das Plugin lädt unter Nexus3DS nicht, oder ein anderes lädt | Nexus3DS merkt sich für jedes Spiel das gewählte Plugin. Halte beim Spielstart **Select** gedrückt und wähle `Irokira.3gx` |
| Der Plugin Loader ist nach jedem Neustart aus | Im Rosalina-Menü **Save settings** wählen |
| „OBS: kein Netzwerk“ | WLAN eingeschaltet? Verbindung in den Systemeinstellungen testen |
| „OBS: sendet“, aber am PC kommt nichts an | 3DS und PC im selben Netz? Nicht im Gast-WLAN? |

### Nur im Emulator

| Problem | Lösung |
|---|---|
| Nach einem Update läuft noch die alte Version | Keinen Savestate laden, sondern normal vom Spielstand starten |
| Das Plugin ist englisch | Der Emulator steht auf Englisch. Mit **Select** unter „Sprache / Language“ umstellen |

Hilft das nicht, schau in `luma/plugins/Irokira/log.txt`. Dort steht auf Englisch, wie weit das Plugin beim letzten Start gekommen ist.

**Klappt es immer noch nicht, oder hast du einen Fehler gefunden?** Schreib ein [Issue](../../issues) und hänge `log.txt` an. Nenne dabei bitte dein Gerät oder den Emulator, das Spiel und die Version von Irokira. Deutsch und Englisch sind beide in Ordnung.

## 8. Bauen

Du brauchst [devkitPro](https://devkitpro.org/wiki/Getting_Started) mit der Paketgruppe `3ds-dev`, dazu `libctrpf` und `3gxtool` von [ThePixellizerOSS](https://gitlab.com/thepixellizeross/ctrpluginframework). Getestet mit devkitARM r68, libctru 2.7.1, libctrpf 0.8.0 und 3gxtool 1.3.

Dem Paket `libctrpf` fehlen einige Header, die dieses Plugin braucht, zum Beispiel `csvc.h`. Kopiere die fehlenden Dateien aus `Library/include` im [Quellcode von CTRPluginFramework](https://gitlab.com/thepixellizeross/ctrpluginframework) nach `/opt/devkitpro/libctrpf/include`.

Danach im Projektordner ausführen, unter Windows in der MSYS2-Shell von devkitPro:

```
./build.sh
```

Das Ergebnis ist `irokira-release.3gx`.

Tests am PC:

```
g++ -o /tmp/test_pk7 test_pk7.cpp && /tmp/test_pk7
g++ -o /tmp/test_hunt test_hunt.cpp && /tmp/test_hunt
g++ -o /tmp/test_ui test_ui.cpp && /tmp/test_ui > /dev/null
python test_receiver.py
```

## 9. Quellen und Lizenz

Copyright (C) 2026 X-Baxinator-X. Dieses Projekt steht unter der [GNU General Public License v3.0](LICENSE). Du darfst es benutzen, ändern und weitergeben. Gibst du es weiter, muss der Quellcode unter derselben Lizenz dabei sein.

| Projekt | Wofür | Lizenz |
|---|---|---|
| [pkm-rs](https://github.com/zaksabeast/pkm-rs) | PK7-Entschlüsselung und Testdaten | GPL-3.0 |
| [PokeReader](https://github.com/zaksabeast/PokeReader) | Speicheradressen | GPL-3.0 |
| [PKHeX](https://github.com/kwsch/PKHeX) | Listen der Pokémon-Namen | GPL-3.0 |
| [3DSShinyHunter](https://github.com/SirSnorealot/3DSShinyHunter) | Adresse des SOS-Helfers | GPL-2.0 |
| [AlolanCTRPluginFramework](https://github.com/biometrix76/AlolanCTRPluginFramework) | Adresse des Kampf-Zustands | GPL-3.0 |
| [CTRPluginFramework](https://gitlab.com/thepixellizeross/ctrpluginframework) | Plugin-Gerüst, Teil der `.3gx` | eigene Lizenz, siehe dort `LICENSE.txt` |
| [libctru](https://github.com/devkitPro/libctru) | 3DS-Bibliothek, Teil der `.3gx` | zlib |

Das Plugin ist mit Hilfe von Claude Code entstanden.

Das ist ein inoffizielles Fanprojekt. Es steht in keiner Verbindung zu Nintendo, Game Freak, Creatures oder The Pokémon Company. Pokémon und die Namen der Pokémon sind Marken ihrer Inhaber. Das Projekt enthält keine Spieldateien. Benutzung auf eigene Gefahr.

[Back to top / nach oben](#readme)
