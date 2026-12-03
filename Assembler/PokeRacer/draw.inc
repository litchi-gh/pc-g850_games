; draw.inc: 1 コマを描いて液晶に送る（pokerace.asm から INCLUDE する）
;
; 画面: 0 行目 = 計器（字）、1 行目 = 空（y = 15 が地平線）と知らせ、2〜5 行目 = 道（d = 1〜32、y = 16〜47）。
; 横の位置は x + 56 の 1 バイトで持つ（-56〜199。見えるのは 56〜199 = x 0〜143）。
; 道の中心のずれは v = (カーブのずれ) - (横の位置 × d) を 1 本の数で持ち、
; 1 ラインごとに w += カーブ、v += w の 2 回の足し算で次のラインへ進む（PC-E500 版と同じ）。

frame:  CALL  draw_sky
tk_fr0:                         ; 空の後（空の最後の 8 バイトから、消すループまでを 1 つの間にする）
        EX    AF,AF'
        EXX
        LD    DE,-TL_FR0
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    HL,screen+288     ; 2〜5 行目を消す（8 バイトごとに音の点）
        LD    BC,72*256+0
        EXX
        LD    DE,-TL_CLR
        EXX
tk_clr: EXX
        ADD   HL,DE
        CALL  NC,snd_dueA
        EXX
        LD    (HL),C
        INC   HL
        LD    (HL),C
        INC   HL
        LD    (HL),C
        INC   HL
        LD    (HL),C
        INC   HL
        LD    (HL),C
        INC   HL
        LD    (HL),C
        INC   HL
        LD    (HL),C
        INC   HL
        LD    (HL),C
        INC   HL
        DJNZ  tk_clr
tk_clre:
        EX    AF,AF'
        EXX
        LD    DE,-TL_CLRE
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  draw_road
        CALL  draw_trees
tk_fr1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_FR1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(demo)
        OR    A
        JR    NZ,frame1
        CALL  draw_gate
tk_fr3:
        EX    AF,AF'
        EXX
        LD    DE,-TL_FR3
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  draw_items
frame1:
tk_fr4:
        EX    AF,AF'
        EXX
        LD    DE,-TL_FR4
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  draw_cars
tk_fr5:
        EX    AF,AF'
        EXX
        LD    DE,-TL_FR5
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  draw_turbo
tk_fr7:
        EX    AF,AF'
        EXX
        LD    DE,-TL_FR7
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  draw_player
tk_fr6:
        EX    AF,AF'
        EXX
        LD    DE,-TL_FR6
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  draw_hud
tk_fr2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_FR2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  draw_msg
        JP    lcd_show

; ---- 空: ステージの絵（256 列で 1 周）を、bg の上位バイトだけずらして 1 行目に ----
; 8 バイトずつ 18 回写す。絵の終わりに来たら（BC = 0）、その場で絵の初めに戻って続ける
; （ずれによって分かれる所を、1 バイト分の小さな寄り道だけにする。音の点の間の長さをそろえる）。
draw_sky:
        LD    A,(bg+1)
        LD    C,A
        LD    B,0
        LD    HL,(st_sky)
        PUSH  HL                ; 絵の初め（戻る所）
        ADD   HL,BC
        LD    A,C               ; BC = 絵の終わりまで（ずれ 0 なら 256）
        NEG
        LD    C,A
        SUB   1
        SBC   A,A
        AND   1
        LD    B,A
        LD    DE,screen+144
        LD    A,18
draw_sky1:
tk_ldir:
        EX    AF,AF'
        EXX
        LD    DE,-TL_LDIR
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LDI
        JP    PO,sky_w1
sky_r1: LDI
        JP    PO,sky_w2
sky_r2: LDI
        JP    PO,sky_w3
sky_r3: LDI
        JP    PO,sky_w4
sky_r4: LDI
        JP    PO,sky_w5
sky_r5: LDI
        JP    PO,sky_w6
sky_r6: LDI
        JP    PO,sky_w7
sky_r7: LDI
        JP    PO,sky_w8
sky_r8: DEC   A
        JR    NZ,draw_sky1
        POP   HL
        RET
; 絵の終わり: HL = 絵の初め（BC は 0 から減って FFFFh になり、もう来ない）。29 ステート
sky_w1: EX    (SP),HL
        JP    sky_r1
sky_w2: EX    (SP),HL
        JP    sky_r2
sky_w3: EX    (SP),HL
        JP    sky_r3
sky_w4: EX    (SP),HL
        JP    sky_r4
sky_w5: EX    (SP),HL
        JP    sky_r5
sky_w6: EX    (SP),HL
        JP    sky_r6
sky_w7: EX    (SP),HL
        JP    sky_r7
sky_w8: EX    (SP),HL
        JP    sky_r8

; ---- 道: 手前（d = 32）から奥（d = 1）へ。左右の路肩（縞のときは太く、1 つ手前のラインの端までつなぐ）、
;      車線の線 2 本（縞の反対のとき）。ラインごとの中心を lined に残す ----
draw_road:
        CALL  curve_now         ; いまの区間と次の区間のカーブ ÷ 2
        CALL  sext_half
        LD    (rd_cc),HL
        CALL  next_seg
        INC   HL
        LD    A,(HL)
        CALL  sext_half
        LD    (rd_nc),HL
        LD    HL,(plat)         ; w = 横の位置、v = -(横の位置 × 32)
        LD    (rd_w),HL
        ADD   HL,HL
        ADD   HL,HL
        ADD   HL,HL
        ADD   HL,HL
        ADD   HL,HL
        CALL  neg_hl
        LD    (rd_v),HL
        LD    IX,road_tab
        LD    A,32
        LD    (rd_d),A
draw_road1:
tk_rd1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RD1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    L,(IX+5)          ; 区間の境目より奥なら、ここから次の区間のカーブ
        LD    H,(IX+6)
        LD    DE,(seg_rem)
        OR    A
        SBC   HL,DE
        SBC   A,A               ; 奥なら次の区間のカーブ: 分かれずに、キャリーなら rd_cc（= rd_nc - 2）
        LD    D,A
        ADD   A,A
        LD    E,A               ; DE = -2 か 0
        LD    HL,rd_nc
        ADD   HL,DE
        LD    A,(HL)
        INC   HL
        LD    H,(HL)
        LD    L,A
        LD    (rd_cc),HL
draw_road2:
        LD    L,(IX+5)          ; 縞 = (奥行き + 位置) の 256 ごと
        LD    H,(IX+6)
        LD    DE,(pos)
        ADD   HL,DE
        LD    A,H
        AND   1
        LD    (rd_st),A
        LD    A,(IX+2)
        LD    (rd_mask),A
        LD    L,(IX+0)
        LD    H,(IX+1)
        LD    (rd_base),HL
        LD    A,(rd_v+1)        ; 中心 + 56 = v の上位 + 128
        XOR   80H
        LD    (rd_c),A
tk_rd2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RD2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    HL,lined
        LD    A,(rd_d)
        LD    E,A
        LD    D,0
        ADD   HL,DE
        LD    A,(rd_c)
        LD    (HL),A
        LD    A,E               ; 道幅の半分 = 2 × d
        ADD   A,A
        LD    (rd_hw),A
        ; 左の路肩
        LD    A,(rd_c)
        LD    HL,rd_hw
        SUB   (HL)
        JR    NC,draw_road3
        XOR   A
draw_road3:
        LD    (rd_ra),A
        LD    (rd_rb),A
        LD    B,A
        LD    A,(rd_st)         ; 縞のときは太く: ra = B - 太さ（分かれ道を作らず、縞でなければ 0 を引く）
        NEG
        AND   (IX+3)
        LD    C,A
        LD    A,B
        SUB   C
        JR    NC,draw_road3a
        XOR   A
draw_road3a:
        LD    (rd_ra),A
draw_road4:
tk_rd3:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RD3
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(prev_l)
        LD    C,A
        LD    A,B
        LD    (prev_l),A
        LD    A,(rd_d)
        CP    32                ; いちばん手前はつながない（自分の端 B とつなぐ = 変わらない。時間をそろえる）
        LD    A,C
        JR    NZ,draw_road4a
        LD    A,B
draw_road4a:
        CALL  join
tk_rdl:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RDL
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  hrun
tk_rdr:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RDR
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        ; 右の路肩
        LD    A,(rd_c)
        LD    HL,rd_hw
        ADD   A,(HL)
        JR    NC,draw_road5
        LD    A,255
draw_road5:
        LD    (rd_ra),A
        LD    (rd_rb),A
        LD    B,A
        LD    A,(rd_st)
        NEG
        AND   (IX+3)
        ADD   A,B
        JR    NC,draw_road5a
        LD    A,255
draw_road5a:
        LD    (rd_rb),A
draw_road6:
tk_rd6:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RD6
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(prev_r)
        LD    C,A
        LD    A,B
        LD    (prev_r),A
        LD    A,(rd_d)
        CP    32
        LD    A,C
        JR    NZ,draw_road6a
        LD    A,B
