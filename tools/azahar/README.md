# Testing in Azahar

Scripts to drive a portable [Azahar](https://azahar-emu.org/) without mouse or keyboard, through its RPC server. They never touch the game files, you need your own dumped copy of Ultra Sun or Ultra Moon.

## Set up once

1. Use a separate, portable Azahar for testing, not the one you play with: the scripts stop and start it, and the smoke test changes its hunts.
2. Install the game (and update 1.2 if you want) there, load your save, and save once standing next to tall grass.
3. In Azahar: **Emulation → Configure → System:** tick **Enable 3GX plugin loader**. **Debug:** tick **Enable RPC server**.
4. Also in **Configure → General:** untick **Pause emulation when in background**. On Windows the scripts start Azahar minimized, so it does not get in your way (`AZAHAR_SHOW=1` shows it).
5. Tell the scripts where it is: `export AZAHAR_DIR=/path/to/portable/azahar` (the folder with `azahar.exe` and `user/`). On Linux also set `AZAHAR_BIN` to the Azahar program.

`AzaharRPC.py` is the RPC client of the Azahar project (GPL-2.0 or later), copied unchanged.

## Scripts

| Script | What it does |
|---|---|
| `start.sh [plugin.3gx] [sun\|moon]` | stops the test Azahar, copies the plugin into the game's folder and starts the game |
| `smoke.sh [plugin.3gx] [sun\|moon]` | starts, loads the save, walks into the grass until a battle, then checks that all hooks are on. `PREWALK="circle -154,0 1300"` adds steps to reach the grass |
| `rc.py STEPS` | buttons, touch, Circle Pad, screenshots, memory: see the top of the file |
| `walk.py LOG` | walks left and right until Irokira logs a battle |
| `always_shiny.py [off]` | Ultra Sun 1.2 only: every new wild Pokémon is shiny, to test the shiny hook |
| `montage.py OUT A B ...` | puts screenshots next to each other |
| `pictures.sh en\|de` | takes the README pictures (new hunt, menu, OBS, counter in a battle) and puts them together with `strip.py` into `shots/pictures/`. Check them, then copy them to `docs/` |
| `record.py OUT.irk SECONDS` | records the battle slots for `test_replay.cpp`. Name the file after the expected result, e.g. `wild-1_trainer-0_grass.irk`. It contains the trainer ID and name of the save |

Screenshots land in `tools/azahar/shots/` (not in git).

## Before a release

```
AZAHAR_DIR=... tools/azahar/smoke.sh Irokira.3gx sun
```

with the `Irokira.3gx` from the GitHub Actions run of the release commit. Also check version 1.0 and Ultra Moon if the game code hooks changed.
