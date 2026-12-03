; race.inc: 1 ステージを走る（pokerace.asm から INCLUDE する）
;
; race を呼ぶ前に stage と car を決めておく。戻ると race_state が RS_GOAL（ゴール）か RS_OVER（時間切れ）。
; demo = 1 のときは自動で走り、demo_t のコマ数か SPACE で戻る（demo_hit = 1）。BREAK は quit へ。
;
; 速さ speed は 0〜252（× 1.25 が km/h）。1 コマは 8 MHz で約 1/28 秒（平均 284,000 ステート）。
; 進む量、加速、ハンドル、カーブのふくらみは PC-E500 版のタイマ 2 回分の 35/32 倍（= 2.1875 回分）、
; 時間はタイマ 2 回分として TPS = 56 回で 1 秒に数える（1 秒 = 28 コマ）。コマ数で数える長さは 31 コマ / 秒のときの約 32/35。

race:   CALL  load_stage
        CALL  load_car
        CALL  snd_rest          ; 音の状態（裏のレジスタ）を初めに。race_init の中にも音の点がある
        CALL  snd_regs
        CALL  race_init
        LD    A,(demo)
        OR    A
        JR    NZ,race_loop
        LD    A,3*TPS           ; 3、2、1 と数えてから走り出す
        LD    (cdown),A
race_loop:
tk_rl0:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RL0
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  pad_game
        LD    A,(pad_now)
        BIT   7,A               ; BREAK
        JP    NZ,quit
tk_rl1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RL1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  calc_step
        LD    HL,count
        INC   (HL)
        LD    A,(demo)
        OR    A
        JR    Z,race_1
        LD    A,(pad_new)       ; タイトルの後ろで走っている: SPACE で始める
        AND   PAD_SPACE
        JR    Z,race_0
        LD    A,1
        LD    (demo_hit),A
        RET
race_0: LD    HL,(demo_t)
        DEC   HL
        LD    (demo_t),HL
        LD    A,H
        OR    L
        RET   Z
        CALL  autopilot
race_1:
tk_rl2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RL2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(cdown)
        OR    A
        JR    Z,race_2
tk_rlc:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RLC
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  countdown
        JR    race_4
race_2:
tk_rlb:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RLB
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(race_state)
        OR    A
        JR    Z,race_3
tk_rla:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RLA
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  autopilot         ; ゴールや時間切れの後は、自動で流す
        LD    HL,goal_t
        DEC   (HL)
        RET   Z
race_3:
tk_rln:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RLN
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  control
tk_rl3:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RL3
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  advance
tk_rl4:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RL4
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  cars_move
tk_rl5:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RL5
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  items_move
race_4:
tk_rl6:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RL6
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  snd_update        ; このコマの音の高さ
tk_rl7:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RL7
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  frame
        CALL  snd_wait          ; コマの終わりの待ち（その間も鳴らす）
        JP    race_loop

; ---- 初めの値 ----
race_init:
        LD    HL,race_vars      ; race_vars〜race_vars_end を 0 に
        LD    DE,race_vars+1
        LD    BC,race_vars_end-race_vars-1
        LD    (HL),0
        LDIR
        LD    A,(st_time)
        LD    (time),A
        LD    A,(st_irate)
        LD    (item_t),A
        LD    HL,(st_cpd)
        LD    (next_cp),HL
        LD    HL,(st_track)
        LD    (seg_ptr),HL
        CALL  seg_len
        LD    (seg_rem),HL
        LD    IX,rivals         ; ほかの車: 間をあけて並べる
        CALL  respawn
        LD    HL,1500
        LD    (rivals),HL
        LD    IX,rivals+6
        CALL  respawn
        LD    HL,2800
        LD    (rivals+6),HL
        RET

; IX の車を前の遠くに出し直す（奥行き 4000〜6040、車線、速さ、車種は乱数）。
respawn:
tk_rs1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RS1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  random_t
        LD    L,A
        LD    H,0
        ADD   HL,HL
        ADD   HL,HL
        ADD   HL,HL
        LD    DE,4000
        ADD   HL,DE
        LD    (IX+0),L
        LD    (IX+1),H
tk_rs3:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RS3
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  random_lane
tk_rs2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RS2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    B,2               ; ほかの車と同じ車線なら隣の車線へ（2 回まで）
respawn0:
        PUSH  HL
        LD    DE,(rivals+2)
        OR    A
        SBC   HL,DE
        POP   HL
        JR    Z,respawn1
        PUSH  HL
        LD    DE,(rivals+8)
        OR    A
        SBC   HL,DE
        POP   HL
        JR    NZ,respawn2