draw_road6a:
        CALL  join
tk_rdj:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RDJ
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  hrun
tk_rdx:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RDX
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        ; 車線の線（縞の反対のとき。遠いラインには描かない）
        LD    A,(rd_d)              ; 縞のとき、または d < 4 なら描かない（分かれ道は 1 つ）
        CP    4
        SBC   A,A
        LD    B,A
        LD    A,(rd_st)
        OR    B
        JR    NZ,draw_road7
tk_ln1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_LN1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(rd_c)
        SUB   (IX+4)
        CALL  NC,lane_dot
tk_ln2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_LN2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(rd_c)
        ADD   A,(IX+4)
        CALL  NC,lane_dot
draw_road7:
tk_rd7:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RD7
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    HL,(rd_w)         ; 次のライン: w += カーブ、v += w
        LD    DE,(rd_cc)
        ADD   HL,DE
        LD    (rd_w),HL
        LD    DE,(rd_v)
        ADD   HL,DE
        LD    (rd_v),HL
        LD    DE,8
        ADD   IX,DE
        LD    HL,rd_d
        DEC   (HL)
        JP    NZ,draw_road1
tk_rde:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RDE
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        RET

; (rd_ra)〜(rd_rb) を、1 つ手前のラインの端 A までのばす（ra = min(ra, A+1)、rb = max(rb, A-1)）。
join:   CP    255
        JR    Z,join1
        INC   A
        LD    HL,rd_ra
        CP    (HL)
        JR    NC,join0
        LD    (HL),A
join0:  DEC   A
join1:  OR    A
        RET   Z
        DEC   A
        LD    HL,rd_rb
        CP    (HL)
        JR    C,join2           ; RET C にしない（書くときと書かないときの長さをそろえる）
        LD    (HL),A
join2:  RET

; (rd_ra)〜(rd_rb)（x + 56）に、そのラインのビットで横線を引く。見える範囲の外は切る。
hrun:   LD    A,(rd_ra)
        CP    56
        JR    NC,hrun1
        LD    A,56
hrun1:  LD    E,A
        LD    A,(rd_rb)
        CP    200
        JR    C,hrun2
        LD    A,199
hrun2:  SUB   E
        LD    C,255
        JR    NC,hrun3
        XOR   A                 ; 範囲が空: 模様 0 で 1 バイト（何も変えない。点の間の長さをそろえる）
        LD    C,A
hrun3:  INC   A
        LD    B,A
        LD    D,0
        LD    HL,(rd_base)
        ADD   HL,DE
        LD    A,(rd_mask)
        AND   C
        LD    C,A
        EXX                     ; 1 バイトごとに音の点
        LD    DE,-TL_HRUN
        EXX
tk_hrun:
        EXX
        ADD   HL,DE
        CALL  NC,snd_dueA
        EXX
        LD    A,(HL)
        OR    C
        LD    (HL),A
        INC   HL
        DJNZ  tk_hrun
        RET

; A（x + 56）に車線の点（手前の 17 ラインは 2 ドット）
lane_dot:
        CP    56
        RET   C
        CP    200
        RET   NC
        LD    E,A
        LD    D,0
        LD    HL,(rd_base)
        ADD   HL,DE
        LD    A,(rd_mask)
        LD    C,A
        OR    (HL)
        LD    (HL),A
        LD    A,(rd_d)          ; 2 ドット目は d ≥ 16 だけ（分かれ道を作らず、模様を 0 にして書く）
        SUB   16
        SBC   A,A
        CPL
        AND   C
        LD    C,A
        LD    A,E
        CP    199
        RET   NC
        INC   HL
        LD    A,C
        OR    (HL)
        LD    (HL),A
        RET

; HL の奥行き（0〜8191）を A = ライン に直す。0 は遠すぎる、33 はいちばん手前より近い。壊すもの: AF、DE、HL
; 分かれ道なし（いつも同じ時間。音の点の間の長さをそろえる）: 8192 以上（負も）はマスクで 0 にする
z_to_d: LD    A,H
        CP    32
        SBC   A,A               ; マスク: 8192 未満なら FFh、以上なら 0
        LD    D,A
        LD    A,L
        RLCA
        RLCA
        RLCA
        AND   7
        LD    E,A
        LD    A,H
        AND   1FH
        ADD   A,A
        ADD   A,A
        ADD   A,A
        OR    E
        LD    E,A
        LD    A,D
        LD    D,0
        LD    HL,z_line
        ADD   HL,DE
        AND   (HL)
        RET

; ---- 縦線: x + 56 = (vx)、y = (vy0)〜(vy1) を模様 (vpat) で描く（模様の 0 の所は消す）。
;      見える範囲（x 0〜143、y 8〜47）の外は切る。壊すもの: AF、BC、DE、HL
; 音の点は、切って描かないときも描くときも、分かれた直後に置く（点から点までの長さをそろえる）。
; 呼ぶ所では、戻った直後に音の点を置く（vline_t を使う）。
tk_vlx:                         ; 左右の外: 描かない
        EX    AF,AF'
        EXX
        LD    DE,-TL_VLX
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        RET
tk_vly:                         ; 上下の外: 描かない
        EX    AF,AF'
        EXX
        LD    DE,-TL_VLY
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        RET
vline:
        LD    A,(vx)
        SUB   56                ; 56 未満は 200 以上になる（外かどうかを 1 回で見る）
        CP    144
        JR    NC,tk_vlx
tk_vl0:
        EX    AF,AF'
        EXX
        LD    DE,-TL_VL0
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    E,A
        LD    A,(vy0)
        CP    8
        JR    NC,vline1
        LD    A,8
vline1: LD    C,A               ; C = y0
        LD    A,(vy1)
        CP    48
        JR    C,vline2
        LD    A,47
vline2: CP    C
        JR    C,tk_vly
tk_vl:
        EX    AF,AF'
        EXX
        LD    DE,-TL_VL
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    B,A               ; B = y1
        AND   7                 ; 下のマスク
        LD    HL,bot_mask
        ADD   A,L
        LD    L,A
        JR    NC,vline3
        INC   H
vline3: LD    A,(HL)
        LD    (vl_bm),A
        LD    A,C               ; HL = 行の先頭 + x
        RRCA
        RRCA
        RRCA
        AND   1FH
        LD    D,A               ; D = 上の行
        ADD   A,A
        LD    HL,row_addr
        ADD   A,L
        LD    L,A
        JR    NC,vline4
        INC   H
vline4: LD    A,(HL)
        INC   HL
        LD    H,(HL)
        ADD   A,E
        LD    L,A
        JR    NC,vline5
        INC   H
vline5:
tk_vl2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_VL2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        EXX                     ; ここから後は、ループの中の点 tk_vrow だけ（DE' をこわさない）
        LD    DE,-TL_VROW
        EXX
        LD    A,C               ; 上のマスク
        AND   7
        PUSH  HL
        LD    HL,top_mask
        ADD   A,L
        LD    L,A
        JR    NC,vline6
        INC   H
vline6: LD    C,(HL)
        POP   HL
        LD    A,B               ; B = 下の行 - 上の行
        RRCA
        RRCA
        RRCA
        AND   1FH
        SUB   D
        LD    B,A
vline7: LD    A,B
        OR    A
        JR    NZ,vline8
        LD    A,(vl_bm)
        AND   C
        LD    C,A
vline8: LD    A,C               ; (HL) = (HL) AND NOT マスク OR (マスク AND 模様)
        CPL
        AND   (HL)
        LD    D,A
        LD    A,(vpat)
        AND   C
        OR    D
        LD    (HL),A
        LD    A,B
        OR    A
        JR    Z,vline_end
        DEC   B
        LD    DE,144
        ADD   HL,DE
        LD    C,0FFH
tk_vrow:
        EXX
        ADD   HL,DE
        CALL  NC,snd_dueA
        EXX
        JR    vline7
vline_end:
tk_vle:
        EX    AF,AF'
        EXX
        LD    DE,-TL_VLE
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        RET

; 中心 (ob_x) から (ob_j) 列の左右 2 列に、(vy0)〜(vy1) の縦線
col_pair:
        LD    A,(ob_x)
        LD    HL,ob_j
        SUB   (HL)
        JR    NC,col_pair1
        LD    A,255             ; 画面の左の外: 外の列にして vline に捨てさせる（点の間の長さをそろえる）
col_pair1:
        LD    (vx),A
        CALL  vline
tk_cp:
        EX    AF,AF'
        EXX
        LD    DE,-TL_CP
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(ob_x)
        LD    HL,ob_j
        ADD   A,(HL)
        JR    NC,col_pair2
        LD    A,255             ; 右の外（同じ）
col_pair2:
        LD    (vx),A
        JR    vline_t

; (ob_x) + A に縦線（列 1 つ）
col_at: LD    HL,ob_x
        ADD   A,(HL)
        LD    (vx),A
; vline を呼び、戻った直後に音の点
vline_t:
        CALL  vline
