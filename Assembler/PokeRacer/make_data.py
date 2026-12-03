# make_data.py: PC-G850 版ポケレーサーの絵、字、表を作る
#   python make_data.py
# 作るもの: data.inc（このフォルダ）。コースは tracks.inc（PC-E500 版から写したもの）にある。
#
# 字、車、アイテム、空の絵は PC-E500 版ポケレーサーの make_data.py から写した
# （PockeCom_PC-E500/pc-e500_games/Assembler/PokeRacer/make_data.py、2026-12-02）。
# 道の表は PC-G850 の画面（144 × 48、地平線 y = 15、道は y = 16〜47 の 32 ライン）に合わせて作り直した。
# 絵の文字: '#' 点灯、'.' 消す（後ろを消す）、' ' 透明
import math
import os

HERE = os.path.dirname(os.path.abspath(__file__))
HORIZON = 15         # 地平線の y。道は y = 16〜47（d = 1〜32）
LINES = 32
KZ = 11904           # 奥行き = KZ / d（いちばん手前の d = 32 で 372。PC-E500 版と同じ）


def zt(d):
    return round(KZ / d)


# ======================================================================
# 字（5 × 7）。PC-E500 版の小さい字
# ======================================================================
G = {}


def glyph(ch, *rows):
    assert len(rows) == 7 and all(len(r) == 5 for r in rows), ch
    G[ch] = rows


glyph(' ', ".....", ".....", ".....", ".....", ".....", ".....", ".....")
glyph('!', "..#..", "..#..", "..#..", "..#..", "..#..", ".....", "..#..")
glyph("'", "..#..", "..#..", ".#...", ".....", ".....", ".....", ".....")
glyph('*', ".....", ".....", "#...#", ".#.#.", "..#..", ".#.#.", "#...#")
glyph('+', ".....", "..#..", "..#..", "#####", "..#..", "..#..", ".....")
glyph(',', ".....", ".....", ".....", ".....", ".....", "..#..", ".#...")
glyph('-', ".....", ".....", ".....", "#####", ".....", ".....", ".....")
glyph('.', ".....", ".....", ".....", ".....", ".....", ".....", "..#..")
glyph('/', "....#", "....#", "...#.", "..#..", ".#...", "#....", "#....")
glyph(':', ".....", "..#..", ".....", ".....", ".....", "..#..", ".....")
glyph('<', "...#.", "..##.", ".###.", "####.", ".###.", "..##.", "...#.")
glyph('>', ".#...", ".##..", ".###.", ".####", ".###.", ".##..", ".#...")
glyph('?', "####.", "....#", "....#", "..##.", "..#..", ".....", "..#..")
glyph('0', ".###.", "#...#", "#...#", "#.#.#", "#...#", "#...#", ".###.")
glyph('1', "..#..", ".##..", "#.#..", "..#..", "..#..", "..#..", "#####")
glyph('2', "####.", "....#", "....#", ".###.", "#....", "#....", "#####")
glyph('3', "####.", "....#", "....#", ".###.", "....#", "....#", "####.")
glyph('4', "#...#", "#...#", "#...#", "#####", "....#", "....#", "....#")
glyph('5', "#####", "#....", "#....", "####.", "....#", "....#", "####.")
glyph('6', ".####", "#....", "#....", "####.", "#...#", "#...#", ".###.")
glyph('7', "#####", "....#", "...#.", "..#..", "..#..", "..#..", "..#..")
glyph('8', ".###.", "#...#", "#...#", ".###.", "#...#", "#...#", ".###.")
glyph('9', ".###.", "#...#", "#...#", ".####", "....#", "....#", "####.")
glyph('A', ".###.", "#...#", "#...#", "#####", "#...#", "#...#", "#...#")
glyph('B', "####.", "#...#", "#...#", "####.", "#...#", "#...#", "####.")
glyph('C', ".####", "#....", "#....", "#....", "#....", "#....", ".####")
glyph('D', "####.", "#...#", "#...#", "#...#", "#...#", "#...#", "####.")
glyph('E', "#####", "#....", "#....", "####.", "#....", "#....", "#####")
glyph('F', "#####", "#....", "#....", "####.", "#....", "#....", "#....")
glyph('G', ".####", "#....", "#....", "#..##", "#...#", "#...#", ".####")
glyph('H', "#...#", "#...#", "#...#", "#####", "#...#", "#...#", "#...#")
glyph('I', "#####", "..#..", "..#..", "..#..", "..#..", "..#..", "#####")
glyph('J', "..###", "....#", "....#", "....#", "....#", "#...#", ".###.")
glyph('K', "#...#", "#..#.", "#.#..", "##...", "#.#..", "#..#.", "#...#")
glyph('L', "#....", "#....", "#....", "#....", "#....", "#....", "#####")
glyph('M', "#...#", "##.##", "#.#.#", "#.#.#", "#...#", "#...#", "#...#")
glyph('N', "#...#", "##..#", "##..#", "#.#.#", "#..##", "#..##", "#...#")
glyph('O', ".###.", "#...#", "#...#", "#...#", "#...#", "#...#", ".###.")
glyph('P', "####.", "#...#", "#...#", "####.", "#....", "#....", "#....")
glyph('Q', ".###.", "#...#", "#...#", "#...#", "#.#.#", "#..#.", ".##.#")
glyph('R', "####.", "#...#", "#...#", "####.", "#..#.", "#...#", "#...#")
glyph('S', ".####", "#....", "#....", ".###.", "....#", "....#", "####.")
glyph('T', "#####", "..#..", "..#..", "..#..", "..#..", "..#..", "..#..")
glyph('U', "#...#", "#...#", "#...#", "#...#", "#...#", "#...#", ".###.")
glyph('V', "#...#", "#...#", "#...#", "#...#", ".#.#.", ".#.#.", "..#..")
glyph('W', "#...#", "#...#", "#...#", "#.#.#", "#.#.#", "##.##", "#...#")
glyph('X', "#...#", "#...#", ".#.#.", "..#..", ".#.#.", "#...#", "#...#")
glyph('Y', "#...#", "#...#", ".#.#.", "..#..", "..#..", "..#..", "..#..")
glyph('Z', "#####", "....#", "...#.", "..#..", ".#...", "#....", "#####")
# 計器の棒（[ は詰まった四角、] は空の四角）
glyph('[', "#####", "#####", "#####", "#####", "#####", "#####", "#####")
glyph(']', "#####", "#...#", "#...#", "#...#", "#...#", "#...#", "#####")