respawn1:
        LD    DE,LANE           ; 隣へ（LANE の隣は -LANE）
        ADD   HL,DE
        LD    A,L
        CP    LOW(2*LANE)
        JR    NZ,respawn1a
        LD    A,H
        CP    HIGH(2*LANE)
        JR    NZ,respawn1a
        LD    HL,-LANE
respawn1a:
        DJNZ  respawn0
respawn2:
tk_rs4:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RS4
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    (IX+2),L
        LD    (IX+3),H
        LD    A,(st_crange)
        LD    C,A
        CALL  random_below_t
        LD    B,A
        LD    A,(st_cbase)
        ADD   A,B
        LD    (IX+4),A
tk_rs5:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RS5
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  random_t
        AND   1
        LD    (IX+5),A
        RET

; HL = 乱数の車線（-LANE、0、LANE。表で引く）。壊すもの: AF、BC
random_lane:
        LD    C,3
        CALL  random_below_t
        PUSH  DE
        ADD   A,A
        LD    E,A
        LD    D,0
        LD    HL,lane_tab
        ADD   HL,DE
        LD    A,(HL)
        INC   HL
        LD    H,(HL)
        LD    L,A
        POP   DE
        RET
lane_tab:
        DW    0,LANE,-LANE

; A に 0〜C−1 の乱数（random.inc の random_below と同じ値）を、いつも同じ時間で返す。
; 途中に音の点を置く（乱数と掛け算を 1 つの間にすると、4 kHz の半周期 1,000 ステートより長い）。
; 壊すもの: AF、B
random_below_t:
        PUSH  HL
        PUSH  DE
        CALL  random_t
tk_rbm:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RBM
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    E,A
        LD    D,0
        LD    HL,0
        LD    A,C
        LD    B,8
random_bt1:                     ; 足すときも足さないときも 1 回 46 ステート
        ADD   HL,HL             ; 11（積は 16 ビットに収まるので、キャリーは 0）
        RLA                     ; 4
        JP    NC,random_bt2     ; 10
        ADD   HL,DE             ; 11
        DJNZ  random_bt1        ; 13
        JR    random_bt3
random_bt2:
        LD    D,D               ; 4
        CP    0                 ; 7（フラグだけ。次の ADD HL,HL でキャリーは 0 に戻る）
        DJNZ  random_bt1        ; 13
        JR    random_bt3        ; 足すほうと同じ長さにする
random_bt3:
        LD    A,H               ; HL = 乱数 × C
        POP   DE
        POP   HL
        RET

; ---- 1 コマで進む量 = (速さ + 速さ / 4) / 4 × 2 ----
calc_step:
        LD    A,(speed)
        LD    L,A
        LD    H,0
        SRL   A
        SRL   A
        LD    E,A
        LD    D,0
        ADD   HL,DE         ; X = 速さ × 1.25
        SRL   H             ; 進む量 = X × 35/64 = X/2 + X/32 + X/64（31 コマ / 秒のときの X/2 の 35/32 倍）
        RR    L
        LD    D,H
        LD    E,L
        SRL   D
        RR    E
        SRL   D
        RR    E
        SRL   D
        RR    E
        SRL   D
        RR    E
        ADD   HL,DE
        SRL   D
        RR    E
        ADD   HL,DE
        LD    (stp),HL
        RET

; スタートの 3、2、1。0 になったら GO!
countdown:
        LD    A,(cdown)
        SUB   2
        JR    NC,countdown1
        XOR   A
countdown1:
        LD    (cdown),A
        LD    B,A               ; いまの数字 C = 3 - (2*TPS+1 より小) - (TPS+1 より小) - (0)（分かれ道なし）
        CP    2*TPS+1
        LD    A,3
        SBC   A,0
        LD    C,A
        LD    A,B
        CP    TPS+1
        LD    A,C
        SBC   A,0
        LD    C,A
        LD    A,B
        CP    1
        LD    A,C
        SBC   A,0
        LD    C,A
countdown2:
        LD    A,(cd_last)       ; 数字が変わったら出す
        CP    C
        RET   Z
        LD    A,C
        LD    (cd_last),A
        OR    A
        JR    Z,countdown3
        ADD   A,'0'
        LD    (cd_str),A
        LD    HL,sfx_count
        CALL  sfx
        LD    HL,cd_str
        LD    A,1
        LD    B,37
        JP    set_msg
countdown3:
        LD    HL,sfx_go
        CALL  sfx
        LD    HL,s_go
        LD    A,1
        LD    B,23
        JP    set_msg