tk_vlt:
        EX    AF,AF'
        EXX
        LD    DE,-TL_VLT
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        RET

; (vy0) = A、(vy1) = (ob_bot)
to_bot: LD    (vy0),A
        LD    A,(ob_bot)
        LD    (vy1),A
        RET

; ---- 道ばたの物: 左右に 1024 ごと（右は半分ずらす）。種類はステージで決まる。遠い順に描く ----
draw_trees:
        XOR   A
        LD    (ob_side),A
        LD    A,(st_objl)
        LD    (ob_type),A
        LD    HL,(pos)
        CALL  draw_trees1
tk_tr8:
        EX    AF,AF'
        EXX
        LD    DE,-TL_TR8
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,1
        LD    (ob_side),A
        LD    A,(st_objr)
        LD    (ob_type),A
        LD    HL,(pos)
        LD    DE,512
        ADD   HL,DE
draw_trees1:
        LD    A,H               ; 次の物までの奥行き = 1024 - (位置 mod 1024)
        AND   3
        LD    H,A
        EX    DE,HL
        LD    HL,1024
        OR    A
        SBC   HL,DE
draw_trees2:
tk_tr0:
        EX    AF,AF'
        EXX
        LD    DE,-TL_TR0
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        PUSH  HL                ; いちばん遠い物（ZOBJ より近いもの）まで進む
        LD    DE,1024-ZOBJ
        ADD   HL,DE
        POP   HL
        JR    C,draw_trees3
        LD    DE,1024
        ADD   HL,DE
        JR    draw_trees2
draw_trees3:
tk_tr1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_TR1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    (ob_z),HL
        CALL  z_to_d
        SUB   4                 ; 描くのは d = 4〜32 だけ（1 回で見る。分かれ道を 1 つに）
        CP    29
        JR    NC,draw_trees4
        ADD   A,4
        LD    (ob_d),A
        CALL  draw_obj
draw_trees4:
tk_tr2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_TR2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    HL,(ob_z)         ; 1 つ手前へ
        LD    DE,-1024
        ADD   HL,DE
        JR    C,draw_trees3
tk_tr9:
        EX    AF,AF'
        EXX
        LD    DE,-TL_TR9
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        RET

; ライン (ob_d) に、種類 (ob_type) の物を 1 つ（左右は ob_side）。大きさは obj_tab から。
draw_obj:
tk_obj:
        EX    AF,AF'
        EXX
        LD    DE,-TL_OBJ
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(ob_d)
        LD    E,A
        LD    D,0
        LD    HL,lined
        ADD   HL,DE
        LD    B,(HL)            ; B = 中心
        LD    HL,obj_tab
        ADD   HL,DE
        ADD   HL,DE
        ADD   HL,DE
        ADD   HL,DE
        LD    A,(HL)
        LD    (ob_top),A
        INC   HL
        LD    A,(HL)
        LD    (ob_cb),A
        INC   HL
        LD    A,(HL)
        LD    (ob_w),A
        INC   HL
        LD    C,(HL)            ; C = 中心からの距離
        LD    A,E
        ADD   A,15
        LD    (ob_bot),A
        LD    A,(ob_side)
        OR    A
        LD    A,B
        JR    NZ,draw_obj1
        SUB   C
        RET   C
        JP    draw_obj2         ; 右と長さをそろえる（JP 10、右は LD B,B 4: 26 と 25）
draw_obj1:
        ADD   A,C
        RET   C
        LD    B,B
draw_obj2:
tk_obj2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_OBJ2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    (ob_x),A
        LD    A,0FFH
        LD    (vpat),A
        XOR   A
        LD    (ob_j),A
        LD    A,(ob_type)
        ADD   A,A
        LD    E,A
        LD    D,0
        LD    HL,obj_jump
        ADD   HL,DE
        LD    A,(HL)
        INC   HL
        LD    H,(HL)
        LD    L,A
        JP    (HL)
obj_jump:
        DW    pine,palm,cactus,building,lamp,post,rock

; 物を描く所の音の点: col_pair、col_at、trunk から戻った直後と、分かれ道の直後に置く。
; 縦線（vline）の最後の点から次の点までが、どの物でも同じ長さになる。

; 松: 葉は外の列ほど 2 ドットずつ下がる三角、幹は葉の下から根もとまで。
pine:
tk_pn0:
        EX    AF,AF'
        EXX
        LD    DE,-TL_PN0
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(ob_j)
        ADD   A,A
        LD    HL,ob_top
        ADD   A,(HL)
        LD    B,A
        LD    A,(ob_cb)
        CP    B
        JR    C,pine1
        LD    (vy1),A
        LD    A,B
        LD    (vy0),A
        CALL  col_pair
tk_pn1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_PN1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    HL,ob_j
        LD    A,(ob_w)
        CP    (HL)
        JR    Z,pine1
        INC   (HL)
        JR    pine
pine1:
tk_pn2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_PN2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(ob_cb)
        CALL  to_bot
trunk:  XOR   A
        CALL  col_at
tk_tk1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_TK1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(ob_d)
        CP    16
        RET   C
tk_tk2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_TK2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,1
        JP    col_at

; ヤシ: 細い幹がてっぺんまで、葉は左右に垂れる。
palm:
tk_pa0:
        EX    AF,AF'
        EXX
        LD    DE,-TL_PA0
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(ob_top)
        INC   A
        CALL  to_bot
        CALL  trunk
tk_pa1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_PA1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(ob_w)
        INC   A
        LD    B,A
palm1:
tk_pa3:
        EX    AF,AF'
        EXX
        LD    DE,-TL_PA3
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        PUSH  BC
        LD    A,B
        LD    (ob_j),A
        LD    HL,palm_sq        ; 外ほど大きく下がる: てっぺん + j × j ÷ 4（表で引く。時間をそろえる）
        ADD   A,L
        LD    L,A
        JR    NC,palm2
        INC   H
palm2:  LD    A,(HL)
        LD    HL,ob_top
        ADD   A,(HL)
        LD    (vy0),A
        INC   A
        LD    (vy1),A
        CALL  col_pair
tk_pa2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_PA2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        POP   BC
        DJNZ  palm1
        RET
palm_sq: DB   0,0,1,2,4,6,9     ; j × j ÷ 4（j = 0〜6。葉の幅 ob_w は 5 まで）

; サボテン: 太い幹、左右の腕（葉の下で横に出て、上へ伸びる）。
cactus:
tk_ca0:
        EX    AF,AF'
        EXX
        LD    DE,-TL_CA0
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(ob_top)
        CALL  to_bot
        CALL  trunk
tk_ca1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_CA1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(ob_w)
        OR    A
        RET   Z
tk_ca4:
        EX    AF,AF'
        EXX
        LD    DE,-TL_CA4
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    (ob_j),A
        LD    A,(ob_top)        ; 腕の縦: てっぺん + 2 〜 葉の下
        ADD   A,2
        LD    (vy0),A
        LD    A,(ob_cb)
        LD    (vy1),A
        CALL  col_pair
tk_ca2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_CA2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(ob_cb)         ; 腕の横
        LD    (vy0),A
cactus1:
        LD    HL,ob_j
        DEC   (HL)
        RET   Z
tk_ca5:
        EX    AF,AF'
        EXX
        LD    DE,-TL_CA5
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  col_pair
tk_ca3:
        EX    AF,AF'
        EXX
        LD    DE,-TL_CA3
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        JR    cactus1

; ビル: 屋上から根もとまで。両端の列は線、中の列は窓の模様。
building:
tk_bd0:
        EX    AF,AF'
        EXX
        LD    DE,-TL_BD0
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(ob_d)
        LD    E,A
        LD    D,0
        LD    HL,bld_tab
        ADD   HL,DE
        ADD   HL,DE
        ADD   HL,DE
        ADD   HL,DE
        LD    A,(HL)
        CALL  to_bot
        INC   HL
        LD    A,(HL)
        LD    (ob_j),A
        CALL  col_pair          ; 両端
tk_bd1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_BD1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
building1:
        LD    HL,ob_j
        DEC   (HL)
        RET   M
tk_bd3:
        EX    AF,AF'
        EXX
        LD    DE,-TL_BD3
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(HL)
        AND   1
        LD    A,0FFH
        JR    Z,building1a
        LD    A,55H
building1a:
        LD    (vpat),A
        CALL  col_pair
tk_bd2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_BD2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        JR    building1

; 街灯: 柱と、道のほうへ出た腕と明かり。
lamp:
tk_la0:
        EX    AF,AF'
        EXX
        LD    DE,-TL_LA0
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(ob_top)
        CALL  to_bot
        XOR   A
        CALL  col_at
tk_la1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_LA1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(ob_top)        ; 腕
        LD    (vy0),A
        LD    (vy1),A
        LD    A,(ob_w)
        INC   A
        LD    B,A
