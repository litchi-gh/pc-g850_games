# tick_cal.py: 音の点（tk_ で始まるラベル）から次の点までのステート数を測り、ticks.inc を作る。
#
# 使い方:
#   g850 asm pokerace.asm -l pokerace.lst -s pokerace.sym   （先にアセンブルする）
#   python tick_cal.py              測って ticks.inc を書き直す（書き直したら、もう一度アセンブルする）
#   python tick_cal.py --check      書かずに、反転の間隔のそろい方と、長すぎる間を見る
#
# 鳴る場面（レース）で測った値を使う。デモでしか通らない点は、デモで測る。
# エミュレータのコア（Emulator/app/g850core.dll）を Python から 1 命令ずつ動かす。ROM は利用者のものを
# 使う（--rom。既定は Emulator/app/rom/PC-G850V.ROM）。Windows の 64 ビットの Python で動く。
# 点の間は TL_* の値を変えても変わらない（命令の長さと時間は同じ）ので、1 回測れば合う。
# snd_due で待った時間は、間から除いて数える。
#
# 点 p から点 q までの間を「p から出る分 A(p)」と「q に入る分 B(q)」の和とみて、測った間に合うように
# A と B を決め（最小二乗。B はなるべく 0 に近く）、TL_q = A(q) + B(q) とする。分かれ道の後で行き先の
# 点が違う所（ループを抜ける、早く戻る）は、行き先の点の B が長さの違いを引き受けるので、点の間の
# ずれが積み重ならない（残るずれは、その点で反転したときの B だけ）。同じ点から同じ点までなのに
# 長さが変わる所は、ここでは合わないので、コードで長さをそろえる（--check の「合わない間」に出る）。
import ctypes, sys, re, os, collections, argparse

HERE = os.path.dirname(os.path.abspath(__file__))
EMU = os.path.normpath(os.path.join(HERE, "../../../Emulator/app"))
ap = argparse.ArgumentParser()
ap.add_argument("--rom", default=os.path.join(EMU, "rom", "PC-G850V.ROM"))
ap.add_argument("--dll", default=os.path.join(EMU, "g850core.dll"))
ap.add_argument("--check", action="store_true")
ap.add_argument("--stage", type=int, help="そのステージ（0〜7）のレースだけを測って見る（書かない）")
args = ap.parse_args()

dll = ctypes.CDLL(args.dll)
dll.g850_create.restype = ctypes.c_void_p
dll.g850_create.argtypes = [ctypes.c_char_p, ctypes.c_int, ctypes.c_int]
dll.g850_run.argtypes = [ctypes.c_void_p, ctypes.c_int]
dll.g850_debug_step.argtypes = [ctypes.c_void_p]
dll.g850_debug_call.argtypes = [ctypes.c_void_p, ctypes.c_int, ctypes.c_int]
dll.g850_cycles.restype = ctypes.c_uint64
dll.g850_cycles.argtypes = [ctypes.c_void_p]
dll.g850_reg.restype = ctypes.c_uint32
dll.g850_reg.argtypes = [ctypes.c_void_p, ctypes.c_int]
dll.g850_write.argtypes = [ctypes.c_void_p, ctypes.c_int, ctypes.c_char_p, ctypes.c_int]
dll.g850_dump.argtypes = [ctypes.c_void_p, ctypes.c_int, ctypes.c_char_p, ctypes.c_int]
CLK = 8000000                            # 実機（PC-G850VS）とエミュレータのクロック

sym = {}
for l in open(os.path.join(HERE, "pokerace.sym")):
    mm = re.match(r'(\w+) EQU \$([0-9A-F]+)', l.strip())
    if mm: sym[mm.group(1).lower()] = int(mm.group(2), 16)
code = open(os.path.join(HERE, "pokerace.bin"), "rb").read()
mem = bytes(0x100) + code
rom = open(args.rom, "rb").read()
ticks = {a: n[3:].upper() for n, a in sym.items() if n.startswith("tk_")}
# 点の中の ADD HL,DE（19h）の番地: そこで DE（裏）を読めば、その点が使った -L が分かる
addat = {}
for a, n in ticks.items():
    for i in range(8):
        if mem[a + i] == 0x19:
            addat[a + i] = n
            break