; 知らせを出す: HL = 文字、A = 1 なら大きい字（1、2 行）、0 なら小さい字（1 行）、B = コマ数
set_msg:
        LD    (msg_big),A
        LD    (msg_ptr),HL
        LD    A,B
        LD    (msg_t),A
        RET

; ---- キーを読む: pad_read に、テンキーの 4（左）と 6（右）を足す（矢印と併用） ----
pad_game:
        LD    A,(pad_now)
        LD    (pad_old),A
        CALL  pad_scan
        LD    A,40H             ; 行 6: 4 は 08h、6 は 20h
        CALL  pad_row_s
        LD    C,0
        BIT   3,A
        JR    Z,pad_game1
        LD    C,PAD_LEFT
pad_game1:
        BIT   5,A
        JR    Z,pad_game2
        SET   1,C               ; PAD_RIGHT
pad_game2:
        LD    A,(pad_now)
        OR    C
        LD    (pad_now),A
        LD    C,A
        LD    A,(pad_old)       ; 新しく押されたもの = 今 かつ 前でない
        CPL
        AND   C
        LD    (pad_new),A
        RET

; pad.inc の pad_read と同じ読み方で pad_now を作る（行を選んでから読むまでの待ちの間も音を進める）。
; 壊すもの: AF、BC
pad_scan:
        LD    C,0
        LD    A,08H             ; 行 3: ↓ 40h、↑ 80h、SPACE 20h
        CALL  pad_row_s
        BIT   6,A
        JR    Z,pad_scan1
        SET   3,C
pad_scan1:
        BIT   7,A
        JR    Z,pad_scan2
        SET   2,C
pad_scan2:
        BIT   5,A
        JR    Z,pad_scan3
        SET   4,C
pad_scan3:
        EX    (SP),HL           ; 45 ステート待つ: 2 行目の後（IN から pad_row_s まで）と
        EX    (SP),HL           ; 長さをそろえる（どちらも tk_rowe から tk_row まで）
        CP    0
        LD    A,10H             ; 行 4: ← 01h、→ 02h、RETURN 80h
        CALL  pad_row_s
        BIT   0,A
        JR    Z,pad_scan4
        SET   0,C
pad_scan4:
        BIT   1,A
        JR    Z,pad_scan5
        SET   1,C
pad_scan5:
        BIT   7,A
        JR    Z,pad_scan6
        SET   5,C
pad_scan6:
        IN    A,(1FH)           ; ビット 7 が BREAK
        AND   80H
        OR    C
        LD    (pad_now),A
        RET

; 行のビット A を選んで列のビットを A に返す（pad.inc の pad_row と同じく約 1,900 ステート待つ。
; その間は 1 回 90 ステートのループで音を進める）。壊すもの: AF、B
pad_row_s:
        OUT   (11H),A
        EXX
        LD    DE,-TL_ROW
        EXX
        LD    B,21
tk_row: EXX                     ; 音の点（29）
        ADD   HL,DE
        CALL  NC,snd_dueA
        EXX
        EX    (SP),HL           ; 19
        EX    (SP),HL           ; 19
        NOP                     ; 4
        NOP                     ; 4
        NOP                     ; 4
        NOP                     ; 4
        DJNZ  tk_row            ; 13（合わせて 96）
tk_rowe:
        EX    AF,AF'
        EXX
        LD    DE,-TL_ROWE
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        IN    A,(10H)
        PUSH  AF
        XOR   A
        OUT   (11H),A
        POP   AF
        RET

; ---- 自動で走る（タイトルの後ろ、ゴールの後）: 道の真ん中に戻るようにハンドルを切る ----
autopilot:
        LD    C,0
        LD    HL,(plat)
        BIT   7,H
        JR    NZ,autopilot1
        LD    DE,-40            ; 右にいる
        ADD   HL,DE
        JR    NC,autopilot2
        LD    C,PAD_LEFT
        JR    autopilot2
autopilot1:
        LD    DE,40             ; 左にいる
        ADD   HL,DE
        BIT   7,H
        JR    Z,autopilot2
        LD    C,PAD_RIGHT
autopilot2:
        LD    A,(race_state)    ; 時間切れの後はブレーキ
        CP    RS_OVER
        JR    Z,autopilot4
        CALL  curve_now         ; きついカーブ（±50 以上）で速すぎれば（150 より上）ブレーキ
        BIT   7,A
        JR    Z,autopilot2a
        NEG
autopilot2a:
        CP    50
        JR    C,autopilot3
        LD    A,(speed)
        CP    151
        JR    C,autopilot3
