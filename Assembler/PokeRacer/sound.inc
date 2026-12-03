; sound.inc: ブザーの音（pokerace.asm から INCLUDE する）
;
; PC-G850 のブザーには音を作る回路がないので、ポート 18h（PORT_OUT）の OUT_BUZZER を CPU で上げ下げする。
; PC-E500 版の効果音はブザーの回路が出す 2 kHz / 4 kHz で、波の間隔が完全にそろっている。
; それに近づけるため、レース中は「次の反転まであと何ステートか」を数え、反転の時刻をそろえる:
;
;   ・描く処理のあちこちに「音の点」（tk_ で始まるラベル）を置く。点ごとに、次の点までのステート数 L
;     （ticks.inc の TL_*。エミュレータで 1 命令ずつ動かして測った平均）を持つ。
;   ・点では「次の反転まで」の残り HL' から L を引く。足りなければ（次の点までに反転の時刻が来るなら）、
;     snd_due でその時刻まで待ってから反転する（23 ステート単位で待ち、残りを 4 ステート単位で待つ）。
;     点の間隔がそろっていなくても、反転の時刻はそろう（ずれは、点の間が L からずれた分と、4 ステート
;     未満の端数だけ）。そのため、点の間は通る道によって長さが変わらないように書く（分かれ道の後に
;     点を置く、分かれずに表やマスクで計算する、両方の道の長さをそろえる）。
;   ・点の間はどこでも 1,000 ステートより短くする（4 kHz の半周期 1,125 ステートより短く）。
;
; 裏のレジスタ（レース中）: HL' = 次の反転までのステート、DE' = 点の -L、BC' = -23（待つ単位）、
; A' = ポート 18h に書く値。曲は、画面を止めて鳴らす（play_tune）。

; 音の点（どこにでも置ける。レジスタもフラグも変えない。反転しないとき 47 ステート、11 バイト）:
;   tk_xxx: EX    AF,AF'
;           EXX
;           LD    DE,-TL_XXX
;           ADD   HL,DE
;           CALL  NC,snd_due
;           EXX
;           EX    AF,AF'
; ループの中の点（DE' に -L を入れておく。A は変えないがフラグは変える。29 ステート、6 バイト）:
;   tk_xxx: EXX
;           ADD   HL,DE
;           CALL  NC,snd_dueA
;           EXX

; 反転の時刻が、この点から次の点までの間に来る: 時刻まで待って反転し、残りを次の反転までにする。
; 入るとき: A = ポート 18h の値、HL = 残り - L（あふれて負）、DE = -L、BC = -23、キャリー = 0
; 反転のビット（snd_xm1 の XOR の値）と、次の反転まで（snd_hk1 の LD の値）は、snd_update が命令の中に書く
; （メモリから読むより速い。反転は 4 kHz で 1 秒に 8,000 回ある）。
snd_due:
        SBC   HL,DE             ; HL = 残り
        JP    M,snd_due2        ; 遅れている（ふつうは来ない）: すぐ反転
snd_due1:
        ADD   HL,BC             ; 23 ステートずつ待つ
        JR    C,snd_due1
        SBC   HL,BC             ; HL = 残り r（0〜22）、キャリー = 0
        BIT   4,L               ; r の 16、8、4 の分だけ待つ（4 ステート単位）
        JR    Z,snd_df4
        LD    H,0
        LD    H,0
        LD    H,0
snd_df4:   BIT   3,L
        JR    Z,snd_df3
        NOP
        NOP
        RET   C                 ; キャリーは 0 なので戻らない（5 ステート）
snd_df3:   BIT   2,L
        JR    Z,snd_df2
        NOP
        RET   C
snd_df2:
snd_due2:
snd_xm1:
        XOR   OUT_BUZZER        ; 反転のビット（鳴らさないときは 0）
        OUT   (PORT_OUT),A
snd_hk1:
        LD    HL,0              ; 次の反転まで = 半周期 - SND_K + 12（snd_dueA との違いの分）
        ADD   HL,DE             ; - L
        RET

; テストで見る所: 次の反転まで（snd_hk2 の LD の値）と、反転のビット（snd_xm1 の XOR の値）
snd_hkv EQU   snd_hk2+1
snd_xmv EQU   snd_xm1+1

; ループの中の点から（A は表のまま。ポートの値は裏の A' にある）。
; 点の命令と、ここの EX AF,AF' と OR A の分だけ、snd_due と反転の前後の時間が違う。
; その違いは、反転の間隔を測って 12 ステートと決め、snd_hk1 に足してある（snd_hk_set）。
snd_dueA:
        EX    AF,AF'
        OR    A                 ; キャリー = 0
        SBC   HL,DE
        JP    M,snd_dueA2
