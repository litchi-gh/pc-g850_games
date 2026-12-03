; screens.inc: タイトル、ランキング、車の選択、ステージの紹介、集計、GAME OVER、エンディング、名前の入力
; （pokerace.asm から INCLUDE する）。どの画面でも BREAK で quit へ行く。

; ---- タイトル: 自動で走る様子の上に名前。しばらくするとランキング。SPACE で戻る ----
; はじめに 1 コマだけ描いて止め、曲を鳴らす（キーを押すと曲は止まる）。
title_screen:
        LD    A,1
        LD    (demo),A
        CALL  game_keys_up
        LD    A,(demo_st)
        LD    (stage),A
        LD    HL,2              ; 1 コマ描いたら戻る
        LD    (demo_t),HL
        CALL  race
        LD    A,(demo_hit)
        OR    A
        JR    NZ,title_screen2
        LD    A,1
        LD    (tune_key),A
        LD    HL,m_title
        CALL  play_tune
        XOR   A
        LD    (tune_key),A
title_screen1:
        LD    A,(demo_st)
        LD    (stage),A
        LD    HL,DEMO_LEN
        LD    (demo_t),HL
        CALL  race
        LD    A,(demo_hit)
        OR    A
        JR    NZ,title_screen2
        LD    HL,demo_st        ; 次は別のステージを走る
        LD    A,(HL)
        INC   A
        AND   7
        LD    (HL),A
        CALL  ranking
        JR    Z,title_screen1
title_screen2:
        XOR   A
        LD    (demo),A
        LD    A,R               ; 乱数の種を、SPACE を押した時で変える
        LD    HL,random_seed
        XOR   (HL)
        LD    (HL),A
        INC   HL
        LD    A,(count)
        XOR   (HL)
        LD    (HL),A
        LD    HL,(random_seed)
        LD    A,H
        OR    L
        RET   NZ
        LD    HL,0ACE1H
        LD    (random_seed),HL
        RET

; ---- ランキング（約 3 秒）。SPACE が押されたら Z = 0 ----
ranking:
        CALL  cls
        LD    HL,s_best
        CALL  center_str
        LD    HL,hiscores
        LD    C,'1'
ranking1:
        LD    A,C               ; 行 = 順位 + 1
        SUB   '1'-2
        LD    (trow),A
        LD    A,33              ; 「1 POK 0003000」の 13 字
        LD    (tx),A
        PUSH  HL
        PUSH  BC
        LD    A,C
        CALL  put_char
        LD    A,' '
        CALL  put_char
        POP   BC
        POP   HL
        LD    B,3
ranking2:
        PUSH  BC
        PUSH  HL
        LD    A,(HL)
        CALL  put_char
        POP   HL
        POP   BC
        INC   HL
        DJNZ  ranking2
        PUSH  BC
        PUSH  HL
        LD    A,' '
        CALL  put_char
        POP   HL
        PUSH  HL
        CALL  bcd_str
        LD    HL,numbuf+1
        CALL  put_str
        POP   HL
        POP   BC
        INC   HL
        INC   HL
        INC   HL
        INC   HL
        INC   C
        LD    A,C
        CP    '1'+RANKS
        JR    C,ranking1
        CALL  lcd_show
        LD    B,93
        JP    wait_key

; ---- 車を選ぶ: ◀ ▶ で選び、SPACE で決める ----
select_car:
        CALL  load_car
        CALL  cls
        LD    HL,s_select
        CALL  center_str
        LD    A,1               ; 1 行目: 車の性格
        LD    (trow),A
        LD    HL,car_descs
        CALL  car_str
        CALL  center_str
        LD    A,2               ; 2、3 行目: 大きい車と矢印
        LD    (trow),A
        LD    A,26
        LD    (tx),A
        LD    A,'<'
        CALL  put_big
        LD    A,108
        LD    (tx),A
        LD    A,'>'
        CALL  put_big
        LD    A,56
        LD    (tx),A
        CALL  text_addr
        LD    HL,(c_spr)
        INC   HL                ; 絵のバイト
        LD    B,16
select_car1:
        PUSH  BC
        LD    A,(HL)
        INC   HL
        INC   HL
        PUSH  HL
        LD    C,A
        AND   0FH
        CALL  dbl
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
        CALL  big_col
        POP   HL
        POP   BC
        DJNZ  select_car1
        LD    A,4               ; 4 行目: 名前
        LD    (trow),A
        LD    HL,car_names
        CALL  car_str
        CALL  center_str
        LD    A,5               ; 5 行目: 速さ、加速、グリップの棒
        LD    (trow),A
        XOR   A
        LD    (tx),A
        LD    HL,s_bars
        CALL  put_str
        LD    A,18
        LD    HL,c_bars
        CALL  draw_bar
        LD    A,66
        LD    HL,c_bars+1
        CALL  draw_bar
        LD    A,114
        LD    HL,c_bars+2
        CALL  draw_bar
        CALL  lcd_show