autopilot4:
        SET   3,C               ; PAD_DOWN
autopilot3:
        LD    A,C
        LD    (pad_now),A
        RET

; ---- キーで速さとハンドル（車の性能に合わせる） ----
control:
        XOR   A
        LD    (brake),A
        LD    A,(c_top)         ; B = 最高速度（ターボ中は上がる）
        LD    B,A
        LD    A,(turbo)
        OR    A
        JR    Z,control0
        LD    A,B
        ADD   A,TURBO_V
        LD    B,A
control0:
        LD    A,(pad_now)       ; ブレーキは ▼ か SPACE
        AND   PAD_DOWN+PAD_SPACE
        JR    NZ,control3
        LD    A,(speed)
        CP    B
        JR    Z,control1
        JR    C,control1
        SUB   2                 ; 最高速度より速ければ、少しずつ落とす
        JR    control4
control1:
        LD    C,A               ; C = 速さ
        LD    A,(crash)         ; 当たった直後は加速しない
        OR    A
        LD    A,C
        JR    NZ,control4
        LD    A,(c_acc)         ; 小数 += 加速 × 2.25（ターボ中は 2 倍。31 コマ / 秒のときの × 2 の約 35/32 倍）
        LD    E,A
        SRL   E
        SRL   E
        ADD   A,A
        ADD   A,E
        LD    E,A
        LD    A,(turbo)
        OR    A
        JR    Z,control1a
        SLA   E
control1a:
        LD    A,(spdf)
        ADD   A,E
        LD    E,A
        AND   7
        LD    (spdf),A
        LD    A,E               ; 速さ += 小数 ÷ 8
        RRCA
        RRCA
        RRCA
        AND   1FH
        ADD   A,C
        JR    C,control2
        CP    B
        JR    C,control4
control2:
        LD    A,B
        JR    control4
control3:
        LD    A,1               ; ブレーキ: 1 コマに 6 と 7 を交互に（31 コマ / 秒のときの 6 の約 35/32 倍）
        LD    (brake),A
        LD    A,(count)
        AND   1
        ADD   A,6
        LD    C,A
        LD    A,(speed)
        SUB   C
        JR    NC,control4
        XOR   A
control4:
tk_ct1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_CT1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    C,A
        LD    A,(offroad)       ; 道の外は遅くなる（1 コマに 4）
        OR    A
        LD    A,C
        JR    Z,control5
        CP    OFFSPD+1
        JR    C,control5
        SUB   4
        JR    C,control4a
        CP    OFFSPD
        JR    NC,control5
control4a:
        LD    A,OFFSPD
control5:
        LD    (speed),A
        ; ハンドル: 1 コマに (速さ / 32 + 車のハンドル) × 1.5（31 コマ / 秒のときの × 1.375 の約 35/32 倍）、止まっていれば曲がらない
        LD    E,0
        OR    A
        JR    Z,control6
        RLCA
        RLCA
        RLCA
        AND   7
        LD    E,A
        LD    A,(c_steer)
        ADD   A,E
        LD    E,A
        SRL   A
        ADD   A,E
        LD    E,A
control6:
        LD    D,0
        XOR   A
        LD    (steer),A
        LD    HL,(plat)
        LD    A,(pad_now)
        BIT   0,A               ; PAD_LEFT
        JR    Z,control7
        OR    A
        SBC   HL,DE
        LD    A,1
        LD    (steer),A
control7:
        LD    A,(pad_now)
        BIT   1,A               ; PAD_RIGHT
        JR    Z,control8
        ADD   HL,DE
        LD    A,2
        LD    (steer),A
control8:
        LD    (plat),HL
tk_ct2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_CT2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        ; 空: カーブ × (速さ / 64) × 2 だけ流す
        CALL  curve_now
        CALL  sext_de
        LD    A,(speed)
        RLCA
        RLCA
        AND   3
        ADD   A,A
        LD    HL,0
        EXX                     ; ループの中の点（回数が速さで変わるので、1 回ごとに点）
        LD    DE,-TL_C8A
        EXX
        JR    Z,tk_c8b
        LD    B,A
control8a:
tk_c8a: EXX
        ADD   HL,DE
        CALL  NC,snd_dueA
        EXX
        ADD   HL,DE
        DJNZ  control8a