lamp1:
tk_la3:
        EX    AF,AF'
        EXX
        LD    DE,-TL_LA3
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        PUSH  BC
        LD    A,(ob_side)       ; 左の街灯は右へ、右の街灯は左へ
        OR    A
        LD    A,B
        JR    Z,lamp2
        NEG
lamp2:  CALL  col_at
tk_la2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_LA2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        POP   BC
        DJNZ  lamp1
tk_la4:
        EX    AF,AF'
        EXX
        LD    DE,-TL_LA4
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(vy0)           ; 明かり
        INC   A
        LD    (vy1),A
        LD    A,(ob_w)
        INC   A
        LD    B,A
        LD    A,(ob_side)
        OR    A
        LD    A,B
        JR    Z,lamp3
        NEG
lamp3:  JP    col_at

; 柵の柱: 根もとから短い縦線（手前は 2 列）。
post:
tk_po0:
        EX    AF,AF'
        EXX
        LD    DE,-TL_PO0
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(ob_d)
        SRL   A
        SRL   A
        INC   A
        LD    B,A
        LD    A,(ob_bot)
        SUB   B
        CALL  to_bot
        JP    trunk

; 岩: 丸い山。中心から外へ 1 列ごとに 1 ドット低い。
rock:   LD    A,(ob_w)
        LD    B,A
        LD    A,(ob_j)
        CP    B
        JR    Z,rock1
        RET   NC
rock1:
tk_ro2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RO2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,B               ; 高さ = w - j
        LD    HL,ob_j
        SUB   (HL)
        LD    B,A
        LD    A,(ob_bot)
        SUB   B
        CALL  to_bot
        CALL  col_pair
tk_ro1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_RO1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    HL,ob_j
        INC   (HL)
        JR    rock

; ゲートを描かずに戻る所。戻る所ごとに音の点を置く（どこから戻っても、点から点までの長さが変わらない）
tk_gx1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_GX1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        RET
tk_gx2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_GX2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        RET
tk_gx3:
        EX    AF,AF'
        EXX
        LD    DE,-TL_GX3
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        RET
draw_gate_far:                  ; 奥行きが描けない所: 描くときと、GT0 から次の点までの長さを近くする
        LD    B,17
draw_gate_far1:
        DJNZ  draw_gate_far1
tk_gx5:
        EX    AF,AF'
        EXX
        LD    DE,-TL_GX5
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        RET

; ---- チェックポイントのゲート: 次のチェックポイントまで DIST で 32 より近いとき ----
draw_gate:
        LD    HL,(next_cp)
        LD    DE,(odo+1)
        OR    A
        SBC   HL,DE
        JR    C,tk_gx1
        LD    A,H
        OR    A
        JR    NZ,tk_gx2
        LD    A,L
        CP    32
        JR    NC,tk_gx3
tk_gt0:
        EX    AF,AF'
        EXX
        LD    DE,-TL_GT0
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    H,L               ; 奥行き = DIST の差 × 256 - 距離の下位バイト
        LD    L,0
        LD    A,(odo)
        LD    E,A
        LD    D,0
        OR    A
        SBC   HL,DE
        SBC   A,A               ; 負（通り過ぎた）なら H = FFh にして、z_to_d が 0 を返すようにする
        OR    H                 ; （分かれ道を作らない）
        LD    H,A
        CALL  z_to_d
        DEC   A                 ; 0 と 33 は描かない（どちらも同じ時間で戻る）
        CP    32
        JR    NC,draw_gate_far
        INC   A
        LD    (ob_d),A
        LD    E,A               ; 柱: 中心 ± (道幅 + 3)
        LD    D,0
        LD    HL,lined
        ADD   HL,DE
        LD    B,(HL)
        LD    A,E
        ADD   A,A
        ADD   A,3
        LD    C,A
        LD    A,B
        SUB   C
        JR    NC,draw_gate1
        XOR   A
draw_gate1:
        LD    (rd_ra),A         ; 左の柱
        LD    A,B
        ADD   A,C
        JR    NC,draw_gate2
        LD    A,255
draw_gate2:
        LD    (rd_rb),A         ; 右の柱
        LD    HL,bld_tab+2      ; 柱のてっぺんと、板の太さ
        ADD   HL,DE
        ADD   HL,DE
        ADD   HL,DE
        ADD   HL,DE
        LD    A,(HL)
        LD    (ob_top),A
        INC   HL
        LD    A,(HL)
        LD    (ob_w),A
tk_gt1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_GT1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(section)       ; ゴールは板が 2 ドット太い（分かれ道を作らない）
        INC   A
        LD    B,A
        LD    A,(st_secs)
        SUB   B                 ; 0 ならゴール
        NEG                     ; ゴールでなければキャリー
        SBC   A,A
        CPL
        AND   2
        LD    HL,ob_w
        ADD   A,(HL)
        LD    (HL),A
        LD    A,E
        ADD   A,15
        LD    (ob_bot),A
        ; 横の板: 上と下の 1 ドットを消し、間はチェッカー模様。板は 9 ドットまでなので、
        ; 2 行分のバイト（16 ビット）の、消すマスク gb_a と模様 gb_p で描く。模様は列ごとに gb_m（55h、AAh）をかける
        LD    A,(ob_top)
        DEC   A
        SUB   8                 ; 8 より上は 8（分かれ道を作らない）
        LD    C,A
        SBC   A,A
        CPL
        AND   C
        ADD   A,8
        LD    C,A               ; C = 消す範囲の上の y
        AND   0F8H
        LD    B,A               ; B = その行の上の y
        LD    A,C
        SUB   B
        LD    D,A
        LD    A,(ob_top)
        LD    HL,ob_w
        ADD   A,(HL)
        SUB   B
        LD    E,A               ; 消す範囲 = ビット D〜E
        PUSH  DE
        CALL  mask16
        LD    (gb_a),HL
tk_gt3:
        EX    AF,AF'
        EXX
        LD    DE,-TL_GT3
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        POP   DE
        DEC   E
        LD    A,(ob_top)
        SUB   B
        LD    D,A               ; 模様の範囲 = ビット (てっぺん)〜E - 1
        CALL  mask16
tk_gt2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_GT2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    (gb_p),HL
        LD    A,B               ; HL = 行の先頭 - 56 + 左端
        RRCA
        RRCA
        RRCA
        AND   1FH
        ADD   A,A
        LD    E,A
        LD    D,0
        LD    HL,row_addr
        ADD   HL,DE
        LD    E,(HL)
        INC   HL
        LD    D,(HL)
        LD    HL,-56
        ADD   HL,DE
        LD    A,(rd_ra)
        CP    56
        JR    NC,draw_gate4a
        LD    A,56
draw_gate4a:
        LD    C,A               ; C = 左端（x + 56）
        LD    E,A
        LD    D,0
        ADD   HL,DE
        LD    A,C               ; 列の模様のマスク: ループの初めで CPL すると、偶数の列が 55h、奇数の列が AAh
        RRCA
        SBC   A,A
        XOR   0AAH
        LD    (gb_m),A
        LD    A,(rd_rb)
        CP    200
        JR    C,draw_gate4b
        LD    A,199
draw_gate4b:
        SUB   C
        JR    C,draw_gate5
        INC   A
        LD    B,A               ; B = 列の数
        LD    DE,144
        EXX
        LD    DE,-TL_GCOL
        EXX
draw_gate4c:
tk_gcol:
        EXX
        ADD   HL,DE
        CALL  NC,snd_dueA
        EXX
        LD    A,(gb_m)          ; 列ごとに模様のマスクを入れ替える（分かれ道を作らない）
        CPL
        LD    (gb_m),A
        LD    A,(gb_a)          ; 上の行
        CPL
        AND   (HL)
        LD    (sp_ph),A
        LD    A,(gb_p)
        PUSH  HL
        LD    HL,gb_m
        AND   (HL)
        LD    HL,sp_ph
        OR    (HL)
        POP   HL
        LD    (HL),A
        ADD   HL,DE             ; 下の行
        LD    A,(gb_a+1)
        CPL
        AND   (HL)
        LD    (sp_ph),A
        LD    A,(gb_p+1)
        PUSH  HL
        LD    HL,gb_m
        AND   (HL)
        LD    HL,sp_ph
        OR    (HL)
        POP   HL
        LD    (HL),A
        SBC   HL,DE             ; AND、OR の後はキャリーが 0
        INC   HL
        DJNZ  draw_gate4c
draw_gate5:
tk_gce:
        EX    AF,AF'
        EXX
        LD    DE,-TL_GCE
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,0FFH            ; 柱（板の後に描く）
        LD    (vpat),A
        LD    A,(ob_top)
        CALL  to_bot
        LD    A,(rd_ra)
        CALL  gate_post
tk_gp2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_GP2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(rd_rb)
gate_post:
        LD    (vx),A
        CALL  vline
tk_gp1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_GP1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(ob_d)
        CP    16
        RET   C
        LD    HL,vx
        INC   (HL)
        RET   Z
        JP    vline_t

