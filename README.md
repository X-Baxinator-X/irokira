<p align="center">
  <img src="docs/banner.png" width="880" alt="Irokira: shiny counter for Pokémon Ultra Sun and Ultra Moon">
</p>

<p align="center">
  <a href="https://github.com/X-Baxinator-X/irokira/releases/latest"><img src="https://img.shields.io/github/v/release/X-Baxinator-X/irokira?color=c49a1a" alt="Latest version"></a>
  <a href="https://github.com/X-Baxinator-X/irokira/releases"><img src="https://img.shields.io/github/downloads/X-Baxinator-X/irokira/total?color=3b4274" alt="Downloads"></a>
  <a href="https://github.com/X-Baxinator-X/irokira/actions/workflows/build.yml"><img src="https://github.com/X-Baxinator-X/irokira/actions/workflows/build.yml/badge.svg" alt="Build"></a>
  <a href="LICENSE"><img src="https://img.shields.io/github/license/X-Baxinator-X/irokira?color=3b4274" alt="License"></a>
</p>

<p align="center">
  <b><a href="https://github.com/X-Baxinator-X/irokira/releases/latest">⬇ Download</a> · <a href="https://github.com/X-Baxinator-X/irokira/releases">What's new</a></b>
</p>

<p align="center">
  <b>English · <a href="README.de.md">Deutsch</a></b>
</p>

<p align="center">
  <img src="docs/screenshot.png" alt="Counter in the game, button panel on the touch screen">
</p>

**A shiny counter that counts by itself.** Irokira is a 3DS plugin (`.3gx`) for Pokémon Ultra Sun and Ultra Moon. It counts every wild encounter and SOS call for you and shows the count and your shiny odds right in the game. Not a cheat: it only watches and never changes your Pokémon or your save.

**What it does**

- Counts wild encounters and SOS calls by itself, eggs by hand
- Shows your target as a big number, plus all wild Pokémon, the SOS chain and the shiny odds
- Detects the Shiny Charm in your bag
- Starts a new phase after every shiny and keeps an archive of your finds
- Shows pace and hunting time, saves after every encounter
- Sends the numbers to OBS for your stream
- English and German

**Supported games**

| Game | Version | Real 3DS | Azahar emulator |
|---|---|---|---|
| Ultra Sun | update 1.2 | ✅ tested | ✅ tested |
| Ultra Moon | update 1.2 | ✅ tested | ✅ tested |
| Ultra Sun / Ultra Moon | 1.0 (no update) | not tested | ✅ tested |
| Ultra Sun / Ultra Moon | update 1.1 | ❌ not supported, install update 1.2 | ❌ |