due = {sym["snd_due"], sym["snd_duea"]}
clip1 = sym["spr_clip1"]

def poke(m, name, data):
    dll.g850_write(m, sym[name], bytes(data), len(data))

# (名前, 秒, 初めの変数, (後で書く秒, 変数), 鳴る): 走らせる場面。
#   レース（数える、GO、止まったままのエンジン）と、8 ステージを自動で走るレース（道ばたの物が違う。
#   ゴールの後と同じ自動の運転にする）。デモ（タイトルの後ろ）は鳴らさないので、そこでしか通らない点だけに使う。
#   自動で走るレースは、書きかえるときに次のチェックポイントを今の DIST + 28 にして、ゲートが近づく所を測る
#   （奇数のステージはゴールのゲート。板が太い）。ステージ 3 と 7 は + 300 にして、遠いときを測る。
RS_GOAL = 1
RUNS = [("race", 14.0, {"demo": [0], "stage": [0], "car": [1]}, None, True)]
for s in range(8):                       # 偶数のステージはターボ中にする（ターボの線を描く所を測る）
    later = {"cdown": [0], "race_state": [RS_GOAL], "goal_t": [255]}
    if s % 2 == 0: later["turbo"] = [255]
    RUNS.append(("race", 3.0, {"demo": [0], "stage": [s], "car": [s % 3]}, (0.3, later), True))
RUNS.append(("race", 2.0, {"demo": [1], "demo_t": [0, 2], "stage": [3], "car": [0]}, None, False))
if args.stage is not None:               # --stage N: そのステージのレースだけを 12 秒測る（書かない）
    RUNS = [("race", 12.0, {"demo": [0], "stage": [args.stage], "car": [1]}, None, True)]
    args.check = True

gap = collections.defaultdict(list)      # 点 → 次の点までのステート（待った時間を除く）
gap_q = collections.defaultdict(list)    # 同じ（鳴らさない場面）
usedL = collections.defaultdict(list)    # 点 → 使った L（ループの中の点が、別の点の L を使っていないか）
err = collections.defaultdict(list)      # 点 → 次の点までの実際 - 使った L
worst = collections.Counter()
halfs = collections.defaultdict(list)    # 鳴らしていた音（snd_hk2 の値）→ 反転の間隔
DYN = {"SCOL"}                            # L を毎回計算する点（spr_tl）。B は 0 のまま
edges = collections.defaultdict(lambda: [0, 0.0, 0.0])   # (p, q) → 回数、間の和、2 乗の和（DYN は間 - L）
for entry, secs, init, later, loud in RUNS:
    m = dll.g850_create(rom, len(rom), 0)
    dll.g850_run(m, CLK * 2)
    dll.g850_write(m, 0x100, code, len(code))
    for k, v in init.items(): poke(m, k, v)
    dll.g850_debug_call(m, sym[entry], 0x100)
    start = dll.g850_cycles(m)
    end = start + int(secs * CLK)
    poke_t = start + int(later[0] * CLK) if later else None
    last = None; lastsite = None; waited = 0; due_t = None; due_ret = None; used = None
    lastout = None; buf = ctypes.create_string_buffer(2)
    while True:
        pc = dll.g850_reg(m, 8)
        cyc = dll.g850_cycles(m)
        if cyc > end: break
        if poke_t is not None and cyc >= poke_t:
            for k, v in later[1].items(): poke(m, k, v)
            dll.g850_dump(m, sym["odo"] + 1, buf, 2)
            d = (buf.raw[0] | (buf.raw[1] << 8)) + (300 if init["stage"][0] in (3, 7) else 28)
            poke(m, "next_cp", [d & 255, d >> 8])
            if init["stage"][0] % 2:
                dll.g850_dump(m, sym["st_secs"], buf, 1)
                poke(m, "section", [buf.raw[0] - 1])
            poke_t = None
        if due_t is not None and pc == due_ret:
            waited += cyc - due_t + 7         # CALL NC が飛んだ分（17 - 10）も
            due_t = None
        if pc in due:
            due_t = cyc
            dll.g850_dump(m, dll.g850_reg(m, 7), buf, 2)
            due_ret = buf.raw[0] | (buf.raw[1] << 8)
        if pc in ticks:
            if last is not None and poke_t is None:   # 自動で走るレースは、書きかえた後だけ数える
                g = cyc - last - waited
                (gap if loud else gap_q)[lastsite].append(g)
                if used is not None:
                    if loud:
                        usedL[lastsite].append(used)
                        err[lastsite].append(g - used)
                if loud: worst[(lastsite, ticks[pc])] = max(worst[(lastsite, ticks[pc])], g)
                if loud and (lastsite not in DYN or used is not None):
                    x = g - used if lastsite in DYN else g
                    e = edges[(lastsite, ticks[pc])]
                    e[0] += 1; e[1] += x; e[2] += x * x
            last = cyc; lastsite = ticks[pc]; waited = 0; used = None
        if pc in addat:
            used = (65536 - dll.g850_reg(m, 3)) & 0xFFFF
        if pc == clip1:                       # 見えない列: 引いた L を返し、短い道の分（DE）を引き直す
            used = (65536 - dll.g850_reg(m, 3)) & 0xFFFF
        isout = pc < len(mem) - 1 and mem[pc] == 0xD3 and mem[pc + 1] == 0x18
        dll.g850_debug_step(m)
        if isout:
            t = dll.g850_cycles(m)
            if lastout is not None:
                hk = mem_hk = None
                dll.g850_dump(m, sym["snd_hk2"] + 1, buf, 2)
                halfs[buf.raw[0] | (buf.raw[1] << 8)].append(t - lastout)
            lastout = t