def font():
    """20h〜5Fh の 64 字 × 5 バイト（縦 8 点の列が左から、ビット 0 が上）"""
    b = bytearray(64 * 5)
    for ch, rows in G.items():
        i = ord(ch) - 0x20
        for x in range(5):
            b[i * 5 + x] = sum((rows[y][x] == '#') << y for y in range(7))
    return bytes(b)


# ======================================================================
# 車とアイテム（PC-E500 版の絵）。どれも高さ 8。1 列 = マスク、絵の 2 バイト
# ======================================================================
def cols(frame):
    w = len(frame[0])
    assert len(frame) == 8, frame
    b = bytearray()
    for x in range(w):
        col = [frame[k][x] for k in range(8)]
        b.append(sum((c != ' ') << k for k, c in enumerate(col)))
        b.append(sum((c == '#') << k for k, c in enumerate(col)))
    return bytes(b)


def spr(frames):
    """DB 幅、続けてコマ（幅 × 2 バイトずつ）"""
    w = len(frames[0][0])
    b = bytearray([w])
    for f in frames:
        assert all(len(r) == w for r in f), f
        b += cols(f)
    return bytes(b)


CARS = [
    {   # SPRINT: 小さく丸い
        "top0": ["    ..####..    ", "   .#.#..#.#.   ", "  .##########.  "],
        "top1": ["   ..####..     ", "  .#.#..#.#.    ", " .##########.   "],
        "body": [" .##.######.##. ", " .############. "],
        "light": {False: " .#..######..#. ", True: " .##.######.##. "},
        "wheel": {0: " .##..####..##. ", 1: " .#.#.####.#.#. "},
        "wb": {0: "  .##.    .##.  ", 1: "  .#.#.  .#.#.  "},
    },
    {   # GT-500: ふつう
        "top0": ["   ..######..   ", "  .#.#....#.#.  ", " .############. "],
        "top1": ["  ..######..    ", " .#.#....#.#.   ", ".############.  "],
        "body": [".##.##....##.##.", ".##############."],
        "light": {False: ".#..########..#.", True: ".###.######.###."},
        "wheel": {0: ".##..##..##..##.", 1: ".#.#.##..##.#.#."},
        "wb": {0: " .##.      .##. ", 1: " .#.#.    .#.#. "},
    },
    {   # TURBO-X: 幅広、羽根つき
        "top0": ["################", "#..............#", ".##############."],
        "top1": ["############### ", "#.............# ", ".##############."],
        "body": ["#.##.######.##.#", "################"],
        "light": {False: "#.#..######..#.#", True: "#.###.####.###.#"},
        "wheel": {0: "###..######..###", 1: "#.#..######..#.#"},
        "wb": {0: ".##.        .##.", 1: ".#.#.      .#.#."},
    },
]