control8b:
tk_c8b:
        EX    AF,AF'
        EXX
        LD    DE,-TL_C8B
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    BC,(bg)
        ADD   HL,BC
        LD    (bg),HL
        ; カーブで外へふくらむ: カーブ × (速さ / 16) × すべり × 4/3 / 256
        LD    A,(speed)
        RRCA
        RRCA
        RRCA
        RRCA
        AND   0FH
        LD    HL,0
        JR    Z,control9
        LD    C,A               ; 回数 = 速さ ÷ 16 × グリップ（グリップは車ごとに同じなので、このループの時間は変わらない）
        LD    A,(c_grip)
        LD    B,A
        XOR   A
control8c:
        ADD   A,C
        DJNZ  control8c
        LD    B,A
        EXX
        LD    DE,-TL_CT3
        EXX
control8d:
tk_ct3: EXX                     ; 1 回ごとに音の点
        ADD   HL,DE
        CALL  NC,snd_dueA
        EXX
        ADD   HL,DE
        DJNZ  control8d
tk_ct6:
        EX    AF,AF'
        EXX
        LD    DE,-TL_CT6
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    D,H               ; HL = P + P/4 + P/8 + P/16（31 コマ / 秒のときの P + P/4 + P/16 の約 35/32 倍）
        LD    E,L
        SRA   D
        RR    E
        SRA   D
        RR    E
        ADD   HL,DE
        SRA   D
        RR    E
        ADD   HL,DE
        SRA   D
        RR    E
        ADD   HL,DE
        LD    DE,128
        ADD   HL,DE
        LD    E,H               ; DE = 上位バイト（符号付き）
        LD    A,H
        RLA
        SBC   A,A
        LD    D,A
        LD    HL,(plat)
        OR    A
        SBC   HL,DE
        JR    control10
control9:
        LD    HL,(plat)
        PUSH  HL                ; ふくらむ道と長さを合わせる（CT6 → CT4 と C8B → CT4 の入る分 B が同じになるように）
        POP   HL
        NOP
        NOP
control10:
tk_ct4:
        EX    AF,AF'
        EXX
        LD    DE,-TL_CT4
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        ; 壁: -WALL〜WALL
        BIT   7,H
        JR    NZ,control11
        PUSH  HL
        LD    DE,-WALL-1
        ADD   HL,DE
        POP   HL
        JR    NC,control12
        LD    HL,WALL
        JR    control12
control11:
        PUSH  HL
        LD    DE,WALL
        ADD   HL,DE
        POP   HL
        JR    C,control12
        LD    HL,-WALL
control12:
        LD    (plat),HL
tk_ct5:
        EX    AF,AF'
        EXX
        LD    DE,-TL_CT5
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        ; 道の外か: |横の位置| > EDGE（絶対値は分かれ道なしで: (x XOR S) - S、S = 符号）
        LD    A,H
        RLA
        SBC   A,A
        LD    E,A
        XOR   L
        SUB   E
        LD    L,A
        LD    A,H
        XOR   E
        SBC   A,E
        LD    H,A
        LD    DE,-EDGE-1
        ADD   HL,DE
        SBC   A,A
        AND   1
        LD    (offroad),A
        LD    HL,crash
        LD    A,(HL)
        OR    A
        JR    Z,control13
        DEC   (HL)
control13:
        LD    A,(turbo)         ; ターボの残り
        SUB   2
        JR    NC,control14
        XOR   A
control14:
        LD    (turbo),A
        RET

; HL = -HL。壊すもの: AF
neg_hl: XOR   A
        SUB   L
        LD    L,A
        SBC   A,A
        SUB   H
        LD    H,A
        RET

; DE = A を符号付きで広げたもの。壊すもの: AF
sext_de:
        LD    E,A
        RLA
        SBC   A,A
        LD    D,A
        RET

; HL = A（符号付き）÷ 2 を 2 バイトに。壊すもの: AF
sext_half:
        LD    L,A
        RLA
        SBC   A,A
        LD    H,A
        SRA   H
        RR    L
        RET

; HL = 区間の長さ（表の 1 バイト × 128）。HL = 区間
seg_len:
        LD    A,(HL)
        LD    H,A
        LD    L,0
        SRL   H
        RR    L
        RET

; A = いまの区間のカーブ（符号付き）。壊すもの: HL
curve_now:
        LD    HL,(seg_ptr)
        INC   HL
        LD    A,(HL)
        RET

; HL = 次の区間（いまの区間 + 2。長さ 0 ならコースの初め）。壊すもの: AF
next_seg:
        LD    HL,(seg_ptr)
        INC   HL
        INC   HL
        LD    A,(HL)
        OR    A
        RET   NZ
        LD    HL,(st_track)
        RET