print("点から次の点まで（ステート。ばらつき = 標準偏差。回数 × ばらつきの大きい順）:")
print("  点        回数    平均   最小   最大  ばらつき  よく出る長さ")
def sd(v):
    mu = sum(v) / len(v)
    return (sum((x - mu) ** 2 for x in v) / len(v)) ** 0.5
for n in sorted(gap, key=lambda n: -len(gap[n]) * sd(gap[n])):
    v = gap[n]
    common = " ".join(f"{k}×{c}" for k, c in collections.Counter(v).most_common(3))
    print(f"  {n:8s} {len(v):6d} {sum(v)/len(v):7.1f} {min(v):6d} {max(v):6d} {sd(v):8.1f}  {common}")
# A（出る分）と B（入る分）を決める: 回数の重みで、間 - A(p) - B(q) の 2 乗の和 + 重み × B の 2 乗の和を
# 小さくする。半周期のずれ = その中の (間 - A - B) の和 + 反転した 2 つの点の B の差、なので、B の重みは
# 点 q で反転する割合（およそ 2 × L ÷ 半周期）。半周期は HALF とみる（エンジンの 15,000 と 4 kHz の
# 1,125 の間）
HALF = 6000
srcs = collections.defaultdict(list); dsts = collections.defaultdict(list)
for (p, q), (n, s, s2) in edges.items():
    srcs[p].append((q, n, s / n)); dsts[q].append((p, n, s / n))
A = {p: sum(n * mu for _, n, mu in v) / sum(n for _, n, _ in v) for p, v in srcs.items() if p not in DYN}
B = collections.defaultdict(float)
for _ in range(3000):
    for q, v in dsts.items():
        if q not in DYN:
            lam = 0.01 + 2 * max(A.get(q, 0.0), 0.0) / HALF
            B[q] = sum(n * (mu - A.get(p, 0.0)) for p, n, mu in v) / (sum(n for _, n, _ in v) * (1 + lam))
            if q in A:                    # L は 40〜1,000（負や小さすぎると CALL NC の向きがくずれ、
                lo = 40 - A[q]            # 大きすぎると 4 kHz の反転が 1 つの間に 2 回来る）
                hi = max(1000, A[q]) - A[q]
                B[q] = min(max(B[q], lo), hi)
    for p, v in srcs.items():
        if p not in DYN:
            A[p] = sum(n * (mu - B[q]) for q, n, mu in v) / sum(n for _, n, _ in v)
