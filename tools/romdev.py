"""Build and exercise Gridiron Rush with a local romdev server."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
from urllib.error import HTTPError, URLError
from urllib.request import Request, urlopen

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "build"
FILES = {"gb": "Rush.gb", "c64": "Rush.prg", "snes": "GridironRush.sfc",
         "n64": "GridironRush64.z64"}
SESSION = f"gridiron-rush-{os.getpid()}"


def rpc(tool, **data):
    req = Request("http://localhost:7331/tool/" + tool, json.dumps(data).encode(),
                  {"Content-Type": "application/json", "x-romdev-session": SESSION})
    try:
        with urlopen(req, timeout=300) as response:
            result = json.load(response)
    except HTTPError as exc:
        raise SystemExit(exc.read().decode()[:2000]) from exc
    except URLError as exc:
        raise SystemExit(f"Cannot reach local romdev on port 7331: {exc}") from exc
    if result.get("ok") is False or result.get("error") or result.get("loaded") is False:
        raise SystemExit(str(result)[:2000])
    return result


def run(script, work, *args, stdout=None):
    subprocess.run([sys.executable, str(script), *args], check=True, cwd=work,
                   stdout=stdout)


def prepare(platform, work, checks=False):
    src = ROOT / platform
    work.mkdir(parents=True, exist_ok=True)
    main = work / "main.c"
    if platform in ("gb", "c64"):
        with main.open("wb") as merged:
            run(ROOT / "shared/art.py", work, platform, stdout=merged)
            merged.write((ROOT / "shared/core.c").read_bytes())
            merged.write((src / (platform + ".c")).read_bytes())
        args = {"sourcePath": str(main)}
        if platform == "gb":
            args["codeLoc"] = 512
        return args
    if platform == "snes":
        for name in ("art.py", "typeface.py", "panel.py", "jerseys.py", "sound.py"):
            shutil.copyfile(src / name, work / name)
        for name in ("art.py", "sound.py"):
            run(work / name, work)
        main.write_bytes((work / "defs.h").read_bytes() + (src / "main.c").read_bytes())
        return {"sourcesPaths": {"main.c": str(main), "data.asm": str(work / "data.asm")}}
    music = work / "music.s"
    if not checks or not music.exists():
        run(src / "score.py", work)
    source = (src / "main.c").read_text()
    if checks:
        source = source.split("int main(", 1)[0] + (src / "checks.c").read_text()
    main.write_text(source)
    return {"title": "GRIDIRON RUSH 64", "sourcesPaths": {
        "main.c": str(main), "n64.c": str(src / "n64.c"), "music.s": str(music)}}


# Fingerprint the 48 bytes inserted by rgbfix. Emulators that skip the
# startup sequence can run a cart even if this field has been erased.
GB_LOGO_SHA256 = "daf4cabdc852baa0291849203f0b41fd0b4ecd58e0d7aff4a509f5de4d7f9a2e"


def finalize_gb(data):
    cart = bytearray(data)
    if len(cart) != 32768:
        raise SystemExit("Unexpected GB size")
    if hashlib.sha256(cart[0x104:0x134]).hexdigest() != GB_LOGO_SHA256:
        raise SystemExit("Invalid Game Boy boot logo. Check the romdev rgbfix step.")
    cart[0x134:0x144] = b"GRIDIRON RUSH".ljust(16, b"\0")
    cart[0x14D] = (-sum(cart[0x134:0x14D]) - 25) & 255
    cart[0x14E:0x150] = bytes(2)
    cart[0x14E:0x150] = (sum(cart) & 65535).to_bytes(2, "big")
    return bytes(cart)


def build(platform):
    work = OUT / platform
    target = OUT / FILES[platform]
    raw = work / target.name
    args = prepare(platform, work)
    raw.unlink(missing_ok=True)
    try:
        rpc("build", platform=platform, language="c", output="rom",
            outputPath=str(raw), inline=False, **args)
        data = raw.read_bytes()
        if platform == "gb":
            data = finalize_gb(data)
        if not data:
            raise SystemExit(f"Empty output for {platform}")
        target.write_bytes(data)
    finally:
        raw.unlink(missing_ok=True)
    print(hashlib.sha256(data).hexdigest(), target.name, flush=True)


def test(platform):
    from PIL import Image, ImageChops
    target = OUT / FILES[platform]
    if not target.is_file():
        raise SystemExit(f"Build {platform} first")
    if platform == "gb" and finalize_gb(target.read_bytes()) != target.read_bytes():
        raise SystemExit("Unexpected Game Boy header or checksum")
    work = OUT / platform
    work.mkdir(parents=True, exist_ok=True)
    rpc("loadMedia", platform=platform, path=str(target))
    if platform == "c64":
        # VICE in romdev 0.161.2 routes player one to $DC00 with this setting.
        rpc("input", op="joyport", joyport=1)

    def frame(name, frames, buttons=()):
        path = work / (name + ".png")
        path.unlink(missing_ok=True)
        rpc("input", op="set", ports=[dict.fromkeys(buttons, True)])
        rpc("frame", op="stepAndShot", frames=frames, path=str(path), inline=False)
        image = Image.open(path).convert("RGB")
        if len(image.getcolors(image.width * image.height)) < 4:
            raise SystemExit(f"Blank frame in {path}")
        return image

    start, button, delay, play = {
        "gb": (83, "start", 55, 145), "c64": (200, "b", 73, 170),
        "snes": (40, "start", 18, 145), "n64": (15, "start", 13, 132)
    }[platform]
    title = frame("title", start)
    rpc("input", op="press", button=button, frames=12)
    if platform == "n64":
        rpc("input", op="press", button="start", frames=12)
    rpc("frame", op="step", frames=delay)
    held = ("up", "b" if platform in ("c64", "n64") else "a")
    field = frame("gameplay", play, held)
    moving = frame("moving", 28, held)
    rpc("input", op="set", ports=[{}])
    # A blinking title cursor alone must not pass the kickoff check.
    difference = ImageChops.difference(title, field).convert("L")
    changed = sum(difference.histogram()[12:])
    if changed < title.width * title.height // 5:
        raise SystemExit(f"Did not leave the title screen in {work}")
    if sum(ImageChops.difference(field, moving).convert("L").histogram()[12:]) < field.width * field.height // 100:
        raise SystemExit(f"No screen change in {work}")
    print(platform, "passed title and movement checks", flush=True)
    if platform == "n64":
        args = prepare(platform, work, checks=True)
        path = work / "checks.png"
        path.unlink(missing_ok=True)
        rpc("build", platform=platform, language="c", output="run",
            frames=25, screenshotPath=str(path), inline=False, **args)
        image = Image.open(path).convert("RGB")
        for i in range(36):
            x = round((19 + i * 8) * image.width / 320)
            y = round(95 * image.height / 240)
            r, g, b = image.getpixel((x, y))
            if not (b > 150 and b > g > r):
                raise SystemExit(f"N64 check {i + 1} failed. Inspect {path}")
        print("N64 simulation checks passed 36/36")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("action", choices=["build", "test", "all"])
    parser.add_argument("platform", choices=[*FILES, "all"], nargs="?", default="all")
    args = parser.parse_args()
    for platform in FILES if args.platform == "all" else [args.platform]:
        if args.action in ("build", "all"):
            build(platform)
        if args.action in ("test", "all"):
            test(platform)


if __name__ == "__main__":
    main()
