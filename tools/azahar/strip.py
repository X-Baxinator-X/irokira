"""Puts the screenshots of pictures.sh together into the README pictures.
Usage: python strip.py SHOTS_FOLDER OUT_FOLDER en|de"""
import os, sys
from PIL import Image, ImageDraw, ImageFont

shots, out, lang = sys.argv[1:4]
try:
    font = ImageFont.truetype("segoeuib.ttf", 22)
except OSError:
    font = ImageFont.load_default()


def strip(name, parts, top_only=False, numbers=False):
    imgs = [Image.open(os.path.join(shots, f"{lang}-{p}.png")).convert("RGB") for p in parts]
    if top_only:
        imgs = [i.crop((0, 0, 400, 240)) for i in imgs]
    img = Image.new("RGBA", (sum(i.width for i in imgs) + 10 * (len(imgs) - 1), imgs[0].height), (0, 0, 0, 0))
    x = 0
    for k, i in enumerate(imgs):
        if numbers:  # numbered circles that the README steps refer to
            d = ImageDraw.Draw(i)
            d.ellipse((6, 6, 38, 38), fill=(192, 44, 56), outline="white", width=2)
            d.text((22, 21), str(k + 1), font=font, fill="white", anchor="mm")
        img.paste(i, (x, 0)); x += i.width + 10
    path = os.path.join(out, f"{name}-{lang}.png")
    img.quantize(256, method=Image.Quantize.FASTOCTREE).save(path, optimize=True)
    print(path, img.size, os.path.getsize(path) // 1024, "KB")


strip("hunt", ["1", "2", "3", "4"], numbers=True)
strip("counter", ["k1", "k3", "k2"], top_only=True)
strip("menu", ["m1", "m3"])
strip("obs", ["m4", "m5"])