snd_dueA1:
        ADD   HL,BC
        JR    C,snd_dueA1
        SBC   HL,BC             ; HL = 残り r（0〜22）、キャリー = 0
        BIT   4,L               ; r の 16、8、4 の分だけ待つ（4 ステート単位）
        JR    Z,snd_af4
        LD    H,0
        LD    H,0
        LD    H,0
snd_af4:   BIT   3,L
        JR    Z,snd_af3
        NOP
        NOP
        RET   C                 ; キャリーは 0 なので戻らない（5 ステート）
snd_af3:   BIT   2,L
        JR    Z,snd_af2
        NOP
        RET   C
snd_af2:
snd_dueA2:
snd_xm2:
        XOR   OUT_BUZZER
        OUT   (PORT_OUT),A
snd_hk2:
        LD    HL,0              ; 半周期 - SND_K
        ADD   HL,DE
        EX    AF,AF'
        RET

; DE = step（0 なら鳴らさない）、B = 最初のかたまりの回数（0 で 256）、C = かたまりの数（あとは 256 回ずつ）。
; 曲と短い音に使う。1 回 49 ステート（反転するときもしないときも同じ。違うと高い音ほど低くなる）で、
; 周波数 = 8,000,000 ÷ 49 × step ÷ 65,536 ÷ 2（8 MHz のとき。かたまりの変わり目の 11 ステートは
; make_data.py の SNDRUN_T で数える）。線は、終わったときのまま（上げたままのこともある）。
; 壊すもの: AF、BC、HL
snd_run:
        IN    A,(PORT_OUT)
        LD    HL,(snd_acc)
snd_run1:
        ADD   HL,DE             ; 11
        JR    NC,snd_run3       ; 7（反転する）、12（しない）
        XOR   OUT_BUZZER        ; 7
        OUT   (PORT_OUT),A      ; 11
snd_run2:
        DJNZ  snd_run1          ; 13（合わせて 49）
        DEC   C
        JR    NZ,snd_run1
        LD    (snd_acc),HL
        RET
snd_run3:                       ; 反転しない: 11 + 12 + 4 + 4 + 5 + 13 = 49
        NOP
        NOP
        RET   C                 ; キャリーは 0 なので戻らない（5 ステート）
        DJNZ  snd_run1
        DEC   C
        JR    NZ,snd_run1
        LD    (snd_acc),HL
        RET

; ---- レース中: コマの初めに 1 回。このコマの音を決める ----
; 効果音の列は「DB 音, コマ数」のくり返しで、コマ数 0 で終わり。音は PC-E500 版と同じ種類:
; 0 = 休み、SFX_2K = 2 kHz、SFX_4K = 4 kHz、SFX_Z = ざらざら（毎コマ乱数の高さ）。
; 効果音がないときはエンジンの音。タイトルの後ろで走るときは鳴らさない。
; 壊すもの: AF、BC、DE、HL
snd_update:
        LD    A,(demo)
        OR    A
        JR    NZ,snd_rest
        LD    A,(sfx_n)         ; いまの音の残り
        OR    A
        JR    NZ,snd_up2
        LD    HL,(sfx_ptr)      ; 次の音
        LD    A,H
        OR    L
        JR    Z,snd_eng
        INC   HL
        LD    A,(HL)            ; コマ数
        OR    A
        JR    Z,snd_up1
        LD    (sfx_n),A
        DEC   HL
        LD    A,(HL)
        LD    (sfx_code),A
        INC   HL
        INC   HL
        LD    (sfx_ptr),HL
        JR    snd_up2
snd_up1:                        ; 効果音の終わり
        LD    HL,0
        LD    (sfx_ptr),HL
        JR    snd_eng
snd_up2:
tk_su2:
        EX    AF,AF'
        EXX
        LD    DE,-TL_SU2
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        LD    HL,sfx_n
        DEC   (HL)
        LD    A,(sfx_code)
        OR    A
        JR    Z,snd_rest
        LD    HL,PAD_2K
        LD    DE,HALF_2K
        DEC   A
        JR    Z,snd_up4
        LD    HL,PAD_4K
        LD    DE,HALF_4K
        DEC   A
        JR    NZ,snd_up5
snd_up4:
        LD    (snd_pad),HL
        EX    DE,HL
        JR    snd_half
snd_up5:
        CALL  random_t          ; ざらざら: PC-E500 版と同じく、高さ 96〜255 を毎コマ乱数で
        OR    60H
        JR    snd_pitch