; HL = ビット D〜E を立てた 16 ビット（E < D なら 0）= (D 以上のビット) AND NOT (E + 1 以上のビット)。
; 表で引き、分かれ道がなく、どの値でも同じ時間（音の点の間の長さをそろえる）。壊すもの: AF、DE
mask16: PUSH  BC
        LD    A,D
        CALL  ge16
        PUSH  HL
        LD    A,E
        INC   A
        CALL  ge16
        POP   DE
        LD    A,L
        CPL
        AND   E
        LD    L,A
        LD    A,H
        CPL
        AND   D
        LD    H,A
        POP   BC
        RET
; HL = A 以上のビットを立てた 16 ビット（A が 16 以上なら 0）。壊すもの: AF、BC
ge16:   SUB   16
        LD    C,A
        SBC   A,A
        AND   C
        ADD   A,16              ; A は 16 より上なら 16
        ADD   A,A
        LD    C,A
        LD    B,0
        LD    HL,ge_tab
        ADD   HL,BC
        LD    A,(HL)
        INC   HL
        LD    H,(HL)
        LD    L,A
        RET
ge_tab: DW    0FFFFH,0FFFEH,0FFFCH,0FFF8H,0FFF0H,0FFE0H,0FFC0H,0FF80H
        DW    0FF00H,0FE00H,0FC00H,0F800H,0F000H,0E000H,0C000H,08000H,0

; ---- キャラクタ（高さ 8、1 列 = マスク、絵）: HL = コマ、B = 幅、C = 左の x + 56、(sp_y) = 上の y ----
; マスクの 1 の所を消して絵を描く。見える範囲（x 0〜143）の外の列は描かない。
spr_draw:
tk_spr:
        EX    AF,AF'
        EXX
        LD    DE,-TL_SPR
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(sp_y)
        AND   7
        LD    (sp_s),A
        LD    A,(sp_y)
        RRCA
        RRCA
        RRCA
        AND   1FH
        LD    (sp_r),A
        PUSH  HL
        ; 1 列の長さ（音の点に使う）を表で引く（時間をそろえる）: 下の行にもかかるときは後ろの 8 個
        LD    A,(sp_r)
        CP    5
        SBC   A,A
        AND   16
        LD    E,A
        LD    A,(sp_s)
        ADD   A,A
        ADD   A,E
        LD    E,A
        LD    D,0
        LD    HL,spr_tl_tab
        ADD   HL,DE
        LD    A,(HL)
        INC   HL
        LD    H,(HL)
        LD    L,A
        LD    (spr_tl),HL
        LD    A,(sp_r)
        ADD   A,A
        LD    E,A
        LD    D,0
        LD    HL,row_addr
        ADD   HL,DE
        LD    E,(HL)
        INC   HL
        LD    D,(HL)
        LD    HL,-56
        ADD   HL,DE
        LD    E,C
        LD    D,0
        ADD   HL,DE
        EX    DE,HL             ; DE = 描く所
        POP   HL
tk_scol:
        EXX
        LD    DE,(spr_tl)
        ADD   HL,DE
        CALL  NC,snd_dueA
        EXX
spr_draw1:
        LD    A,C
        CP    56
        JR    C,spr_clip
        CP    200
        JR    NC,spr_clipr
        PUSH  BC
        PUSH  HL
        LD    A,(sp_s)
        OR    A
        JR    NZ,spr_draw2
        LD    A,(DE)            ; 行にそろっている
        OR    (HL)
        XOR   (HL)
        INC   HL
        OR    (HL)
        LD    (DE),A
        JR    spr_draw8
spr_draw2:
        LD    C,(HL)            ; BC = マスク、HL = 絵を s ドット下へ
        INC   HL
        LD    L,(HL)
        LD    H,0
        LD    B,H
spr_draw3:
        SLA   C
        RL    B
        ADD   HL,HL
        DEC   A
        JR    NZ,spr_draw3
        LD    A,(DE)
        OR    C
        XOR   C
        OR    L
        LD    (DE),A
        LD    A,(sp_r)
        CP    5
        JR    NC,spr_draw8
        LD    A,H
        LD    (sp_ph),A
        LD    HL,144
        ADD   HL,DE
        LD    A,(HL)
        OR    B
        XOR   B
        LD    B,A
        LD    A,(sp_ph)
        OR    B
        LD    (HL),A
spr_draw8:
        POP   HL
        POP   BC
spr_draw9:
        INC   HL
        INC   HL
        INC   DE
        INC   C
        DJNZ  tk_scol
tk_send:
        EX    AF,AF'
        EXX
        LD    DE,-TL_SEND
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        RET
; 見えない列: 列の点で引いた 1 列分を返し、この短い道の分（ステート、手で数えた）を引く
spr_clipr:
        EXX
        LD    DE,-213           ; 右の外
        JR    spr_clip1
spr_clip:
        EXX
        LD    DE,-187           ; 左の外
spr_clip1:
        ADD   HL,DE
        LD    DE,(spr_tl)
        OR    A
        SBC   HL,DE
        EXX
        JR    spr_draw9
; 1 列の長さ（負の数）: ずらす量 s = 0〜7。ずらさないなら SPR_T0、ずらすなら SPR_T1 + 43 × s、
; 下の行にもかかるときは + SPR_T2
spr_tl_tab:
        DW    -SPR_T0,-(SPR_T1+43),-(SPR_T1+86),-(SPR_T1+129)
        DW    -(SPR_T1+172),-(SPR_T1+215),-(SPR_T1+258),-(SPR_T1+301)
        DW    -SPR_T0,-(SPR_T1+SPR_T2+43),-(SPR_T1+SPR_T2+86),-(SPR_T1+SPR_T2+129)
        DW    -(SPR_T1+SPR_T2+172),-(SPR_T1+SPR_T2+215),-(SPR_T1+SPR_T2+258),-(SPR_T1+SPR_T2+301)

; DE = 横の位置（符号付き）× A ÷ 256 を HL に（符号付き）。壊すもの: AF、BC、DE
; 符号は分かれ道なしで扱う（x の絶対値 = (x XOR S) - S、S = 符号。時間をそろえる）
mul_lat:
        LD    C,A
        LD    A,D               ; B = S（FFh = 負）
        RLA
        SBC   A,A
        LD    B,A
        PUSH  BC
        LD    A,D
        XOR   B
        LD    D,A
        LD    A,E
        XOR   B
        SUB   B
        LD    E,A
        LD    A,D
        SBC   A,B
        LD    D,A
        LD    HL,0
        XOR   A
        LD    B,8
mul_lat2:                       ; 足すときも足さないときも 1 回 25 ステート（音の点の間をそろえる）
        ADD   HL,HL
        RLA
        SLA   C
        JR    NC,mul_lat3
        ADD   HL,DE
        ADC   A,0
        DJNZ  mul_lat2
        JR    mul_lat4
mul_lat3:
        NOP
        NOP
        RET   C                 ; キャリーは 0 なので戻らない（5 ステート）
        DJNZ  mul_lat2
        JR    mul_lat4
mul_lat4:
        LD    L,H
        LD    H,A
        POP   BC                ; B = S: 負なら符号を戻す
        LD    A,H
        XOR   B
        LD    H,A
        LD    A,L
        XOR   B
        SUB   B
        LD    L,A
        LD    A,H
        SBC   A,B
        LD    H,A
        RET

; IX の奥行きと横の位置から、ライン (ob_d) と中心 (ob_x、x + 56) を決める。描けなければ C = 1。
; ob_x は 2 バイトで返す（HL）
place:
tk_pl1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_PL1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    L,(IX+0)          ; 後ろにいる物、8192 より遠い物は描かない（z_to_d が 0 を返す）
        LD    H,(IX+1)
        CALL  z_to_d
        OR    A
        SCF
        RET   Z
        CP    33
        JR    NZ,place1
        LD    A,32
place1: LD    (ob_d),A
tk_pl2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_PL2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    E,(IX+2)          ; x = 中心 + 横の位置 × d / 256
        LD    D,(IX+3)
        CALL  mul_lat
tk_pl3:
        EX    AF,AF'
        EXX
        LD    DE,-TL_PL3
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(ob_d)
        LD    E,A
        LD    D,0
        PUSH  HL
        LD    HL,lined
        ADD   HL,DE
        LD    E,(HL)
        POP   HL
        ADD   HL,DE             ; HL = x + 56（符号付き 2 バイト）
        ADD   A,8               ; 上の y = d + 8
        LD    (sp_y),A
        OR    A
        RET

; HL = 中心（x + 56）、DE = キャラクタ（DB 幅、コマ…）、A = コマ。左端が 0〜255 に入れば描く。
spr_center:
        PUSH  AF
        LD    A,(DE)            ; 幅
        LD    B,A
        SRL   A
        LD    C,A
        PUSH  BC
        LD    B,0
        OR    A
        SBC   HL,BC             ; 左端
        POP   BC
        LD    A,H
        OR    A
        JR    NZ,spr_center9