; ---- 進む: 位置、区間、距離、時間、チェックポイント、ゴール ----
advance:
        LD    DE,(stp)
        LD    HL,(pos)
        ADD   HL,DE
        LD    (pos),HL
        LD    HL,(odo)          ; 距離（3 バイト）
        ADD   HL,DE
        LD    (odo),HL
        JR    NC,advance1
        LD    HL,odo+2
        INC   (HL)
advance1:
        LD    HL,(seg_rem)      ; 区間の残り
        OR    A
        SBC   HL,DE
        JR    C,advance2
        JR    NZ,advance3
advance2:                       ; 次の区間へ
tk_ad1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_AD1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'

        PUSH  HL
        CALL  next_seg
        LD    (seg_ptr),HL
        CALL  seg_len
        POP   DE
        ADD   HL,DE
advance3:
        LD    (seg_rem),HL
        LD    A,(demo)
        OR    A
        RET   NZ
        LD    A,(race_state)
        OR    A
        RET   NZ
        ; 距離の点: DIST 1 ごとに 10 点
        LD    A,(dist_last)
        LD    B,A
        LD    A,(odo+1)
        CP    B
        JR    Z,advance3a
tk_ad4:
        EX    AF,AF'
        EXX
        LD    DE,-TL_AD4
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    (dist_last),A
        LD    DE,0010H
        CALL  add_score
advance3a:
tk_ad3:
        EX    AF,AF'
        EXX
        LD    DE,-TL_AD3
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    HL,(odo+1)        ; チェックポイント、ゴール
        LD    DE,(next_cp)
        OR    A
        SBC   HL,DE
        JR    C,advance5
        LD    HL,section
        INC   (HL)
        LD    A,(st_secs)
        LD    B,A
        LD    A,(HL)
        CP    B
        JR    C,advance4
        LD    A,RS_GOAL         ; ゴール
        LD    (race_state),A
        LD    A,82
        LD    (goal_t),A
        LD    HL,sfx_goal
        CALL  sfx
        LD    HL,s_goal
        LD    A,1
        LD    B,82
        JP    set_msg
advance4:
tk_ad2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_AD2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'

        LD    HL,(next_cp)      ; チェックポイント: 時間が増える、1000 点
        LD    DE,(st_cpd)
        ADD   HL,DE
        LD    (next_cp),HL
        LD    A,(st_bonus)
        LD    B,A
        LD    A,(time)
        ADD   A,B
        CP    100
        JR    C,advance4a
        LD    A,99
advance4a:
        LD    (time),A
        LD    DE,1000H
        CALL  add_score
        LD    HL,sfx_check
        CALL  sfx
        LD    HL,s_check
        XOR   A
        LD    B,55
        CALL  set_msg
advance5:
        LD    A,(tfrac)         ; 時間: タイマ TPS 回で 1 秒
        ADD   A,2
        CP    TPS
        JR    C,advance8
        SUB   TPS
        LD    (tfrac),A
        LD    HL,time
        DEC   (HL)
        JR    Z,advance6
        LD    A,(HL)            ; 残り 5 秒からは毎秒鳴らす
        CP    6
        RET   NC
        LD    HL,sfx_warn
        JP    sfx
advance6:
        LD    A,RS_OVER         ; 時間切れ
        LD    (race_state),A
        LD    A,73
        LD    (goal_t),A
        LD    HL,s_timeup
        LD    A,1
        LD    B,73
        JP    set_msg
advance8:
        LD    (tfrac),A
        RET

; ---- 得点を足す: DE = 足す数（BCD 4 桁）。壊すもの: AF、HL ----
add_score:
        LD    HL,score+3
        LD    A,(HL)
        ADD   A,E
        DAA
        LD    (HL),A
        DEC   HL
        LD    A,(HL)
        ADC   A,D
        DAA
        LD    (HL),A
        DEC   HL
        LD    A,(HL)
        ADC   A,0
        DAA
        LD    (HL),A
        DEC   HL
        LD    A,(HL)
        ADC   A,0
        DAA
        LD    (HL),A
        RET

; ---- ほかの車を動かす、追い越し、当たり ----
cars_move:
        LD    IX,rivals
        LD    B,CARS
