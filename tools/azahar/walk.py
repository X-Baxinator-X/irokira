"""Walks left and right in tall grass until Irokira logs a battle (at most 60 steps).
Usage: python walk.py LOG   (LOG = luma/plugins/Irokira/log.txt of the emulator)"""
import sys, time
from rc import connect

log = sys.argv[1]
before = open(log, encoding="utf-8", errors="replace").read().count("battle:")
c = connect()
for step in range(60):
    c.set_input(circle_pad=(-154 if step % 2 == 0 else 154, 0)); time.sleep(0.6)
    if open(log, encoding="utf-8", errors="replace").read().count("battle:") > before:
        c.set_input(); print("battle after", step + 1, "steps"); sys.exit(0)
c.set_input(); sys.exit("no battle after 60 steps")