tk_sc1:                         ; 描くとき（分かれ道の後に点を置いて、時間をそろえる）
        EX    AF,AF'
        EXX
        LD    DE,-TL_SC1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    C,L
        INC   DE                ; コマの初め = DE + 1 + コマ × 幅 × 2
        POP   AF
        LD    L,A
        LD    H,0
        PUSH  BC
        LD    C,B
        LD    B,0
        EX    DE,HL             ; HL = 初め、DE = コマ
        EXX
        LD    DE,-TL_SCF
        EXX
        OR    A
        JR    Z,spr_center2
spr_center1:
tk_scf: EXX
        ADD   HL,DE
        CALL  NC,snd_dueA
        EXX
        ADD   HL,BC
        ADD   HL,BC
        DEC   E
        JR    NZ,spr_center1
spr_center2:
tk_sc2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_SC2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        POP   BC
        JP    spr_draw
spr_center9:                    ; 見えない
tk_sc9:
        EX    AF,AF'
        EXX
        LD    DE,-TL_SC9
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        POP   AF
        RET

; ---- ほかの車（遠い順） ----
draw_cars:
        LD    IX,rivals
        CALL  draw_car
tk_dc0:
        EX    AF,AF'
        EXX
        LD    DE,-TL_DC0
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    IX,rivals+6
draw_car:
        CALL  place
        JR    C,tk_dcx
        PUSH  HL                ; HL = 中心（place の答え）
        LD    A,(ob_d)          ; 大きさ: d 28 から L、20 から M、12 から S、それより遠いと XS（表で引く）
        AND   3CH
        RRCA
        LD    E,A
        LD    D,0
        LD    HL,car_szt
        ADD   HL,DE
        LD    E,(HL)
        INC   HL
        LD    D,(HL)
        POP   HL
        LD    A,(IX+5)
        JP    spr_center
tk_dcx:
        EX    AF,AF'
        EXX
        LD    DE,-TL_DCX
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        RET
car_szt:                       ; d ÷ 4 = 0〜8
        DW    rival_xs,rival_xs,rival_xs,rival_s,rival_s,rival_m,rival_m,rival_l,rival_l

; ---- アイテム（遠い順に 3 段の大きさ、コマ = 種類） ----
draw_items:
        LD    IX,items
        CALL  draw_item
tk_di0:
        EX    AF,AF'
        EXX
        LD    DE,-TL_DI0
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    IX,items+6
draw_item:
        LD    A,(IX+5)
        OR    A
        JR    Z,tk_dix
tk_di1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_DI1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  place
        JR    C,tk_dix
        PUSH  HL                ; HL = 中心（place の答え）
        LD    A,(ob_d)          ; 大きさ: d 26 から L、16 から M、それより遠いと S（表で引く）
        AND   3EH
        LD    E,A
        LD    D,0
        LD    HL,item_szt
        ADD   HL,DE
        LD    E,(HL)
        INC   HL
        LD    D,(HL)
        POP   HL
        LD    A,(IX+4)
        JP    spr_center
tk_dix:
        EX    AF,AF'
        EXX
        LD    DE,-TL_DIX
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        RET
item_szt:                      ; d ÷ 2 = 0〜16
        DW    item_s,item_s,item_s,item_s,item_s,item_s,item_s,item_s
        DW    item_m,item_m,item_m,item_m,item_m,item_l,item_l,item_l,item_l

; ---- ターボの線（PC-E500 版と同じ）: ターボ中、道の両側に短い横線（7 ドット）を 4 本、外から内へ流す ----
; 線ごとに、ライン（road_tab の行）と流れる速さ（コマあたりのドット）を turbo_tab に持ち、ずれを tb_off に
; 足していく（32 ドットで 1 周）。左は x = ずれ、右は x = 137 - ずれ から。見える範囲の中なので hrun は切らない。
tk_tbx:                         ; ターボでないとき（相対ジャンプが届くように前に置く）
        EX    AF,AF'
        EXX
        LD    DE,-TL_TBX
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        RET
draw_turbo:
        LD    A,(turbo)
        OR    A
        JR    Z,tk_tbx
tk_tb0:
        EX    AF,AF'
        EXX
        LD    DE,-TL_TB0
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    IX,turbo_tab
        LD    HL,tb_off
        LD    B,4
draw_turbo1:
tk_tb3:
        EX    AF,AF'
        EXX
        LD    DE,-TL_TB3
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        PUSH  BC
        PUSH  HL
        LD    E,(IX+0)          ; そのラインの行の先頭 - 56 とビット（road_tab から）
        LD    D,(IX+1)
        LD    A,(DE)
        LD    (rd_base),A
        INC   DE
        LD    A,(DE)
        LD    (rd_base+1),A
        INC   DE
        LD    A,(DE)
        LD    (rd_mask),A
        LD    A,(HL)            ; ずれ = (ずれ + 速さ) の 32 ごと
        ADD   A,(IX+2)
        AND   31
        LD    (HL),A
        ADD   A,56              ; 左: x = ずれ
        LD    (rd_ra),A
        ADD   A,6
        LD    (rd_rb),A
        CALL  hrun
tk_tb1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_TB1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        POP   HL
        PUSH  HL
        LD    A,56+137          ; 右: x = 137 - ずれ
        SUB   (HL)
        LD    (rd_ra),A
        ADD   A,6
        LD    (rd_rb),A
        CALL  hrun
tk_tb2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_TB2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        POP   HL
        POP   BC
        INC   HL
        INC   IX
        INC   IX
        INC   IX
        DJNZ  draw_turbo1
tk_tbe:
        EX    AF,AF'
        EXX
        LD    DE,-TL_TBE
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        RET
; PC-E500 版の y 12、18、24、29（道は y 9〜31）を、こちらの道（y 16〜47、ライン d = y - 15）に直した
turbo_tab:                      ; DW road_tab の行（d のライン = road_tab + (32 - d) × 8）、DB 速さ
        DW    road_tab+(32-5)*8
        DB    3
        DW    road_tab+(32-13)*8
        DB    5
        DW    road_tab+(32-22)*8
        DB    4
        DW    road_tab+(32-29)*8
        DB    6

; ---- 自分の車: まっすぐ/左/右 × タイヤ 2 コマ、ブレーキでランプ。当たった後は回る。道の外ではゆれて砂ぼこり ----
draw_player:
        LD    A,(steer)
        LD    B,A
        LD    A,(crash)
        OR    A
        JR    Z,draw_player1
        LD    B,1               ; 回る: 左と右を 2 コマずつ
        LD    A,(count)
        AND   2
        JR    Z,draw_player1
        LD    B,2
draw_player1:
        CALL  player_make
        LD    C,64+56           ; x
        LD    A,(speed)         ; 道の外を走っているとき（分かれ道は 1 つにする）
        NEG
        SBC   A,A
        LD    B,A
        LD    A,(offroad)
        NEG
        SBC   A,A
        AND   B
        JR    Z,tk_dp3
tk_dp1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_DP1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(count)         ; 道の外: 左右にゆれて、砂ぼこり
        AND   1
        ADD   A,C
        LD    C,A
        PUSH  BC
        LD    A,40
        LD    (sp_y),A
        LD    A,(count)
        AND   1
        LD    HL,64+56-4        ; 左のタイヤの横
        LD    DE,dust
        PUSH  AF
        CALL  spr_center
tk_dp2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_DP2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        POP   AF
        XOR   1
        LD    HL,64+56+20       ; 右のタイヤの横
        LD    DE,dust
        CALL  spr_center
        POP   BC
draw_player3:
tk_dp3:
        EX    AF,AF'
        EXX
        LD    DE,-TL_DP3
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,40
        LD    (sp_y),A
        LD    HL,pl_buf
        LD    B,16
        JP    spr_draw

; 自分の車の絵を pl_buf に組み立てる。B = 向き（0 まっすぐ、1 左、2 右）
; 1 列のバイト = (上 3 行: 向きの部品 AND 07h) OR (体: 部品 0 AND 18h) OR (ランプ AND 20h) OR (タイヤ AND C0h)
player_make:
tk_pm:
        EX    AF,AF'
        EXX
        LD    DE,-TL_PM
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    IX,(c_spr)        ; 部品 0
        PUSH  IX
        POP   IY                ; IY = 上の 3 行
        LD    HL,2
        LD    A,B
        OR    A
        JR    Z,player_make1
        LD    DE,32             ; 左: 部品 1
        ADD   IY,DE
        DEC   A
        JR    Z,player_make1
        LD    DE,30             ; 右: 部品 1 を右から（列を逆に）
        ADD   IY,DE
        LD    HL,-2
player_make1:
        LD    (pm_step),HL
        LD    HL,(c_spr)        ; HL = ランプ（ブレーキなら部品 2）
        LD    A,(brake)
        OR    A
        JR    Z,player_make2
        LD    DE,64
        ADD   HL,DE