cars_move1:
tk_cm1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_CM1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        PUSH  BC
        LD    L,(IX+0)          ; 奥行き += 車の速さ × 2.1875（= 2 + 1/8 + 1/16）- 自分の進む量
        LD    H,(IX+1)
        LD    C,H               ; C = 前の上位バイト
        LD    E,(IX+4)
        LD    D,0
        ADD   HL,DE
        ADD   HL,DE
        LD    A,E
        SRL   A
        SRL   A
        SRL   A
        LD    E,A
        ADD   HL,DE
        SRL   E
        ADD   HL,DE
        LD    DE,(stp)
        OR    A
        SBC   HL,DE
        LD    (IX+0),L
        LD    (IX+1),H
        LD    A,C               ; 追い越した（0 以上 → 負）、追い越された（負 → 0 以上）
        XOR   H
        JP    P,cars_move3
        BIT   7,C
        JR    NZ,cars_move2
        LD    A,(demo)
        OR    A
        JR    NZ,cars_move3
        LD    HL,passes         ; 追い越した: 100 点
        INC   (HL)
        JR    NZ,cars_move1b
        DEC   (HL)
cars_move1b:
        LD    DE,0100H
        CALL  add_score
        LD    HL,sfx_pass
        CALL  sfx
        JR    cars_move3
cars_move2:
        LD    HL,passes         ; 追い越された
        LD    A,(HL)
        OR    A
        JR    Z,cars_move3
        DEC   (HL)
cars_move3:
tk_cm2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_CM2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    L,(IX+0)
        LD    H,(IX+1)
        BIT   7,H
        JR    Z,cars_move5
        LD    DE,800            ; 後ろへ遠く離れたら、前に出し直す
        ADD   HL,DE
        BIT   7,H
        JR    Z,cars_move9
        JR    cars_move6
cars_move5:
        LD    DE,-FAR           ; 前へ遠く離れたら、出し直す
        ADD   HL,DE
        JR    NC,cars_move7
cars_move6:
        CALL  respawn
        JR    cars_move9
cars_move7:
tk_cm3:
        EX    AF,AF'
        EXX
        LD    DE,-TL_CM3
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    L,(IX+0)          ; 当たり: 奥行き 0〜HITZ、横の差が HITX 未満
        LD    H,(IX+1)
        LD    DE,-HITZ
        ADD   HL,DE
        JR    C,cars_move9
tk_cm6:                         ; 近い車だけ（分かれた直後に点）
        EX    AF,AF'
        EXX
        LD    DE,-TL_CM6
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(crash)
        LD    HL,demo
        OR    (HL)
        JR    NZ,cars_move9
tk_cm7:
        EX    AF,AF'
        EXX
        LD    DE,-TL_CM7
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    L,(IX+2)
        LD    H,(IX+3)
        LD    DE,(plat)
        OR    A
        SBC   HL,DE
        LD    DE,HITX-1
        ADD   HL,DE
        LD    DE,-(2*HITX-1)
        ADD   HL,DE
        JR    C,cars_move9
        CALL  crash_now
cars_move9:
tk_cm4:
        EX    AF,AF'
        EXX
        LD    DE,-TL_CM4
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    DE,6
        ADD   IX,DE
        POP   BC
        DEC   B
        JP    NZ,cars_move1
        ; 遠い順に並べる（2 台を比べて入れ替える）
cars_order:
tk_cm5:
        EX    AF,AF'
        EXX
        LD    DE,-TL_CM5
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    HL,(rivals)
        LD    A,H
        XOR   80H
        LD    H,A
        LD    DE,(rivals+6)
        LD    A,D
        XOR   80H
        LD    D,A
        OR    A
        SBC   HL,DE
        RET   NC
tk_cm8:                         ; 入れ替えるときだけ（分かれた直後に点）
        EX    AF,AF'
        EXX
        LD    DE,-TL_CM8
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    HL,rivals
        LD    DE,rivals+6
        LD    B,6
cars_order1:
        LD    A,(DE)
        LD    C,(HL)
        LD    (HL),A
        LD    A,C
        LD    (DE),A
        INC   HL
        INC   DE
        DJNZ  cars_order1
        RET

; IX の車に当たった: 遅くなり、相手は前へ押し出される。
crash_now:
        LD    A,(speed)
        SRL   A
        SRL   A
        LD    (speed),A
        XOR   A
        LD    (turbo),A
        LD    A,CRASH_T
        LD    (crash),A
        LD    L,(IX+0)
        LD    H,(IX+1)
        LD    DE,500
        ADD   HL,DE
        LD    (IX+0),L
        LD    (IX+1),H
        LD    HL,sfx_crash
        CALL  sfx
        LD    HL,s_crash
        XOR   A
        LD    B,37
        JP    set_msg

; ---- アイテム: ときどき前に出し、近づいたら取る ----
items_move:
        LD    A,(demo)
        OR    A
        JR    NZ,items_move1
        LD    HL,item_tf        ; 次を出すまで（2 コマに 1 つ数える）
        INC   (HL)
        LD    A,(HL)
        AND   1
        JR    NZ,items_move1