print("合わない間（間 - A - B。同じ点から同じ点までで長さが変わる所。回数 × ずれの大きい順）:")
rows = []
for (p, q), (n, s, s2) in edges.items():
    mu = s / n; r = mu - A.get(p, 0.0) - B[q]
    var = max(0.0, s2 / n - mu * mu)
    rows.append((n * (var + r * r), p, q, n, r, var ** 0.5))
for w, p, q, n, r, v in sorted(rows, reverse=True)[:24]:
    print(f"  {p:6s} → {q:6s} {n:6d} 回  平均のずれ {r:+6.1f}  ばらつき {v:6.1f}")
print("入る分 B（0 でない点）:", " ".join(f"{q}:{b:+.0f}" for q, b in sorted(B.items(), key=lambda x: -abs(x[1])) if abs(b) >= 1.5))
print("長い間（から → まで: 最大）:")
for (a, b), g in sorted(worst.items(), key=lambda x: -x[1])[:12]:
    print(f"  {a} → {b}: {g}")
print("反転の間隔（鳴らしていた半周期ごと。期待 = 値 + SND_K）:")
for hk in sorted(halfs, key=lambda h: -len(halfs[h]))[:6]:
    v = sorted(halfs[hk]); med = v[len(v) // 2]
    near = sum(1 for x in v if abs(x - med) <= 12) * 100 / len(v)
    print(f"  値 {hk:5d}: {len(v):5d} 回  中央 {med}  平均 {sum(v)/len(v):.1f}  ±12 に {near:.0f}%  最小 {v[0]} 最大 {v[-1]}")
# ループの中の点（DE' に入れておく L）が、途中の別の点にこわされていないか
tl = {}
for l in open(os.path.join(HERE, "ticks.inc"), encoding="utf-8"):
    mm = re.match(r'TL_(\w+)\s+EQU\s+(\d+)', l)
    if mm: tl[mm.group(1)] = int(mm.group(2))
bad =[(n, collections.Counter(v).most_common(1)[0][0], tl.get(n)) for n, v in usedL.items()
       if n not in DYN and collections.Counter(v).most_common(1)[0][0] != tl.get(n)]
for n, u, t in bad:
    print(f"  注意: 点 {n} は L = {u} を使っている（TL_{n} = {t}）")
# L を計算する点は、L ごとのずれを出す（SPR_T0、SPR_T1、SPR_T2 を合わせる）
for n in DYN:
    by = collections.defaultdict(list)
    for u, e in zip(usedL[n], err[n]): by[u].append(e)
    print(f"  {n}: L ごとのずれ（平均）:", " ".join(f"{u}:{sum(v)/len(v):+.1f}×{len(v)}" for u, v in sorted(by.items())))

def tl_value(n):                         # 鳴る場面で出て行く間があれば A + B、なければ間の平均
    if n in A: return round(A[n] + B[n])
    v = gap.get(n) or gap_q.get(n)
    return round(sum(v) / len(v)) if v else 200
if args.check and args.stage is None:
    old = [(n, tl[n], tl_value(n)) for n in sorted(A) if n in tl and abs(tl[n] - tl_value(n)) > 2]
    for n, t, v in old:
        print(f"  注意: TL_{n} = {t} は、測った値 {v} と違う（tick_cal.py を書く形で動かす）")

if not args.check:
    names = sorted(set(ticks.values()))
    out = ["; ticks.inc: 音の点から次の点までのステート数（tick_cal.py が作る。手で直さない）",
           "; エミュレータで 1 命令ずつ動かして測った。出る分 A + 入る分 B（snd_due で待った時間を除く）"]
    for n in names:
        v = gap.get(n) or gap_q.get(n)
        val = tl_value(n)
        note = f"; {len(v)} 回、{min(v)}〜{max(v)}" if v else "; 測れなかった"
        if n in A and abs(B[n]) >= 0.5: note += f"、B {B[n]:+.0f}"
        out.append(f"TL_{n:8s} EQU {val:5d}   {note}")
    open(os.path.join(HERE, "ticks.inc"), "w", encoding="utf-8", newline="\r\n").write("\n".join(out) + "\n")
    print("ticks.inc を書きました。もう一度アセンブルしてください。")
