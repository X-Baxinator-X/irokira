"""Receives the values from the Irokira plugin (3DS) and writes each one to its own text file.

OBS: Text (GDI+), "Read from file", for example values/encounters-total.txt
Usage: python receiver.py [port]
"""
import socket
import sys
from pathlib import Path

HERE = Path(__file__).parent
# Folder -> {name in the packet: file name}. The language of the plugin decides which ones arrive
NAMES = {
    "werte": {
        "zeile": "alles-in-einer-zeile",
        "name": "jagd-name",
        "zahl": "begegnungen-gesamt",
        "ziel": "begegnungen-ziel-pokemon",
        "phase": "phase-nummer",
        "seit_shiny": "begegnungen-seit-letztem-shiny",
        "chance": "shiny-chance",
        "erwartet": "wahrscheinlichkeit-bis-jetzt",
        "tempo": "begegnungen-pro-stunde",
        "zeit": "jagdzeit",
        "kette": "sos-kette",
        "status": "pause-status",
        "letztes_shiny": "letztes-shiny-pokemon",
    },
    "values": {
        "line": "all-in-one-line",
        "name": "hunt-name",
        "count": "encounters-total",
        "target": "encounters-target-pokemon",
        "phase": "phase-number",
        "since_shiny": "encounters-since-last-shiny",
        "odds": "shiny-odds",
        "probability": "probability-so-far",
        "pace": "encounters-per-hour",
        "time": "hunting-time",
        "chain": "sos-chain",
        "status": "pause-status",
        "last_shiny": "last-shiny-pokemon",
    },
}


def parse(data):
    """Packet -> {path: content}. Only known names, the network must not choose any paths."""
    head, _, text = data.decode("utf-8", "replace").partition("\n")
    if head != "SHINY2":
        return {}
    values = dict(line.split("\t", 1) for line in text.split("\n") if "\t" in line)
    folder = "values" if "count" in values else "werte"
    return {f"{folder}/{file}": values[n] for n, file in NAMES[folder].items() if n in values}


def own_address():
    """Address in the home network. For UDP, connect only picks the route, nothing is sent."""
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as s:
        try:
            s.connect(("192.168.0.1", 9))
            return s.getsockname()[0]
        except OSError:
            return "?"


def main():
    port = int(sys.argv[1]) if len(sys.argv) > 1 else 5005
    s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    try:
        s.bind(("", port))
    except OSError:
        input(f"Port {port} is in use, the program is probably already running. / "
              f"Port {port} ist belegt, das Programm läuft wohl schon. [Enter]")
        return
    s.settimeout(1)  # otherwise Windows does not react to Ctrl+C
    print("Address for the plugin, only if nothing arrives / Adresse für das Plugin, nur falls nichts ankommt:", own_address())
    print("Files for OBS / Dateien für OBS:", HERE)
    print("Keep this window open. Waiting for the 3DS ... / Fenster offen lassen. Warte auf den 3DS ...", flush=True)
    old = {}
    while True:
        try:
            data, sender = s.recvfrom(2048)
        except TimeoutError:
            continue
        new = {n: v for n, v in parse(data).items() if old.get(n) != v}
        for name, value in new.items():
            path = HERE / f"{name}.txt"
            try:
                path.parent.mkdir(exist_ok=True)
                path.write_text(value, encoding="utf-8")
                old[name] = value
            except OSError:  # file is locked right now: try again with the next packet
                pass
        for line in ("values/all-in-one-line", "werte/alles-in-einer-zeile"):
            if line in new:
                print(sender[0], new[line], flush=True)


if __name__ == "__main__":
    sys.stdout.reconfigure(errors="replace")  # e.g. ♀ in an old console window
    try:
        main()
    except KeyboardInterrupt:
        pass