def car_parts(c):
    """自分の車の部品 4 つ（16 列 × 2 バイト）。走りながら組み立てる（draw.inc の player_make）。
    0: まっすぐ（上 3 行）、体、ランプ消、タイヤ 0 の全部  1: 左へ切った上 3 行
    2: ランプ点（6 行目）  3: タイヤ 1（7、8 行目）。使う行だけ意味がある"""
    blank = " " * 16
    p0 = c["top0"] + c["body"] + [c["light"][False], c["wheel"][0], c["wb"][0]]
    p1 = c["top1"] + [blank] * 5
    p2 = [blank] * 5 + [c["light"][True]] + [blank] * 2
    p3 = [blank] * 6 + [c["wheel"][1], c["wb"][1]]
    return cols(p0) + cols(p1) + cols(p2) + cols(p3)


DUST = [
    ["      ", "      ", "      ", "      ", " #  # ", "# ## #", "  ##  ", " #  # "],
    ["      ", "      ", "      ", "   #  ", " # # #", "#  #  ", " # # #", "#     "],
]
CAR = [
    ["    "] * 6 + ["####", "#  #"],
    ["        "] * 3 + ["  ....  ", " .####. ", "########", "########", "##    ##"],
    ["            "] * 2 + ["  ........  ", " .########. ", ".#.######.#.", ".##########.", ".#..####..#.", " .#.    .#. "],
    ["  ............  ", "  .##########.  ", "  .#........#.  ", " .############. ",
     ".##.#.####.#.##.", ".##############.", ".##..######..##.", " .##.      .##. "],
]
VAN = [
    ["    "] * 5 + ["####", "####", "#  #"],
    ["        "] * 3 + [" ...... ", ".######.", ".#.##.#.", "########", "##    ##"],
    ["            ", " .########. ", " .#......#. ", " .#......#. ", " .########. ",
     " .#.####.#. ", " .########. ", "  .#.  .#.  "],
    [" .############. ", " .#..........#. ", " .#..........#. ", " .############. ",
     " .#.########.#. ", " .############. ", " .##.######.##. ", "  .##.    .##.  "],
]
ITEM_S = [
    ["     "] * 5 + [" .#. ", ".###.", "#.#.#"],
    ["     "] * 5 + [".###.", "#.#.#", ".###."],
    ["     "] * 5 + [".###.", "#####", ".###."],
    ["     "] * 6 + [" ### ", "#####"],
]
ITEM_M = [
    ["         "] * 2 + ["    #    ", "   ###   ", "  ##.##  ", " ##...## ", "#########", "#.#.#.#.#"],
    ["         "] * 1 + ["  .###.  ", " .#...#. ", ".#..#..#.", ".#..###.#", ".#.....#.", " .#...#. ", "  .###.  "],
    ["         "] * 1 + ["  .###.  ", " .#####. ", ".##.#.##.", ".##.#.##.", ".##.#.##.", " .#####. ", "  .###.  "],
    ["         "] * 5 + ["  #####  ", " ####### ", "#########"],
]
ITEM_L = [
    ["      #      ", "     ###     ", "    ##.##    ", "   ##...##   ", "  ##..#..##  ", " ##..###..## ",
     "#############", "#.#.#.#.#.#.#"],
    ["   .#####.   ", "  .#.....#.  ", " .#...#...#. ", " .#...#...#. ", " .#...####.#.", " .#.......#. ",
     "  .#.....#.  ", "   .#####.   "],
    ["   .#####.   ", "  .#######.  ", " .###.#.###. ", " .##..#..##. ", " .###.#.###. ", " .##.#.#.##. ",
     "  .#######.  ", "   .#####.   "],
    ["             ", "             ", "             ", "    #####    ", "  #########  ", " ########### ",
     "#############", " ########### "],
]


