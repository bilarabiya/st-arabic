import os
import subprocess
import sys
import tempfile
import time
from pathlib import Path

LETTERS = "ابتثجحخدذرزسشصضطظعغفقكلمنهويىةءأإآؤئپچگڤ"
ONE_SIDED = "اأإآدذرزوؤةىء"
MARKS = {"kasra": "\u0650", "kasratan": "\u064d", "fatha": "\u064e", "damma": "\u064f", "sukun": "\u0652", "shadda": "\u0651"}
WANTED = 0.75
STEP = 4


def cases():
    for letter in LETTERS:
        yield letter, letter, "", ""
        yield letter, letter, "ـ", ""
        if letter not in ONE_SIDED:
            yield letter, letter, "", "ـ"
            yield letter, letter, "ـ", "ـ"


def screen(terminal, font, lines, columns, folder, display):
    text = folder / "text"
    text.write_text("\033[?25l" + "\r\n".join(lines))
    done = folder / "done"
    done.unlink(missing_ok=True)
    command = [terminal, "-f", font, "-g", f"{columns}x{len(lines)}+0+0", "-e", "sh", "-c", f"cat {text}; touch {done}; sleep 20"]
    env = {**os.environ, "DISPLAY": display}
    running = subprocess.Popen(command, env=env, stderr=subprocess.DEVNULL)
    try:
        for _ in range(100):
            if done.exists():
                break
            time.sleep(0.05)
        time.sleep(0.6)
        name = subprocess.run(["xdotool", "search", "--onlyvisible", "--pid", str(running.pid)], env=env, capture_output=True, text=True).stdout.split()[-1]
        data = subprocess.run(["import", "-window", name, "-colorspace", "gray", "-depth", "8", "pgm:-"], env=env, capture_output=True, check=True).stdout
    finally:
        running.kill()
        running.wait()
    _, size, _, pixels = data.split(b"\n", 3)
    width, height = map(int, size.split())
    return width, height, pixels


def cells(shot, columns, rows, border=2):
    width, height, pixels = shot
    wide, high = (width - 2 * border) // columns, (height - 2 * border) // rows
    ground = pixels[0]
    for row in range(rows):
        found = []
        for column in range(columns):
            ink = {}
            for y in range(high):
                start = (border + row * high + y) * width + border + column * wide
                for x, value in enumerate(pixels[start:start + wide]):
                    if abs(value - ground) > 40:
                        ink[x, y] = abs(value - ground)
            found.append(ink)
        yield found


def main():
    terminal = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else "./st")
    fonts = sys.argv[2:] or ["Liberation Mono:pixelsize=20", "Liberation Mono:pixelsize=24", "DejaVu Sans Mono:pixelsize=24", "Liberation Mono:pixelsize=34"]
    letters = list(cases())
    bad = 0
    with tempfile.TemporaryDirectory() as place:
        folder = Path(place)
        number = 90 + os.getpid() % 900
        display = f":{number}"
        server = subprocess.Popen(["Xvfb", display, "-screen", "0", "1600x3200x24", "-noreset"], stderr=subprocess.DEVNULL)
        time.sleep(1)
        try:
            for font in fonts:
                rows = 40
                lines, looks = [], []
                for name, letter, before, after in letters:
                    looks.append((name, before, after))
                    lines.append("X" + "X".join(before + letter + mark + after for mark in ["", *MARKS.values()]) + "X")
                columns = 1 + 4 * (len(MARKS) + 1)
                shown = []
                for start in range(0, len(lines), rows):
                    part = lines[start:start + rows]
                    shown += cells(screen(terminal, font, part, columns, folder, display), columns, len(part))
                lost = {}
                for (name, before, after), row in zip(looks, shown):
                    size = len(before) + 1 + len(after)
                    plain = row[1 + len(after)]
                    for k, mark in enumerate(MARKS):
                        ink = row[1 + (k + 1) * (size + 1) + len(after)]
                        extra = sum(1 for spot, value in ink.items() if value > plain.get(spot, 0) + 40)
                        lost.setdefault(mark, []).append((extra, name, before + name + after))
                for mark, found in lost.items():
                    usual = sorted(extra for extra, _, _ in found)[len(found) * 3 // 4]
                    missing = [text for extra, _, text in found if extra < usual * WANTED]
                    bad += len(missing)
                    print(f"{font} {mark}: {len(found) - len(missing)} of {len(found)} clear", " ".join(missing))
        finally:
            server.terminate()
    return bad > 0


if __name__ == "__main__":
    sys.exit(main())
