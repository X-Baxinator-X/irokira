"""Records the battle slots of a running Ultra Sun / Ultra Moon for test_replay.cpp.
Usage: python record.py OUT.irk SECONDS
Every ~0.1 s (as often as the plugin looks) it reads the trainer ID and the 5 battle slots
(4 wild slots + SOS helper). Only frames that changed are written.
File: "IRK1", then frames of 4 bytes trainer ID + 5 x 232 bytes slot data.
Note: the data contains your trainer ID and the Pokemon of the battle."""
import sys, time
from rc import connect, select_game

TRAINER_ID = 0x33012818
SLOTS = [0x3002F9A0 + i * 484 for i in range(4)] + [0x30039888]
SIZE = 0xE8

out, seconds = sys.argv[1], float(sys.argv[2])
c = connect(); select_game(c)
frames, last, end = 0, None, time.time() + seconds
with open(out, "wb") as f:
    f.write(b"IRK1")
    while time.time() < end:
        frame = c.read_memory(TRAINER_ID, 4) + b"".join(c.read_memory(a, SIZE) for a in SLOTS)
        if frame != last:
            f.write(frame); frames += 1; last = frame
        time.sleep(0.1)
print("recorded", frames, "changed frames to", out)