player_make2:
        LD    DE,(c_spr)        ; DE = タイヤ（位置の 128 ごとに部品 3）
        LD    A,(pos)
        AND   80H
        JR    Z,player_make3
        LD    A,96
        ADD   A,E
        LD    E,A
        JR    NC,player_make3
        INC   D
player_make3:
        LD    BC,pl_buf
        LD    (pm_out),BC
        LD    A,16
        LD    (pm_n),A
tk_pmcol:
        EX    AF,AF'
        EXX
        LD    DE,-TL_PMCOL
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
player_make4:
        LD    A,(IY+0)          ; マスク
        AND   07H
        LD    C,A
        LD    A,(IX+0)
        AND   18H
        OR    C
        LD    C,A
        LD    A,(HL)
        AND   20H
        OR    C
        LD    C,A
        LD    A,(DE)
        AND   0C0H
        OR    C
        LD    C,A
        INC   HL
        INC   DE
tk_pmc2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_PMC2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(IY+1)          ; 絵
        AND   07H
        LD    B,A
        LD    A,(IX+1)
        AND   18H
        OR    B
        LD    B,A
        LD    A,(HL)
        AND   20H
        OR    B
        LD    B,A
        LD    A,(DE)
        AND   0C0H
        OR    B
        INC   HL
        INC   DE
        PUSH  HL
        LD    HL,(pm_out)
        LD    (HL),C
        INC   HL
        LD    (HL),A
        INC   HL
        LD    (pm_out),HL
        LD    BC,(pm_step)
        ADD   IY,BC
        INC   IX
        INC   IX
        POP   HL
        LD    A,(pm_n)
        DEC   A
        LD    (pm_n),A
        JR    NZ,tk_pmcol
tk_pme:
        EX    AF,AF'
        EXX
        LD    DE,-TL_PME
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        RET

; ---- 計器（0 行目）: TIME 残り、ステージ、速さ KM、得点 ----
draw_hud:
        LD    A,(demo)
        OR    A
        JP    NZ,draw_title
        CALL  clear_row0
        LD    HL,s_time         ; TIME（残り 5 秒からは数字が点滅）
        CALL  put_str
tk_hd1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_HD1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(time)
        CALL  num_str
tk_hdn:
        EX    AF,AF'
        EXX
        LD    DE,-TL_HDN
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,(time)          ; 消す = 残り 5 秒から、かつ (count) のビット 3 が 1（分かれ道を作らない）
        CP    6
        SBC   A,A
        LD    B,A
        LD    A,(count)
        AND   8
        NEG
        SBC   A,A
        AND   B
        LD    HL,numbuf+1
        JR    Z,draw_hud1
        LD    HL,s_sp2
draw_hud1:
        CALL  put_str
tk_hd2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_HD2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,42              ; ステージ n/8
        LD    (tx),A
        LD    A,(stage)
        ADD   A,'1'
        LD    (s_stg),A
        LD    HL,s_stg
        CALL  put_str
tk_hd3:
        EX    AF,AF'
        EXX
        LD    DE,-TL_HD3
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,66              ; 速さ（km/h = 速さ × 1.25）。ターボ中は白黒を反転して点滅
        LD    (tx),A
        LD    A,(turbo)         ; 反転 = ターボ中、かつ (count) のビット 2 が 1
        NEG
        SBC   A,A
        LD    B,A
        LD    A,(count)
        AND   4
        NEG
        SBC   A,A
        AND   B
        LD    (tinv),A
        LD    A,(speed)
        LD    L,A
        LD    H,0
        SRL   A
        SRL   A
        LD    E,A
        LD    D,0
        ADD   HL,DE
        CALL  num_hl
tk_hdm:
        EX    AF,AF'
        EXX
        LD    DE,-TL_HDM
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    HL,numbuf
        CALL  put_str
tk_hd4:
        EX    AF,AF'
        EXX
        LD    DE,-TL_HD4
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    HL,s_km
        CALL  put_str
tk_hd5:
        EX    AF,AF'
        EXX
        LD    DE,-TL_HD5
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        XOR   A
        LD    (tinv),A
        LD    A,102             ; 得点（7 桁）
        LD    (tx),A
        CALL  score_str
        LD    HL,numbuf+1
        JP    put_str           ; 戻った所（frame）に音の点

; 0 行目を消し、字の位置を 0 行目の左端に
clear_row0:
        LD    HL,screen
        LD    BC,18*256+0
        EXX
        LD    DE,-TL_C0
        EXX
tk_c0:
        EXX
        ADD   HL,DE
        CALL  NC,snd_dueA
        EXX
        LD    (HL),C
        INC   HL
        LD    (HL),C
        INC   HL
        LD    (HL),C
        INC   HL
        LD    (HL),C
        INC   HL
        LD    (HL),C
        INC   HL
        LD    (HL),C
        INC   HL
        LD    (HL),C
        INC   HL
        LD    (HL),C
        INC   HL
        DJNZ  tk_c0
tk_c0e:
        EX    AF,AF'
        EXX
        LD    DE,-TL_C0E
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        XOR   A
        LD    (tx),A
        LD    (trow),A
        LD    (tinv),A
        RET

; タイトルの後ろで走っているとき: 0 行目に PUSH SPACE とハイスコア、1、2 行目に大きい字の名前
draw_title:
        CALL  clear_row0
        LD    A,(count)
        AND   32
        JR    Z,draw_title1
        LD    HL,s_push
        CALL  center_str
        JR    draw_title2
draw_title1:
        LD    A,42
        LD    (tx),A
        LD    HL,s_hi
        CALL  put_str
        LD    A,' '
        CALL  put_char
        LD    HL,hiscores+3
        CALL  bcd_str
        LD    HL,numbuf+1
        CALL  put_str
draw_title2:
        LD    A,1
        LD    (trow),A
        LD    HL,s_logo
        JP    center_big

; ---- 知らせ: 小さい字は 1 行目、大きい字は 1、2 行目の真ん中 ----
draw_msg:
        LD    A,(msg_t)
        OR    A
        JR    Z,tk_msg0
tk_msg:
        EX    AF,AF'
        EXX
        LD    DE,-TL_MSG
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        DEC   A
        LD    (msg_t),A
        LD    A,1
        LD    (trow),A
        LD    HL,(msg_ptr)
        LD    A,(msg_big)
        OR    A
        JP    NZ,center_big
        CALL  str_len           ; 前後に 1 字分の空白をつけて真ん中に
tk_msgl:
        EX    AF,AF'
        EXX
        LD    DE,-TL_MSGL
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        ADD   A,2
        CALL  center_x
        LD    HL,s_sp1
        CALL  put_str
tk_msg1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_MSG1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    HL,(msg_ptr)
        CALL  put_str
tk_msg2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_MSG2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    HL,s_sp1
        CALL  put_str
tk_msg3:
        EX    AF,AF'
        EXX
        LD    DE,-TL_MSG3
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        RET
tk_msg0:
        EX    AF,AF'
        EXX
        LD    DE,-TL_MSG0
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        RET

; ---- 字 ----
; HL の文字列（0 で終わる）の長さを A に。壊すもの: AF、B
str_len:
        PUSH  HL
        LD    B,0
        EXX
        LD    DE,-TL_SL
        EXX
str_len1:
tk_sl:  EXX
        ADD   HL,DE
        CALL  NC,snd_dueA
        EXX
        LD    A,(HL)
        OR    A
        JR    Z,str_len2
        INC   B
        INC   HL
        JR    str_len1
str_len2:
        LD    A,B
        POP   HL
        RET

; A 字の小さい字を真ん中に置くときの x を (tx) に。壊すもの: AF、B
center_x:
        LD    B,A               ; x = (144 - 字数 × 6) ÷ 2 = 72 - 字数 × 3
        ADD   A,A
        ADD   A,B
        LD    B,A
        LD    A,72
        SUB   B
        JR    NC,center_x1
        XOR   A
center_x1:
        LD    (tx),A
        RET

; HL の文字列を (trow) 行の真ん中に
center_str:
        CALL  str_len
tk_cs:
        EX    AF,AF'
        EXX
        LD    DE,-TL_CS
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  center_x
; HL の文字列を (tx)、(trow) から（1 字 6 ドット）。壊すもの: AF、BC、DE、HL
put_str:
        LD    A,(HL)
        OR    A
        RET   Z
tk_pstr:
        EX    AF,AF'
        EXX
        LD    DE,-TL_PSTR
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        PUSH  HL
        CALL  put_char
        POP   HL
        INC   HL
        JR    put_str

; HL = 字 A の形（5 バイト）。壊すもの: AF、DE
font_addr:
        CP    20H
        JR    C,font_addr1
        CP    60H
        JR    C,font_addr2
font_addr1:
        LD    A,' '
font_addr2:
        SUB   20H
        LD    L,A
        LD    H,0
        LD    D,H
        LD    E,L
        ADD   HL,HL
        ADD   HL,HL
        ADD   HL,DE
        LD    DE,font
        ADD   HL,DE
        RET