; 鳴らさない: 反転のビットを 0 にし、反転をまれにする。壊すもの: AF、HL
snd_rest:
        LD    HL,FRAME_PAD
        LD    (snd_pad),HL
        XOR   A
        LD    HL,60000
        JR    snd_hk_set

; エンジンの音: PC-E500 版の式（高さ = 30 + 速さ / 2、ターボ中は + 50、道の外では + 乱数（0〜31））の
; 3/4 の高さ（4 度低い）。半周期は 16 ビットなので、27 より下は 27（約 63 Hz）にする
snd_eng:
tk_sue:
        EX    AF,AF'
        EXX
        LD    DE,-TL_SUE
        ADD   HL,DE
        CALL  NC,snd_due
        EXX
        EX    AF,AF'
        CALL  random_t          ; 道の外なら乱数（分かれ道を作らず、乱数はいつも引く）
        AND   31
        LD    E,A
        LD    A,(offroad)
        NEG
        SBC   A,A
        AND   E
        LD    E,A
        LD    A,(speed)
        SRL   A
        ADD   A,30
        ADD   A,E
        LD    E,A
        LD    A,(turbo)
        OR    A
        LD    A,E
        JR    Z,snd_eng2
        ADD   A,50
snd_eng2:
        LD    E,A               ; 高さ - 高さ ÷ 4
        SRL   E
        SRL   E
        SUB   E
        SUB   27                ; 27 より下は 27（分かれ道を作らない）
        LD    E,A
        SBC   A,A
        CPL
        AND   E
        ADD   A,27
; A = PC-E500 版の高さ（約 2.33 Hz × 高さ）→ 半周期 = 1,716,738 ÷ 高さ（ステート、8 MHz のとき）
; 表で引く（割り算は時間が値で変わるので使わない）。高さは 27 以上（エンジンは 27〜178、ざらざらは 96〜255）
snd_pitch:
        LD    C,A
        SUB   27
        LD    L,A
        LD    H,0
        ADD   HL,HL
        LD    DE,half_tab
        ADD   HL,DE
        LD    A,(HL)
        INC   HL
        LD    H,(HL)
        LD    L,A
        LD    A,C
; HL = 半周期（ステート）。A = 高さのときは、コマの終わりの待ちを高さ ÷ 2 だけ減らす
; （反転が多いほど 1 コマが長くなるので、その分）
snd_half_eng:
        SRL   A
        CPL
        LD    E,A
        LD    D,0FFH            ; DE = -(高さ ÷ 2) - 1
        PUSH  HL
        LD    HL,FRAME_PAD+1
        ADD   HL,DE
        LD    (snd_pad),HL
        POP   HL
snd_half:
        LD    DE,-SND_K
        ADD   HL,DE
        LD    A,OUT_BUZZER
; HL = 次の反転まで（ループの中の点から）、A = 反転のビット
snd_hk_set:
        LD    (snd_xm1+1),A
        LD    (snd_xm2+1),A
        LD    (snd_hk2+1),HL
        LD    DE,12
        ADD   HL,DE
        LD    (snd_hk1+1),HL
        RET

; random（random.inc）と同じ乱数を、いつも同じ時間で返す（ビットごとの分かれ道をなくし、音の点の間の
; 長さをそろえる）。壊すもの: AF、B
random_t:
        PUSH  HL
        LD    HL,(random_seed)
        LD    B,8
random_t1:
        SRL   H
        RR    L
        SBC   A,A               ; 出たビットが 1 なら H を B4h で反転
        AND   0B4H
        XOR   H
        LD    H,A
        DJNZ  random_t1
        LD    (random_seed),HL
        LD    A,L
        POP   HL
        RET

; 裏のレジスタを音の初めの状態にする（HL' = 0、BC' = -23、A' = ポート 18h の値）。壊すもの: なし
snd_regs:
        EX    AF,AF'
        IN    A,(PORT_OUT)
        EX    AF,AF'
        EXX
        LD    HL,0
        LD    BC,-23
        EXX
        RET

; コマの終わりの待ち（FRAME_PAD 回のループ）の間も同じように鳴らす。線は上げ下げの途中のまま次のコマへ続ける
snd_wait:
        LD    BC,(snd_pad)
        EXX
        LD    DE,-TL_WAIT
        EXX
tk_wait:
        EXX
        ADD   HL,DE
        CALL  NC,snd_dueA
        EXX
        DEC   BC
        LD    A,B
        OR    C
        JR    NZ,tk_wait
        RET

; レースの外では鳴らさない（字や絵を描くときの音の点も鳴らさない）。壊すもの: AF、HL
snd_quiet:
        CALL  sound_off
        CALL  snd_rest
        JR    snd_regs

