"""Puts a new Irokira.3gx on a 3DS over FTP (for example ftpd), after a backup of the hunts.
Usage: python update_3ds.py HOST[:PORT] Irokira.3gx BACKUP_FOLDER
1. Downloads luma/plugins/Irokira/ and the plugin folders of both games into BACKUP_FOLDER.
2. Uploads Irokira.3gx into both game folders and reads it back to compare.
Never deletes anything. Stops if the data folder looks empty (a slow 3DS can time out
and then shows an empty listing)."""
import ftplib, io, os, sys

GAMES = ("00040000001B5000", "00040000001B5100")  # Ultra Sun, Ultra Moon
DATA = "/luma/plugins/Irokira"

host, _, port = sys.argv[1].partition(":")
plugin, backup = sys.argv[2], sys.argv[3]
new = open(plugin, "rb").read()
ftp = ftplib.FTP()
ftp.connect(host, int(port or 5000), timeout=60)
ftp.login()


def listing(path):
    try:
        return [n.rsplit("/", 1)[-1] for n in ftp.nlst(path)]
    except ftplib.error_perm:
        return []


def fetch(path):
    buf = io.BytesIO()
    ftp.retrbinary("RETR " + path, buf.write)
    return buf.getvalue()


# 1. Backup
files = [(DATA, n) for n in listing(DATA)] + [(f"/luma/plugins/{g}", n) for g in GAMES for n in listing(f"/luma/plugins/{g}")]
if not any(d == DATA for d, _ in files):
    sys.exit(f"{DATA} looks empty: stopping, nothing changed (3DS too slow? try again)")
for folder, name in files:
    if name in (".", ".."):
        continue
    data = fetch(f"{folder}/{name}")
    local = os.path.join(backup, folder.strip("/").replace("/", os.sep), name)
    os.makedirs(os.path.dirname(local), exist_ok=True)
    open(local, "wb").write(data)
    print(f"backup  {folder}/{name}  {len(data)} bytes")

# 2. Upload and check
for g in GAMES:
    path = f"/luma/plugins/{g}/Irokira.3gx"
    ftp.storbinary("STOR " + path, io.BytesIO(new))
    back = fetch(path)
    print(f"upload  {path}  {'ok' if back == new else 'DIFFERENT!'}  {len(back)} bytes")
    if back != new:
        sys.exit("upload not complete, put the file there again before starting the game")
ftp.quit()
print("done. Other .3gx files in the game folders must not be there:",
      [n for _, n in files if n.endswith(".3gx") and n != "Irokira.3gx"] or "none")