select_car2:
        CALL  frame_delay
        CALL  pad_game
        LD    A,(pad_now)
        BIT   7,A
        JP    NZ,quit
        LD    A,(pad_new)
        LD    C,A
        AND   PAD_SPACE
        RET   NZ
        LD    HL,car
        BIT   0,C               ; ◀
        JR    Z,select_car3
        LD    A,(HL)
        DEC   A
        JP    P,select_car4
        LD    A,2
        JR    select_car4
select_car3:
        BIT   1,C               ; ▶
        JR    Z,select_car2
        LD    A,(HL)
        INC   A
        CP    3
        JR    C,select_car4
        XOR   A
select_car4:
        LD    (HL),A
        CALL  blip
        JP    select_car

; HL = 表（DW × 3）の、いまの車の文字列
car_str:
        LD    A,(car)
        ADD   A,A
        LD    E,A
        LD    D,0
        ADD   HL,DE
        LD    A,(HL)
        INC   HL
        LD    H,(HL)
        LD    L,A
        RET

; (tx) = A から、(HL) 個（1〜5）の四角を詰め、残りを空きにして 5 つ並べる
draw_bar:
        LD    (tx),A
        LD    C,(HL)
        CALL  text_addr
        LD    B,5
draw_bar1:
        LD    HL,box_h
        LD    A,C
        OR    A
        JR    Z,draw_bar2
        DEC   C
        LD    HL,box_f
draw_bar2:
        PUSH  BC
        LD    BC,4
        LDIR
        INC   DE
        POP   BC
        DJNZ  draw_bar1
        RET
box_f:  DB    3EH,3EH,3EH,3EH
box_h:  DB    3EH,22H,22H,3EH

; ---- ステージの紹介 ----
stage_intro:
        CALL  load_stage
        CALL  cls
        LD    HL,s_stage        ; 「STAGE n」を numbuf に作る
        LD    DE,numbuf
        LD    BC,6
        LDIR
        LD    A,(stage)
        ADD   A,'1'
        LD    (DE),A
        INC   DE
        XOR   A
        LD    (DE),A
        LD    A,1
        LD    (trow),A
        LD    HL,numbuf
        CALL  center_big
        LD    A,4
        LD    (trow),A
        LD    HL,(st_name)
        CALL  center_str
        LD    A,5
        LD    (trow),A
        LD    HL,(st_sub)
        CALL  center_str
        CALL  lcd_show
        LD    HL,m_start
        CALL  play_tune
        LD    B,22
        JP    wait_key

; ---- ステージの集計（PC-E500 版と同じ）: 曲の後、残り時間を 1 秒ずつ 100 点に、追い越した車を
; 1 台ずつ 200 点に換えて数える。1 つ数えるたびに短い音（約 57 ミリ秒ごと）。数えるのは飛ばせない
stage_clear:
        CALL  cls
        LD    HL,s_clear
        CALL  center_big
        CALL  draw_tally
        LD    HL,m_clear
        CALL  play_tune
stage_clear1:                   ; 残り時間
        LD    HL,time
        LD    DE,0100H
        CALL  tally_step
        JR    NZ,stage_clear1
stage_clear2:                   ; 追い越した車
        LD    HL,passes
        LD    DE,0200H
        CALL  tally_step
        JR    NZ,stage_clear2
        LD    B,90              ; 約 3 秒
        JP    wait_key

; (HL) が 0 なら Z = 1 で戻る。そうでなければ 1 減らし、得点に DE（BCD）を足して描き直し、
; 短い音を鳴らして待つ（Z = 0）
tally_step:
        LD    A,(HL)
        OR    A
        RET   Z
        DEC   (HL)
        CALL  add_score
        CALL  draw_tally
        CALL  snd_tick
        LD    BC,TALLY_W
tally_step1:
        DEC   BC
        LD    A,B
        OR    C
        JR    NZ,tally_step1
        INC   A                 ; Z = 0
        RET

; 集計の 2、3 行（残り時間、追い越した車）と、5 行目の得点を描いて送る
draw_tally:
        LD    A,2
        LD    HL,s_left
        LD    BC,(time)
        LD    DE,s_x100
        CALL  bonus_line
        LD    A,3
        LD    HL,s_pass
        LD    BC,(passes)
        LD    DE,s_x200
        CALL  bonus_line
        CALL  score_line
        JP    lcd_show