; DE = (trow) + r 行の (tx) の番地。壊すもの: AF、HL
text_addr:
        LD    A,(trow)
        ADD   A,A
        LD    E,A
        LD    D,0
        LD    HL,row_addr
        ADD   HL,DE
        LD    E,(HL)
        INC   HL
        LD    D,(HL)
        LD    A,(tx)
        LD    L,A
        LD    H,0
        ADD   HL,DE
        EX    DE,HL
        RET

; 字 A を (tx)、(trow) に描き、(tx) を 6 進める。白黒は (tinv) で反転。右端を越えた所は描かない。
; 壊すもの: AF、BC、DE、HL
put_char:
        CALL  font_addr
tk_chr0:
        EX    AF,AF'
        EXX
        LD    DE,-TL_CHR0
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        PUSH  HL
        CALL  text_addr
        POP   HL
tk_chr:
        EX    AF,AF'
        EXX
        LD    DE,-TL_CHR
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        EXX
        LD    DE,-TL_CCOL
        EXX
        LD    B,6
tk_ccol:
        EXX
        ADD   HL,DE
        CALL  NC,snd_dueA
        EXX
put_char1:
        LD    A,(tx)
        CP    144
        RET   NC
        INC   A
        LD    (tx),A
        LD    A,B               ; 6 列目（B = 1）は空き: マスク 0 で消す（分かれずに。点の間の長さをそろえる）
        DEC   A
        ADD   A,255             ; B ≥ 2 ならキャリー
        SBC   A,A
        AND   (HL)
        INC   HL
        LD    C,A
        LD    A,(tinv)
        XOR   C
        LD    (DE),A
        INC   DE
        DJNZ  tk_ccol
tk_cend:
        EX    AF,AF'
        EXX
        LD    DE,-TL_CEND
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        RET

; HL の文字列を大きい字（1 字 12 ドット、高さ 14）で (trow)、(trow)+1 行の真ん中に
center_big:
        CALL  str_len
tk_cb:
        EX    AF,AF'
        EXX
        LD    DE,-TL_CB
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    B,A               ; x = (144 - 字数 × 12 + 2) ÷ 2 = 73 - 字数 × 6
        ADD   A,A
        ADD   A,B
        ADD   A,A
        LD    B,A
        LD    A,73
        SUB   B
        JR    NC,center_big1
        XOR   A
center_big1:
        LD    (tx),A
put_big_str:
        LD    A,(HL)
        OR    A
        JR    Z,tk_bse
tk_bsn:
        EX    AF,AF'
        EXX
        LD    DE,-TL_BSN
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        PUSH  HL
        CALL  put_big
        POP   HL
        INC   HL
        JR    put_big_str
tk_bse:
        EX    AF,AF'
        EXX
        LD    DE,-TL_BSE
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        RET

; 大きい字 A を (tx)、(trow) に（上の行と下の行）。壊すもの: AF、BC、DE、HL
put_big:
        CALL  font_addr
        PUSH  HL
        CALL  text_addr
        POP   HL
        LD    B,6
put_big1:
tk_big:
        EX    AF,AF'
        EXX
        LD    DE,-TL_BIG
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    A,B
        DEC   A
        LD    A,0
        JR    Z,put_big2        ; 6 列目は空き
        LD    A,(HL)
        INC   HL
put_big2:
        PUSH  HL
        PUSH  BC
        LD    C,A               ; 上 = 下 4 ビットを 2 倍、下 = 上 4 ビットを 2 倍
        AND   0FH
        CALL  dbl
tk_big1:
        EX    AF,AF'
        EXX
        LD    DE,-TL_BIG1
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    B,A
        LD    A,C
        RRCA
        RRCA
        RRCA
        RRCA
        AND   0FH
        CALL  dbl
        LD    C,A
        CALL  big_col
tk_big2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_BIG2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  big_col
        POP   BC
        POP   HL
        DJNZ  put_big1
tk_bige:
        EX    AF,AF'
        EXX
        LD    DE,-TL_BIGE
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        RET

; 上 B、下 C の 1 列を DE と DE + 144 に書いて、DE と (tx) を進める
big_col:
        LD    A,(tx)
        CP    144
        RET   NC
        INC   A
        LD    (tx),A
        LD    A,B
        LD    (DE),A
        LD    HL,144
        ADD   HL,DE
        LD    (HL),C
        INC   DE
        RET

; A（0〜15）の各ビットを 2 つにした値。壊すもの: HL
dbl:    LD    HL,dbl_tab
        ADD   A,L
        LD    L,A
        JR    NC,dbl1
        INC   H
dbl1:   LD    A,(HL)
        RET

; ---- 数を字に ----
; A（0〜99）を 3 桁の字（上の 0 は空白）で numbuf に。0 で終わる
num_str:
        LD    L,A
        LD    H,0
; HL（0〜999）を 3 桁の字（上の 0 は空白）で numbuf（numbuf+0〜2）に、0 で終わる。値によらず同じ時間（音の点の間をそろえる）。壊すもの: AF、BC、DE、HL
num_hl:
        LD    B,6               ; 上の 6 ビット（0）を捨てる
num_hl1:
        ADD   HL,HL
        DJNZ  num_hl1
        LD    DE,0              ; 上のビットから 10 回: DE = DE × 2 + ビット（BCD。D = 百の位、E = 十と一の位）
        LD    B,5
        CALL  num_hl2
tk_num:
        EX    AF,AF'
        EXX
        LD    DE,-TL_NUM
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    B,5
        CALL  num_hl2
        LD    HL,numbuf
        LD    A,D               ; 百の位（0 なら空白）
        OR    A
        LD    A,' '
        JR    Z,num_hl3
        LD    A,D
        ADD   A,'0'
num_hl3:
        LD    (HL),A
        INC   HL
        LD    A,E               ; 十の位（百の位も 0 なら空白）
        RRCA
        RRCA
        RRCA
        RRCA
        AND   0FH
        LD    C,A
        OR    D
        LD    A,' '
        JR    Z,num_hl4
        LD    A,C
        ADD   A,'0'
num_hl4:
        LD    (HL),A
        INC   HL
        LD    A,E               ; 一の位
        AND   0FH
        ADD   A,'0'
        LD    (HL),A
        INC   HL
        LD    (HL),0
        RET
num_hl2:
        ADD   HL,HL
        LD    A,E
        ADC   A,A
        DAA
        LD    E,A
        LD    A,D
        ADC   A,A
        DAA
        LD    D,A
        DJNZ  num_hl2
        RET

; 得点（BCD 4 バイト）を 8 桁の字で numbuf に（0 で終わる）。score_str は score、bcd_str は HL から
score_str:
        LD    HL,score
bcd_str:
        LD    DE,numbuf
        LD    B,4
bcd_str1:
        LD    A,(HL)
        RRCA
        RRCA
        RRCA
        RRCA
        AND   0FH
        ADD   A,'0'
        LD    (DE),A
        INC   DE
        LD    A,(HL)
        AND   0FH
        ADD   A,'0'
        LD    (DE),A
        INC   DE
        INC   HL
        DJNZ  bcd_str1
        XOR   A
        LD    (DE),A
        RET

; ---- 仮想画面を液晶に送る（表示開始ライン 790Dh を見る。BUSY を待つ）。壊すもの: AF、BC、DE、HL ----
; 2 バイトごとにループの中の音の点。行の初めと終わりにも音の点。
lcd_show:
        LD    HL,screen
        LD    A,(YLINES)
        LD    D,A
        LD    E,6
lcd_show1:
tk_lrow:
        EX    AF,AF'
        EXX
        LD    DE,-TL_LROW
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        EXX
        LD    DE,-TL_LCD
        EXX
        LD    A,D
        AND   07H
        OR    0B0H              ; Bn: 段
        CALL  lcd_cmd
        XOR   A                 ; 0n: 列の下 4 ビット
        CALL  lcd_cmd
        LD    A,10H             ; 1n: 列の上 4 ビット
        CALL  lcd_cmd
        LD    B,72
tk_lcd:
        EXX
        ADD   HL,DE
        CALL  NC,snd_dueA
        EXX
lcd_show2:
        IN    A,(40H)           ; BUSY（ビット 7）が 0 になるまで待つ
        RLCA
        JR    C,lcd_show2
        LD    A,(HL)
        OUT   (41H),A
        INC   HL
lcd_show3:
        IN    A,(40H)
        RLCA
        JR    C,lcd_show3
        LD    A,(HL)
        OUT   (41H),A
        INC   HL
        DJNZ  tk_lcd
tk_lre:
        EX    AF,AF'
        EXX
        LD    DE,-TL_LRE
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        INC   D
        DEC   E
        JR    NZ,lcd_show1
tk_lrx:
        EX    AF,AF'
        EXX
        LD    DE,-TL_LRX
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        RET

lcd_cmd:
        PUSH  AF
lcd_cmd1:
        IN    A,(40H)
        RLCA
        JR    C,lcd_cmd1
        POP   AF
        OUT   (40H),A
        RET