tk_im4:
        EX    AF,AF'
        EXX
        LD    DE,-TL_IM4
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    HL,item_t
        LD    A,(HL)
        OR    A
        JR    Z,items_move0
        DEC   (HL)
        JR    NZ,items_move1
items_move0:
        CALL  item_spawn
tk_im3:
        EX    AF,AF'
        EXX
        LD    DE,-TL_IM3
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'

items_move1:
        LD    IX,items
        LD    B,NITEMS
items_move2:
tk_im1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_IM1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        PUSH  BC
        LD    A,(IX+5)
        OR    A
        JR    Z,items_move9
        LD    L,(IX+0)          ; 道に止まっている: 自分が進んだ分だけ近づく
        LD    H,(IX+1)
        LD    DE,(stp)
        OR    A
        SBC   HL,DE
        LD    (IX+0),L
        LD    (IX+1),H
        JR    NC,items_move3
        XOR   A                 ; 通り過ぎた
        LD    (IX+5),A
        JR    items_move9
items_move3:
tk_im2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_IM2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    DE,-HITZ          ; 取る: 奥行き 0〜HITZ、横の差が ITEMX 未満
        ADD   HL,DE
        JR    C,items_move9
tk_im5:                         ; 近いアイテムだけ
        EX    AF,AF'
        EXX
        LD    DE,-TL_IM5
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    L,(IX+2)
        LD    H,(IX+3)
        LD    DE,(plat)
        OR    A
        SBC   HL,DE
        LD    DE,ITEMX-1
        ADD   HL,DE
        LD    DE,-(2*ITEMX-1)
        ADD   HL,DE
        JR    C,items_move9
        XOR   A
        LD    (IX+5),A
        LD    A,(IX+4)
        CALL  item_take
items_move9:
        LD    DE,6
        ADD   IX,DE
        POP   BC
        DJNZ  items_move2
        RET

; 空いている所にアイテムを出す（種類: ターボ 35%、時計 25%、コイン 30%、オイル 10%）。
item_spawn:
        LD    A,(st_irate)
        LD    (item_t),A
        LD    IX,items
        LD    A,(IX+5)
        OR    A
        JR    Z,item_spawn1
        LD    IX,items+6
        LD    A,(IX+5)
        OR    A
        RET   NZ
item_spawn1:
tk_is0:                         ; 出すときだけ（乱数を引く長い道の前に点）
        EX    AF,AF'
        EXX
        LD    DE,-TL_IS0
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  random_t
        LD    L,A
        LD    H,0
        ADD   HL,HL
        LD    DE,4200
        ADD   HL,DE
        LD    (IX+0),L
        LD    (IX+1),H
tk_is1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_IS1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  random_lane
        LD    (IX+2),L
        LD    (IX+3),H
tk_is2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_IS2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    C,100
        CALL  random_below_t
tk_is3:
        EX    AF,AF'
        EXX
        LD    DE,-TL_IS3
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    C,0
        CP    35
        JR    C,item_spawn2
        INC   C
        CP    60
        JR    C,item_spawn2
        INC   C
        CP    90
        JR    C,item_spawn2
        INC   C
item_spawn2:
        LD    (IX+4),C
        LD    (IX+5),1
        RET

; A の種類のアイテムを取った。
item_take:
        OR    A
        JR    NZ,item_take1
        LD    A,TURBO_T         ; ターボ
        LD    (turbo),A
        LD    DE,sfx_turbo
        LD    HL,s_turbo
        JR    item_take8
item_take1:
        DEC   A
        JR    NZ,item_take2
        LD    A,(time)          ; 時計: +5 秒
        ADD   A,5
        CP    100
        JR    C,item_take1a
        LD    A,99
item_take1a:
        LD    (time),A
        LD    DE,sfx_clock
        LD    HL,s_plus5
        JR    item_take8
item_take2:
        DEC   A
        JR    NZ,item_take3
        LD    DE,0500H          ; コイン: 500 点
        CALL  add_score
        LD    DE,sfx_coin
        LD    HL,s_coin
        JR    item_take8
item_take3:
        LD    A,(speed)         ; オイル: 回る、速さ 3/4
        LD    B,A
        SRL   A
        SRL   A
        LD    C,A
        LD    A,B
        SUB   C
        LD    (speed),A
        LD    A,27
        LD    (crash),A
        XOR   A
        LD    (turbo),A
        LD    DE,sfx_oil
        LD    HL,s_oil
item_take8:
        PUSH  HL
        EX    DE,HL
        CALL  sfx
        POP   HL
        XOR   A
        LD    B,37
        JP    set_msg