; 効果音を鳴らし始める（HL = 列）。前の効果音は止める。壊すもの: AF
sfx:    LD    (sfx_ptr),HL
        XOR   A
        LD    (sfx_n),A
        RET

; ---- 曲: HL = 曲（DW 高さ, DB 長さ …、長さ 0 で終わり）。画面を止めて鳴らす ----
; BREAK は 1 単位（約 8.2 ミリ秒）ごとに見て、押されていたら quit へ行く（短く押しても止まる）。
; tune_key = 1 なら、1 音ごとに SPACE も見て、押されていたら止めて Z = 0 で戻る。
; 壊すもの: AF、BC、DE、HL
play_tune:
        LD    E,(HL)
        INC   HL
        LD    D,(HL)
        INC   HL
        LD    A,(HL)
        INC   HL
        OR    A
        JR    Z,play_tune9
        PUSH  HL
play_tune1:
        PUSH  AF
        LD    BC,57*256+6       ; 57 + 5 × 256 = 1,337 回 = 約 8.2 ミリ秒（make_data.py の UNIT）
        CALL  snd_run
        IN    A,(1FH)           ; BREAK（80h）。11 + 7 + 10 = 28 ステート（make_data.py の UNIT_STATES に入れてある）
        AND   80H
        JP    NZ,quit
        POP   AF
        DEC   A
        JR    NZ,play_tune1
        LD    A,(tune_key)
        OR    A
        JR    Z,play_tune2
        LD    A,08H             ; 行 3 の SPACE（20h）
        CALL  pad_row
        AND   20H
        JR    Z,play_tune2
        POP   HL
        CALL  sound_off
        OR    1                 ; Z = 0
        RET
play_tune2:
        POP   HL
        JR    play_tune
play_tune9:
        CALL  sound_off
        XOR   A                 ; Z = 1
        RET

; 短い音（字や車を選んだとき）。約 16 ミリ秒（2,672 回 = 112 + 256 × 10）、約 1.9 kHz。壊すもの: AF、BC、DE、HL
blip:   LD    DE,1533
        LD    BC,112*256+11
        CALL  snd_run
        JP    sound_off

; もっと短い音（集計で数えるとき）。PC-E500 版の録音に合わせて約 2.3 kHz、約 8.4 ミリ秒
; （step 1,863、1,370 回 = 90 + 256 × 5）。壊すもの: AF、BC、DE、HL
snd_tick:
        LD    DE,1863
        LD    BC,90*256+6
        CALL  snd_run
        JP    sound_off

; 半周期（ステート）= 1,716,738 ÷ 高さ（高さ 27〜255。8 MHz のとき）
half_tab:
        DW    63583,61312,59197
        DW    57224,55378,53648,52022,50492,49049,47687,46398
        DW    45177,44018,42918,41871,40874,39924,39016,38149
        DW    37320,36526,35765,35035,34334,33661,33014,32391
        DW    31791,31213,30656,30118,29598,29097,28612,28143
        DW    27689,27249,26824,26411,26011,25622,25246,24880
        DW    24524,24179,23843,23516,23199,22889,22588,22295
        DW    22009,21730,21459,21194,20935,20683,20437,20196
        DW    19962,19732,19508,19289,19074,18865,18660,18459
        DW    18263,18070,17882,17698,17517,17340,17167,16997
        DW    16830,16667,16507,16349,16195,16044,15895,15749
        DW    15606,15466,15328,15192,15059,14928,14799,14672
        DW    14548,14426,14306,14187,14071,13957,13844,13733
        DW    13624,13517,13412,13308,13205,13104,13005,12907
        DW    12811,12716,12623,12530,12440,12350,12262,12175
        DW    12089,12005,11921,11839,11758,11678,11599,11521
        DW    11444,11369,11294,11220,11147,11075,11004,10934
        DW    10865,10797,10729,10662,10597,10532,10467,10404
        DW    10341,10279,10218,10158,10098,10039,9981,9923
        DW    9866,9809,9754,9699,9644,9590,9537,9484
        DW    9432,9381,9330,9279,9229,9180,9131,9083
        DW    9035,8988,8941,8895,8849,8803,8758,8714
        DW    8670,8626,8583,8540,8498,8456,8415,8374
        DW    8333,8293,8253,8214,8174,8136,8097,8059
        DW    8022,7984,7947,7911,7874,7838,7803,7768
        DW    7733,7698,7664,7629,7596,7562,7529,7496
        DW    7464,7431,7399,7367,7336,7305,7274,7243
        DW    7213,7183,7153,7123,7093,7064,7035,7007
        DW    6978,6950,6922,6894,6866,6839,6812,6785
        DW    6758,6732