; A 行に「HL の文字 C の数 DE の文字」（17 字）
bonus_line:
        LD    (trow),A
        LD    A,21
        LD    (tx),A
        PUSH  DE
        PUSH  BC
        CALL  put_str
        LD    A,' '
        CALL  put_char
        POP   BC
        LD    A,C
        CALL  num_str
        LD    HL,numbuf+1
        CALL  put_str
        POP   HL
        JP    put_str

; 5 行目の真ん中に「SCORE 0001234」
score_line:
        LD    A,5
        LD    (trow),A
        LD    A,33
        LD    (tx),A
        LD    HL,s_score
        CALL  put_str
        LD    A,' '
        CALL  put_char
        CALL  score_str
        LD    HL,numbuf+1
        JP    put_str

; ---- GAME OVER ----
over_screen:
        CALL  cls
        LD    A,1
        LD    (trow),A
        LD    HL,s_game
        CALL  center_big
        LD    A,3
        LD    (trow),A
        LD    HL,s_over
        CALL  center_big
        CALL  score_line
        CALL  lcd_show
        LD    HL,m_over
        CALL  play_tune
        LD    B,105
        JP    wait_key

; ---- エンディング ----
ending:
        CALL  cls
        LD    HL,s_congra
        CALL  center_str
        LD    A,1
        LD    (trow),A
        LD    HL,s_goal
        CALL  center_big
        LD    A,3
        LD    (trow),A
        LD    HL,s_allclr
        CALL  center_str
        CALL  score_line
        CALL  lcd_show
        LD    HL,m_ending
        CALL  play_tune
        LD    B,0               ; 約 8 秒
        CALL  wait_key
        RET   NZ
        LD    B,0
        JP    wait_key

; ---- 名前の入力: 4 位までに入ったら、名前 3 字を入れる。最後にランキングを出す ----
enter_name:
        LD    C,0               ; 何位か（得点が上回った最初の人）
enter_name1:
        LD    A,C               ; HL = その人の得点（hiscores + 7 × C + 3）
        LD    B,A
        ADD   A,A
        ADD   A,A
        ADD   A,A
        SUB   B
        ADD   A,3
        LD    E,A
        LD    D,0
        LD    HL,hiscores
        ADD   HL,DE
        LD    DE,score
        LD    B,4
enter_name2:
        LD    A,(DE)
        CP    (HL)
        JR    C,enter_name3     ; 下回った
        JR    NZ,enter_name5    ; 上回った
        INC   DE
        INC   HL
        DJNZ  enter_name2
enter_name3:                    ; 同じか下回った: 次の人へ
        INC   C
        LD    A,C
        CP    RANKS
        JR    C,enter_name1
        JP    ranking_wait      ; 入らなかった
enter_name5:
        LD    A,C
        LD    (nm_rank),A
        ; 下の人を 1 つずつ下げる（最後の人は消える）
        LD    A,RANKS-1
        SUB   C
        JR    Z,enter_name6
        LD    B,A               ; 動かすバイト数 = 7 × (RANKS - 1 - 順位)
        ADD   A,A
        ADD   A,A
        ADD   A,A
        SUB   B
        LD    C,A
        LD    B,0
        LD    HL,hiscores+7*(RANKS-1)-1
        LD    DE,hiscores+7*RANKS-1
        LDDR
enter_name6:
        LD    A,'A'
        LD    (nm_chr),A
        LD    (nm_chr+1),A
        LD    (nm_chr+2),A
        XOR   A
        LD    (nm_pos),A
        LD    (sel),A
        LD    (nm_blink),A
        INC   A
        LD    (nm_tune),A
enter_name7:
        CALL  cls
        LD    HL,s_record
        CALL  center_str
        LD    A,1
        LD    (trow),A
        LD    HL,s_name
        CALL  center_str
        LD    A,3               ; 名前（大きい字）
        LD    (trow),A
        LD    A,55
        LD    (tx),A
        LD    HL,nm_chr
        LD    BC,3*256+0        ; B = 字数、C = 何字目
enter_name8:
        PUSH  BC
        PUSH  HL
        LD    A,(nm_pos)        ; いまの字は点滅（8 コマ出して 8 コマ消す）
        CP    C
        LD    A,(HL)
        JR    NZ,enter_name8a
        LD    E,A
        LD    A,(nm_blink)
        AND   8
        LD    A,E
        JR    Z,enter_name8a
        LD    A,' '