What is untested or not working yet: [Known limits](#8-known-limits-plans-and-how-to-help).

**Quick start** (for a modded 3DS with Luma3DS 13+ or Nexus3DS)

1. Copy [`Irokira.3gx`](../../releases/latest/download/Irokira.3gx) to `luma/plugins/00040000001B5000/` (Ultra Sun) or `luma/plugins/00040000001B5100/` (Ultra Moon) on the SD card, as the only `.3gx` there.
2. Open the Rosalina menu (**L + D-Pad Down + Select**), set **Plugin Loader** to **Enabled** and choose **Save settings**.
3. Start the game. "Irokira: no hunt (L + Start)" at the top left means it works. Press **L + Start** to begin.

On Nexus3DS, if another plugin or none loads: hold **Select** while the game starts and choose `Irokira.3gx`. New to this, or using the emulator? Follow the full guide below.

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
8. [Known limits, plans and how to help](#8-known-limits-plans-and-how-to-help)

**For developers**

9. [Build](#9-build)
10. [Sources and license](#10-sources-and-license)

## 1. Preparation

You always need this, on the 3DS as well as in the emulator:

1. **Pokémon Ultra Sun or Ultra Moon, version 1.0 (no update) or update 1.2.** Not sure which one you have? Just set everything up: Irokira shows your game and its version at the top of **Select → Help / buttons**. Update 1.1 is not supported, install update 1.2.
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
4. Start the game once and check that it runs.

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

**Coming from version 1.4 or older?** Version 1.5 keeps the hunts in `hunts.ini` instead of `hunts.txt` and moves them over by itself at the first start. `hunts.txt` stays as it is, so an older version still finds your hunts, as they were before the update.

## 6. Show the numbers in OBS

The plugin sends its numbers to a small program on your PC, the receiver. The receiver writes each number to its own text file, and OBS displays these files. You set up three things, in this order:

| Part | Where | What you do there |
|---|---|---|
| **A** | on the PC | start the receiver `receiver.py` |
| **B** | in the game, on the 3DS or in the emulator | turn on sending |
| **C** | in OBS, on the PC | choose which numbers you want to show and how they look |

You do nothing in OBS for parts A and B, and nothing in the game for part C. The game video itself is not transferred, only the numbers.

### Part A: on the PC (once)

1. Install [Python](https://www.python.org/downloads/) 3.10 or newer.
2. Create a new folder where you can easily find it, for example `Documents\Irokira`. Download [`receiver.py`](../../releases/latest/download/receiver.py) and put it in there. **The text files for OBS will appear in this folder later.**
3. Double-click it to start. A window with text opens. If the file opens in an editor instead, or Windows asks which app to use, right-click it and choose **Open with → Python**. On Linux and macOS: `python3 receiver.py`.
4. If the Windows firewall asks, allow access for **private networks**.
5. Keep the window open. It also shows "Address for the plugin", for example `192.168.178.20`. You only need it if nothing arrives later.

### Part B: in the game, on the 3DS or in the emulator (once)

You do all of this in the plugin menu while the game is running, not in OBS.

![Entering the PC address (only if needed), then "Send to OBS" with a check mark](docs/obs-en.png)

1. **3DS:** It must be on the same home network as the PC. **Emulator:** The receiver must run on the same PC.
2. Press **Select**, select **Send to OBS** and press **A**. A check mark appears.
3. Close the menu with **B**. "OBS: active from the next game start" appears. Restart the game, for example with **L + R + Start**.
4. After the restart, load your save. "OBS: sending" appears. This message only comes the first time, so it does not get in the way later.

You are done in the game now. You don't need to enter an address: the 3DS sends the numbers to every device in your home network, the emulator to its own PC, and the receiver picks them up.

**Nothing arrives?** Some routers block this, for example on a guest Wi-Fi. Then enter the address from part A: **Select → PC address for OBS**, the four numbers one by one, **⏎** after each one. `0` as the first number switches back to automatic.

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

<details>
<summary>Show all 13 files</summary>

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

</details>

### For every stream

Once everything is set up, only this is left:

1. **PC:** Start `receiver.py` and keep the window open.
2. **3DS or emulator:** Start the game and load your save. "Send to OBS" is still on.
3. **OBS:** Nothing to do, the numbers update by themselves.

**While sending is on, the game cannot connect to other players.** To trade or battle, turn it off and restart the game.

## 7. Troubleshooting

### Common questions

- **Does it change my save?** No. It only reads what the game shows and writes its own files in `luma/plugins/Irokira/`.
- **Can I use it together with another plugin?** No. Only one plugin runs per game, so `Irokira.3gx` must be the only `.3gx` in the game's folder.
- **Can I still trade and battle with others?** Yes, as long as "Send to OBS" is off.
- **Which game version do I have?** Irokira shows it at the top of **Select → Help / buttons**.

### On both

| Problem | Solution |
|---|---|
| Nothing happens when the game starts | Is the plugin loader on? Is the file in the right folder? Is it the only `.3gx` there? |
| "unknown game version" | The counter needs version 1.0 (no update) or update 1.2. With update 1.1, install update 1.2. When it works, **Select → Help / buttons** shows the version |
| The number is not visible | Load your save first, then press **L + Down** |
| Nothing is counted | Does it say "Paused"? Press **L + Up**. For soft resets only the target counts, check it under "Choose target Pokémon". |
| "saving failed" | Switch the console off and check the lock switch on the SD card and the free space. Until then, new counts are lost when the game ends |
| One Pokémon too many or too few | **L + Left** or **L + Right** |
| "cannot read hunts.ini" | Restart the game. If it stays that way, check the SD card. The plugin does not overwrite the file in this state |
| "OBS: active from the next game start" | Restart the game once |
| "OBS: sending", but nothing arrives on the PC | Did you allow it in the firewall? If yes, enter the PC address by hand, see [part B](#part-b-in-the-game-on-the-3ds-or-in-the-emulator-once). If you entered one: is it still correct? |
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

## 8. Known limits, plans and how to help

**Known limits**

- The shiny animation was only tested in the emulator.
- SOS chains were tested in the game up to 11 helpers, longer chains only by automatic tests.
- Not tested on consoles without "New" in the name (3DS, 3DS XL, 2DS).
- Ordinary Pokémon in Ultra Wormholes show the normal odds, not their real, much higher ones.
- While "Send to OBS" is on, the game cannot connect to other players.

**Planned**

- Counting eggs automatically
- The right odds in Ultra Wormholes
- More games: Sun and Moon, X and Y, Omega Ruby and Alpha Sapphire

**You can help:** Report bugs with `log.txt` in an [issue](../../issues). Tests on a 3DS without "New" and reports from SOS chains longer than 11 helpers are especially welcome.

## 9. Build

<details>
<summary>Show how to build it</summary>

Every push is built and tested by [GitHub Actions](../../actions/workflows/build.yml). The finished `Irokira.3gx` of each run is listed there under "Artifacts", and releases use exactly that file after it passed the emulator test.

To build it yourself you need [devkitPro](https://devkitpro.org/wiki/Getting_Started) with the package group `3ds-dev`, plus git, cmake, a C++ compiler for the PC and Python 3. Tested with devkitARM r68 and libctru 2.7.1.

1. Build and install CTRPluginFramework and 3gxtool in the tested versions, straight from their source code:

   ```
   tools/setup-ctrpf.sh
   ```

2. Build the plugin in the project folder. On Windows, use the MSYS2 shell that comes with devkitPro:

   ```
   ./build.sh
   ```

   The result is `irokira-release.3gx`. The version number is only kept in `irokira.plgInfo`.

3. Tests on the PC: `tools/test.sh`
4. Tests in the Azahar emulator: see [tools/azahar](tools/azahar/README.md).

</details>

## 10. Sources and license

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

The name combines the Japanese words *iro* (color) and *kira* (sparkle), just like a shiny. The plugin was written with the help of Claude Code.

This is an unofficial fan project. It is not affiliated with or endorsed by Nintendo, Game Freak, Creatures or The Pokémon Company. Pokémon and the names of Pokémon are trademarks of their owners. The project contains no game files. Use it at your own risk.

[Back to top](#readme)
