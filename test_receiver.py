import sys
sys.path.insert(0, "obs")
from receiver import NAMES, parse

assert parse(b"SHINY2\nname\tInkay\ncount\t7\nstatus\t") == {
    "values/hunt-name": "Inkay", "values/encounters-total": "7", "values/pause-status": ""}
assert parse("SHINY2\nname\tFlabébé\nzahl\t405".encode()) == {
    "werte/jagd-name": "Flabébé", "werte/begegnungen-gesamt": "405"}
assert parse(b"SHINY2\n../evil\tx\nC:/x\ty\nbroken") == {}  # no foreign file names
assert parse(b"") == parse(b"\xff\xfe") == parse(b"SHINY3\ncount\t1") == {}
# The plugin sends exactly these names
source = "".join(p.read_text(encoding="utf-8") for p in __import__("pathlib").Path("Sources").glob("*.?pp"))
for de, en in zip(NAMES["werte"], NAMES["values"]):
    assert (f'{{"{de}", ' if de == en else f'{{T("{de}", "{en}"), ') in source, (de, en)
print("ok")
