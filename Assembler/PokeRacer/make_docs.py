"""README の絵を作る（python make_docs.py）。make_data.py の絵から描くので、絵を直したら作り直す。

作るもの（screens/）
  car_sprint.png、car_gt500.png、car_turbox.png               自分の車（走っているときの大きさ）
  item_turbo.png、item_clock.png、item_coin.png、item_oil.png  アイテム（いちばん近いときの大きさ）
  rival_car.png、rival_van.png                                  ほかの車（いちばん近いときの大きさ）
色はエミュレータの画面写真（g850 run --png）と同じ。
"""
import os
import struct
import zlib

import make_data

HERE = os.path.dirname(os.path.abspath(__file__))
BG, FG = (198, 216, 184), (38, 46, 40)     # g850 run --png と同じ
SCALE = 8
PAD = 2                                     # まわりの余白（ドット）


def png(path, dots):
    """dots[y][x] = 0/1 を、余白を付けて拡大した PNG にする"""
    h, w = len(dots), len(dots[0])
    W, H = (w + PAD * 2) * SCALE, (h + PAD * 2) * SCALE
    rows = []
    for y in range(H):
        line = bytearray()
        for x in range(W):
            dx, dy = x // SCALE - PAD, y // SCALE - PAD
            on = 0 <= dx < w and 0 <= dy < h and dots[dy][dx]
            line += bytes(FG if on else BG)
        rows.append(b"\x00" + bytes(line))

    def chunk(t, d):
        return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d) & 0xFFFFFFFF)
    with open(path, "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", W, H, 8, 2, 0, 0, 0))
                + chunk(b"IDAT", zlib.compress(b"".join(rows), 9)) + chunk(b"IEND", b""))


def dots(frame):
    """make_data.py の絵（'#' 点灯、'.' 消す、' ' 透明）を 0/1 にする。消す所と透明は 0"""
    return [[1 if c == "#" else 0 for c in row] for row in frame]


def car(c):
    """自分の車: まっすぐ、ランプ消、車輪 0（draw.inc が組み立てる形と同じ）"""
    return c["top0"] + c["body"] + [c["light"][False], c["wheel"][0], c["wb"][0]]


def main():
    out = os.path.join(HERE, "screens")
    os.makedirs(out, exist_ok=True)
    for name, c in zip(("sprint", "gt500", "turbox"), make_data.CARS):
        png(os.path.join(out, f"car_{name}.png"), dots(car(c)))
    for name, frame in zip(("turbo", "clock", "coin", "oil"), make_data.ITEM_L):
        png(os.path.join(out, f"item_{name}.png"), dots(frame))
    png(os.path.join(out, "rival_car.png"), dots(make_data.CAR[3]))
    png(os.path.join(out, "rival_van.png"), dots(make_data.VAN[3]))


if __name__ == "__main__":
    main()
