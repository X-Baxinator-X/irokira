# Turns the output of test_ui into images. Needs Pillow
import sys
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont
F = "/usr/share/fonts/truetype/dejavu/"
small, large = ImageFont.truetype(F + "DejaVuSansMono.ttf", 9), ImageFont.truetype(F + "DejaVuSans.ttf", 13)
images = {}
for line in sys.stdin:
    a = line.rstrip("\n").split("\t")
    rgb = lambda t: tuple(map(int, t.split(",")))
    if a[0] == "N":
        images[a[1]] = b = Image.new("RGB", (int(a[2]), 240), (111, 168, 98)); d = ImageDraw.Draw(b)
    elif a[0] == "R":
        x, y, w, h = map(int, a[1:5]); k = (x, y, x + w - 1, y + h - 1)
        d.rectangle(k, **({"fill": rgb(a[5])} if a[6] == "1" else {"outline": rgb(a[5])}))
    else:
        d.text((int(a[1]), int(a[2])), a[4], rgb(a[3]), font=small if a[0] == "L" else large)
for n, b in images.items():
    b.resize((b.width * 2, 480), Image.NEAREST).save(Path(sys.argv[1]) / (n + ".png"))
