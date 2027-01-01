"""Test only: every new wild Pokemon becomes shiny in the running Ultra Sun 1.2 ("off" = normal again).
Patches the shiny roll loop at 0x320D1C (found for update 1.2, refuses anything else)."""
import sys
from rc import connect, select_game

c = connect(); select_game(c)
OFF, ON, AT = "3ceeffeb", "120000ea", 0x320D1C
assert c.read_memory(AT, 4).hex() in (OFF, ON), "not Ultra Sun 1.2"
c.write_memory(AT, bytes.fromhex(OFF if "off" in sys.argv else ON))
print("shiny roll", "normal" if c.read_memory(AT, 4).hex() == OFF else "always shiny")