enter_name8a:
        CALL  put_big
        POP   HL
        POP   BC
        INC   HL
        INC   C
        DJNZ  enter_name8
        LD    A,5               ; いまの字の下に線
        LD    (trow),A
        LD    A,(nm_pos)
        LD    B,A
        ADD   A,A
        ADD   A,B
        ADD   A,A
        ADD   A,A               ; × 12
        ADD   A,55
        LD    (tx),A
        LD    A,'-'
        CALL  put_char
        LD    A,'-'
        CALL  put_char
        CALL  lcd_show
        LD    HL,nm_tune        ; はじめに 1 回だけ曲
        LD    A,(HL)
        OR    A
        JR    Z,enter_name9
        LD    (HL),0
        LD    HL,m_hiscore
        CALL  play_tune
enter_name9:
        CALL  frame_delay
        CALL  pad_game
        LD    A,(pad_now)
        BIT   7,A
        JP    NZ,quit
        LD    A,(pad_new)
        LD    C,A
        AND   PAD_SPACE
        JR    NZ,enter_name11
        LD    A,C               ; ◀ ▼ で前の字、▶ ▲ で次の字（PC-E500 版と同じ）
        AND   PAD_LEFT+PAD_DOWN
        LD    A,(sel)
        JR    Z,enter_name10
        DEC   A
        JP    P,enter_name10a
        LD    A,NM_SET_N-1
        JR    enter_name10a
enter_name10:
        LD    B,A
        LD    A,C
        AND   PAD_RIGHT+PAD_UP
        LD    A,B
        JR    Z,enter_name_bl
        INC   A
        CP    NM_SET_N
        JR    C,enter_name10a
        XOR   A
enter_name10a:
        LD    (sel),A
        LD    E,A
        LD    D,0
        LD    HL,nm_set
        ADD   HL,DE
        LD    B,(HL)
        CALL  nm_cur
        LD    (HL),B
        CALL  blip
enter_name_sh:                  ; 変えた字はすぐ見せる
        XOR   A
        LD    (nm_blink),A
        JP    enter_name7
enter_name_bl:                  ; 何も押されていない: 点滅を進め、8 コマごとに描き直す
        LD    HL,nm_blink
        INC   (HL)
        LD    A,(HL)
        AND   7
        JR    NZ,enter_name9
        JP    enter_name7
enter_name11:                   ; SPACE: 次の字へ
        CALL  blip
        LD    HL,nm_pos
        INC   (HL)
        LD    A,(HL)
        CP    3
        JR    NC,enter_name12
        CALL  nm_cur            ; 次の字の選びを、いまの字に合わせる
        LD    A,(HL)
        LD    HL,nm_set
        LD    BC,NM_SET_N
        CPIR
        LD    A,NM_SET_N-1
        SUB   C
        LD    (sel),A
        JR    enter_name_sh
enter_name12:
        LD    A,(nm_rank)       ; 名前と得点を書く
        LD    B,A
        ADD   A,A
        ADD   A,A
        ADD   A,A
        SUB   B
        LD    E,A
        LD    D,0
        LD    HL,hiscores
        ADD   HL,DE
        EX    DE,HL
        LD    HL,nm_chr
        LD    BC,3
        LDIR
        LD    HL,score
        LD    BC,4
        LDIR
ranking_wait:
        CALL  ranking
        RET

; HL = いまの字（nm_chr + nm_pos）
nm_cur: LD    A,(nm_pos)
        LD    E,A
        LD    D,0
        LD    HL,nm_chr
        ADD   HL,DE
        RET

nm_set: DB    "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 .-!"      ; PC-E500 版と同じ字と順
NM_SET_N EQU  40

; ---- 共通 ----
; 仮想画面を消し、字の位置を左上に
cls:    CALL  snd_quiet         ; レースの音を止める
        LD    HL,screen
        LD    DE,screen+1
        LD    BC,863
        LD    (HL),0
        LDIR
        XOR   A
        LD    (tinv),A
        LD    (tx),A
        LD    (trow),A
        RET

; B コマ待つ。SPACE が押されたら Z = 0 で戻る。BREAK は quit へ
wait_key:
        PUSH  BC
        CALL  pad_game
        POP   BC
        LD    A,(pad_now)
        BIT   7,A
        JP    NZ,quit
        LD    A,(pad_new)
        AND   PAD_SPACE
        RET   NZ
        PUSH  BC
        CALL  frame_delay
        POP   BC
        DJNZ  wait_key
        XOR   A
        RET

; 1 コマぶん（約 32 ミリ秒、8 MHz で 9,750 × 26 ステート + キーを読む分）待つ。壊すもの: AF、BC
frame_delay:
        LD    BC,9750
frame_delay1:
        DEC   BC
        LD    A,B
        OR    C
        JR    NZ,frame_delay1
        RET
