"""Puts screenshots next to each other: python montage.py OUT.png A.png B.png ..."""
import sys
from PIL import Image

imgs = [Image.open(n).convert("RGB") for n in sys.argv[2:]]
out = Image.new("RGB", (sum(i.width for i in imgs) + 6 * (len(imgs) - 1), max(i.height for i in imgs)), "white")
x = 0
for i in imgs:
    out.paste(i, (x, 0)); x += i.width + 6
out.save(sys.argv[1])