# ======================================================================
# 空（PC-E500 版の絵、y = 0〜9 のうち 2〜9 を使う。G850 では 1 行目 y = 8〜15、y = 15 が地平線）
# ======================================================================
W = 256


def wave(x, terms, base):
    t = 2 * math.pi * x / W
    return base + sum(a * math.sin(t * k + p) for k, a, p in terms)


def blank():
    d = [[0] * W for _ in range(10)]
    for x in range(W):
        d[9][x] = 1
    return d


def sun(d, cx, cy, r, fill=0):
    for x in range(cx - 5, cx + 6):
        for y in range(0, 9):
            dd = math.hypot(x - cx, y - cy)
            if dd <= r + 0.5:
                d[y][x % W] = 1 if (dd > r - 0.7 or (fill and (x + y) % 2 == 0)) else 0


def cloud(d, cx, cy):
    for dx, dy in ((0, 0), (1, -1), (2, -1), (3, 0), (4, -1), (5, -1), (6, 0), (1, 1), (2, 1), (3, 1), (4, 1), (5, 1)):
        y = cy + dy
        if 0 <= y < 9:
            d[y][(cx + dx) % W] = 1


def sky_seaside():
    d = blank()
    for x in range(W):
        if (x // 3) % 3 != 0:
            d[8][x] = 1
        if (x // 5 + 1) % 4 == 0:
            d[7][x] = 1
    for cx, w, h in ((30, 14, 3), (120, 8, 2), (200, 20, 4)):
        for x in range(cx - w, cx + w + 1):
            top = 8 - round(h * (1 - ((x - cx) / (w + 1)) ** 2))
            for y in range(top, 9):
                d[y][x % W] = 1 if y == top or (x + y) % 2 == 0 else 0
    sun(d, 70, 4, 2.6)
    for c in ((100, 3), (160, 3), (230, 3)):
        cloud(d, *c)
    return d


def sky_forest():
    d = blank()
    for x in range(W):
        h = wave(x, ((2, 1.4, 0.3), (5, 1.0, 1.2), (13, 0.6, 2.0)), 4.2)
        h = max(2, min(7, round(h + (1 if x % 4 < 2 else 0))))
        top = 8 - h
        d[top][x] = 1
        for y in range(top + 1, 9):
            d[y][x] = (x + y) % 2
    cloud(d, 60, 3)
    cloud(d, 180, 3)
    return d


def sky_desert():
    d = blank()
    for cx, w, h in ((20, 16, 5), (90, 10, 3), (150, 22, 6), (215, 8, 4)):
        for x in range(cx - w, cx + w + 1):
            edge = min(x - (cx - w), (cx + w) - x)
            hh = h if edge >= 2 else max(1, h - (2 - edge) * 2)
            top = 8 - hh
            for y in range(top, 9):
                d[y][x % W] = 1 if y == top or x in (cx - w, cx + w) or (x + y) % 2 == 0 else 0
    sun(d, 120, 4, 2.6, fill=1)
    return d


def sky_night():
    d = [[1] * W for _ in range(10)]
    for x in range(W):
        if (x * 37) % 23 == 0:
            d[2 + (x * 7) % 4][x] = 0
    for y in range(2, 8):
        for x in range(44, 57):
            if math.hypot(x - 50, y - 4.5) <= 3.1:
                d[y][x] = 0 if math.hypot(x - 51.6, y - 3.9) > 2.3 else 1
    x = 0
    while x < W:
        w = 4 + (x * 13) % 7
        h = 2 + (x * 7) % 5
        for xx in range(x, min(W, x + w)):
            for y in range(8 - h, 9):
                inside = xx not in (x, x + w - 1) and y > 8 - h
                d[y][xx] = 1 if (inside and (xx + y) % 3 == 0) else 0
        x += w + 1
    for x in range(W):
        d[9][x] = 1
    return d


def sky_mountain():
    d = blank()
    for x in range(W):
        t = x % 64
        peak = 8.5 - abs(t - 32) / 5
        h = wave(x, ((4, 1.0, 0.7), (9, 0.8, 1.9)), 0) + peak
        h = max(2, min(7, round(h)))
        top = 9 - h
        snow = top + 2
        for y in range(top, 9):
            if y == top:
                d[y][x] = 1
            elif y < snow:
                d[y][x] = 0
            else:
                d[y][x] = (x + y) % 2
    return d


def sky_snow():
    d = blank()
    for x in range(W):
        h = max(1, min(6, round(wave(x, ((2, 1.5, 0.9), (6, 0.9, 2.4)), 3.3))))
        d[8 - h][x] = 1
    for x in range(W):
        if (x * 29) % 7 == 0:
            d[2 + (x * 5) % 5][x] = 1
    return d


def sky_sunset():
    d = blank()
    for x in range(W):
        if (x // 2) % 4 != 0:
            d[8][x] = 1
    cx = 128
    for x in range(cx - 9, cx + 10):
        for y in range(2, 9):
            dd = math.hypot(x - cx, (y - 8) * 1.2)
            if dd <= 6.5:
                d[y][x] = 1 if (dd > 5.6 or y % 2 == 0) else 0
    for dx in (-20, -13, 13, 20):
        for k in range(5):
            x = cx + dx + (k if dx > 0 else -k) * 2
            d[7 - k][x % W] = 1
    for c in ((40, 3), (200, 3)):
        cloud(d, *c)
    return d


def sky_circuit():
    d = blank()
    x = 0
    while x < W:
        w = 20 + (x * 7) % 12
        for xx in range(x, min(W, x + w)):
            d[4][xx] = 1
            for y in range(5, 9):
                d[y][xx] = (xx + y) % 2 if y > 5 else 1
        x += w + 6
    for fx in range(10, W, 32):
        for y in range(2, 5):
            d[y][fx] = 1
        for y in range(2, 4):
            for xx in range(fx + 1, fx + 4):
                d[y][xx % W] = (xx + y) % 2
    return d


SKIES = [sky_seaside, sky_forest, sky_desert, sky_night, sky_mountain, sky_snow, sky_sunset, sky_circuit]


def sky_bytes(d):
    return bytes(sum(d[2 + k][x] << k for k in range(8)) for x in range(W))


# ======================================================================
# 道の表
# ======================================================================
def road_inc():
    L = ["; 道の 1 ラインごとの表。近い（d = 32、y = 47）から遠い（d = 1、y = 16）の順。1 つ 8 バイト:",
         ";   DW 描く行の先頭 - 56（x に 56 を足した値を足すと、その列の番地）",
         ";   DB ビット、縞のときに路肩を太くする分、車線の線の位置",
         ";   DW 奥行き",
         ";   DB 0（そろえ）",
         "road_tab:"]
    for d in range(LINES, 0, -1):
        y = HORIZON + d
        row, bit = y // 8, y % 8
        L.append(f"        DW    screen+{row * 144 - 56}")
        L.append(f"        DB    {1 << bit:03X}H,{d // 9},{round(2 * d / 3)}")
        L.append(f"        DW    {zt(d)}")
        L.append(f"        DB    0               ; d = {d}")
    L += ["", "; 奥行き ÷ 32 → ライン d（2〜32）。0 は遠すぎる、33 はいちばん手前より近い", "z_line:"]
    vals = []
    for i in range(256):
        z = i * 32 + 16
        if z < zt(LINES) - 8:
            vals.append(33)
            continue
        best = min(range(1, LINES + 1), key=lambda dd: abs(zt(dd) - z))
        vals.append(best if best >= 2 else 0)
    for i in range(0, 256, 16):
        L.append("        DB    " + ",".join(str(v) for v in vals[i:i + 16]))
    L += ["", "; 道ばたの物（d = 0〜32）: てっぺんの y、葉の下の y、幅の半分、道の中心からの距離", "obj_tab:"]
    for d in range(0, LINES + 1):
        ybot = HORIZON + d
        h = round(0.8 * d) + 2
        top = max(8, ybot - h + 1)
        cb = ybot - max(1, h // 3)
        w = max(0, min(5, (cb - top) // 2))
        L.append(f"        DB    {top},{cb},{w},{2 * d + 3 + d // 3}")
    L += ["", "; ビルとゲート（d = 0〜32）: ビルの屋上の y、ビルの幅の半分、ゲートの柱のてっぺんの y、板の太さ",
          "bld_tab:"]
    for d in range(0, LINES + 1):
        ybot = HORIZON + d
        top = max(8, ybot - round(d * 1.15) - 2)
        gtop = max(8, ybot - round(d * 1.05) - 2)
        L.append(f"        DB    {top},{max(1, d // 5)},{gtop},{1 + d // 8}")
    L += ["", "; y の下位 3 ビット → その y から下を立てるマスク、その y から上を立てるマスク",
          "top_mask:",
          "        DB    " + ",".join(f"{(0xFF << k) & 0xFF:03X}H" for k in range(8)),
          "bot_mask:",
          "        DB    " + ",".join(f"{0xFF >> (7 - k):03X}H" for k in range(8)),
          "; 4 ビット → 1 ビットずつ 2 つにした 8 ビット（大きい字）",
          "dbl_tab:",
          "        DB    " + ",".join(f"{sum(3 << (2 * k) for k in range(4) if n >> k & 1):03X}H" for n in range(16)),
          "; 行 → 仮想画面の行の先頭",
          "row_addr:",
          "        DW    " + ",".join(f"screen+{r * 144}" for r in range(6))]
    return L


# ======================================================================
# 文字列
# ======================================================================
STRINGS = [
    ("s_push", "PUSH SPACE"),
    ("s_logo", "POKE RACER"),
    ("s_hi", "HI"),
    ("s_select", "SELECT YOUR CAR"),
    ("s_car0", "SPRINT"),
    ("s_car1", "GT-500"),
    ("s_car2", "TURBO-X"),
    ("s_desc0", "LIGHT AND AGILE"),
    ("s_desc1", "WELL BALANCED"),
    ("s_desc2", "FAST BUT SLIDES"),
    ("s_bars", "SPD     ACC     GRP"),
    ("s_stage", "STAGE "),
    ("s_st0", "SEASIDE"),
    ("s_st1", "FOREST"),
    ("s_st2", "DESERT"),
    ("s_st3", "NIGHT CITY"),
    ("s_st4", "MOUNTAIN"),
    ("s_st5", "SNOW LAND"),
    ("s_st6", "SUNSET BAY"),
    ("s_st7", "GRAND PRIX"),
    ("s_sub0", "OCEAN BREEZE ROAD"),
    ("s_sub1", "DEEP GREEN PASS"),
    ("s_sub2", "SAND HIGHWAY"),
    ("s_sub3", "NEON STREETS"),
    ("s_sub4", "TWISTY PEAKS"),
    ("s_sub5", "WHITE TRAIL"),
    ("s_sub6", "GOLDEN COAST"),
    ("s_sub7", "FINAL CIRCUIT"),
    ("s_go", "GO!"),
    ("s_check", "CHECKPOINT"),
    ("s_goal", "GOAL!"),
    ("s_timeup", "TIME UP"),
    ("s_game", "GAME"),
    ("s_over", "OVER"),
    ("s_clear", "CLEAR!"),
    ("s_turbo", "TURBO!"),
    ("s_plus5", "+5 SEC"),
    ("s_coin", "+500"),
    ("s_oil", "OIL!"),
    ("s_crash", "CRASH!"),
    ("s_left", "TIME BONUS"),
    ("s_pass", "PASS BONUS"),
    ("s_score", "SCORE"),
    ("s_congra", "CONGRATULATIONS"),
    ("s_allclr", "ALL COURSES CLEAR!"),
    ("s_record", "NEW RECORD!"),
    ("s_name", "ENTER YOUR NAME"),
    ("s_x100", "*100"),
    ("s_x200", "*200"),
    ("s_best", "BEST 4"),
    ("s_time", "TIME"),
    ("s_km", "KM"),
]


# ======================================================================
# 曲（PC-E500 版と同じ旋律）。sound.inc の snd_run で鳴らす
# 1 音 = DW 高さ（step）, DB 長さ（1 = snd_run の 1,337 回 = 約 8.2 ミリ秒）。高さ 0 は休み、長さ 0 で終わり
# snd_run は 1 回 49 ステート（実機の 8 MHz で）。step を足してあふれるたびに線を反転するので、
# 周波数 = 8,000,000 ÷ SNDRUN_T × step ÷ 65,536 ÷ 2。SNDRUN_T は、長さ 1 の中の、かたまりの変わり目と
# play_tune の呼び出しの分（178 ステート）を 1,337 回に割り振った 1 回の平均
# ======================================================================
NOTE = {n: 440 * 2 ** ((i - 9) / 12 + o - 4) for o in range(4, 8)
        for i, n0 in enumerate("C C# D D# E F F# G G# A A# B".split()) for n in [f"{n0}{o}"]}
MELODIES = {
    # タイトル（はじめの 1 回。キーで止まる）
    "m_title": [("C5", 1), ("E5", 1), ("G5", 1), ("C6", 2), ("G5", 1), ("E6", 2), ("D6", 1), ("C6", 1), ("D6", 1),
                ("E6", 2), ("G6", 3), ("-", 1),
                ("A5", 1), ("C6", 1), ("E6", 1), ("A6", 2), ("G6", 1), ("E6", 1), ("D6", 1), ("C6", 1), ("D6", 2),
                ("E6", 1), ("C6", 3), ("-", 1),
                ("C5", 1), ("E5", 1), ("G5", 1), ("C6", 2), ("G5", 1), ("E6", 2), ("D6", 1), ("C6", 1), ("D6", 1),
                ("E6", 2), ("G6", 3), ("-", 1),
                ("A5", 1), ("C6", 1), ("E6", 1), ("A6", 2), ("B6", 1), ("C7", 2), ("G6", 1), ("E6", 1), ("G6", 1),
                ("C7", 4), ("-", 4)],
    # ステージの始まり
    "m_start": [("G5", 1), ("C6", 1), ("E6", 1), ("G6", 2), ("E6", 1), ("G6", 4)],
    # ステージクリア
    "m_clear": [("C6", 1), ("E6", 1), ("G6", 1), ("C7", 3), ("-", 1), ("A6", 1), ("B6", 1), ("C7", 4)],
    # 時間切れ
    "m_over": [("G5", 2), ("F5", 2), ("E5", 2), ("D5", 2), ("C5", 6)],
    # ハイスコア
    "m_hiscore": [("E6", 1), ("G6", 1), ("C7", 2), ("G6", 1), ("C7", 3)],
    # 全コースクリア
    "m_ending": [("C6", 2), ("G5", 1), ("C6", 1), ("E6", 2), ("C6", 1), ("E6", 1), ("G6", 2), ("E6", 1), ("G6", 1),
                 ("C7", 4), ("-", 1), ("B6", 1), ("A6", 1), ("G6", 1), ("C7", 6)],
}
BEAT = 0.12                       # 1 の長さ（秒）
CLOCK = 8000000                   # 実機（PC-G850VS で録音して測った）
UNIT_STATES = 1337 * 49 + 206      # 長さ 1 のステート（play_tune1 の 1 回。BREAK を見る 28 を含む）
SNDRUN_T = UNIT_STATES / 1337      # snd_run の 1 回の平均ステート
UNIT = UNIT_STATES / CLOCK         # 長さ 1 の秒


def tunes_inc():
    L = ["; 曲: DW 高さ（0 は休み）, DB 長さ（約 8.2 ミリ秒の数）。長さ 0 で終わり"]

    def note(step, ln, comment=""):
        L.append(f"        DW    {step}")
        L.append(f"        DB    {ln}" + (f"            ; {comment}" if comment else ""))

    for name, notes in MELODIES.items():
        L.append(f"{name}:")
        for n, ln in notes:
            sec = ln * BEAT
            if n == "-":
                note(0, round(sec / UNIT))
                continue
            step = round(NOTE[n] * 2 * 65536 * SNDRUN_T / CLOCK)
            on = max(1, round(sec * 0.85 / UNIT))
            note(step, on, n)
            note(0, max(1, round(sec / UNIT) - on))
        note(0, 0)
    return L


def main():
    L = ["; data.inc: make_data.py が作る（手で直さない）", ""]
    L += ["; 字（20h〜5Fh、5 バイトずつ。縦 8 点の列が左から、ビット 0 が上）", "font:"]
    f = font()
    for i in range(0, len(f), 20):
        L.append("        DB    " + ",".join(f"{v:03X}H" for v in f[i:i + 20]))

    def blob(name, data, comment):
        L.append("")
        L.append(f"; {comment}")
        L.append(f"{name}:")
        for i in range(0, len(data), 16):
            L.append("        DB    " + ",".join(f"{v:03X}H" for v in data[i:i + 16]))

    for i, c in enumerate(CARS):
        blob(f"car{i}", car_parts(c), f"自分の車 {i} の部品（16 列 × 2 バイト × 4）")
    blob("dust", spr(DUST), "砂ぼこり（DB 幅、2 コマ）")
    for name, frames in (("rival_xs", [CAR[0], VAN[0]]), ("rival_s", [CAR[1], VAN[1]]),
                         ("rival_m", [CAR[2], VAN[2]]), ("rival_l", [CAR[3], VAN[3]])):
        blob(name, spr(frames), "ほかの車（DB 幅、コマ 0 乗用車、1 バン）")
    for name, frames in (("item_s", ITEM_S), ("item_m", ITEM_M), ("item_l", ITEM_L)):
        blob(name, spr(frames), "アイテム（DB 幅、コマ 0 ターボ、1 時計、2 コイン、3 オイル）")
    for i, fn in enumerate(SKIES):
        blob(f"sky{i}", sky_bytes(fn()), f"空 {i}（256 列で 1 周。ビット 7 が地平線 y = 15）")
    L.append("")
    L += road_inc()
    L.append("")
    L.append("; 文字列（0 で終わる）")
    for name, s in STRINGS:
        L.append(f'{name}: DB    "{s}",0')
    L.append('s_sp2: DB    "  ",0             ; 点滅で消えている TIME の数')
    L.append('s_sp1 EQU   s_sp2+1             ; 知らせの前後の空白')
    L.append("")
    L += tunes_inc()
    with open(os.path.join(HERE, "data.inc"), "w", encoding="utf-8", newline="\n") as fp:
        fp.write("\n".join(L) + "\n")


if __name__ == "__main__":
    main()
