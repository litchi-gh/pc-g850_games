; ポケレーサー（PC-G850 版）: 後ろから見たレースゲーム（疑似 3D）。8 ステージ、車 3 台、アイテム、ハイスコア
; PC-E500 版ポケレーサーを移した。画面が 144 × 48 なので、コースの図と計器の絵はやめ、
; 0 行目に字の計器、1 行目に空（と知らせ）、2〜5 行目に道（32 ライン）を描く。音は 11 ピン（ブザー）に出る。
; アクセルは自動。▼ か SPACE でブレーキ、◀ ▶（4 6）でハンドル。BREAK（ON）で BASIC へ戻る。
;
; ファイル:
;   pokerace.asm   流れ、表、変数（このファイル）
;   race.inc       走る処理: キー、車の性能、進む、ほかの車、アイテム、チェックポイント、ゴール、得点
;   draw.inc       描く: 空、道、道ばたの物、ゲート、車、アイテム、自分の車、計器、字、液晶へ送る
;   screens.inc    タイトル、ランキング、車の選択、ステージの紹介、集計、GAME OVER、エンディング、名前
;   data.inc       make_data.py が作る: 字、車、アイテム、空、道の表、文字列
;   tracks.inc     コース（PC-E500 版と同じ）
;   sound.inc      音: レース中のエンジンと効果音、曲
;
; 1 コマの時間: 8 MHz で平均約 284,000 ステート（約 35.5 ミリ秒、1 秒に約 28 コマ。ステージにより 278,000〜296,000）。
; コマの終わりに snd_wait で少し待つ（エンジンの音が高いほど反転が多いので、その分だけ待ちを減らす）。
; 動きは PC-E500 版のタイマ 2.1875 回分、時間はタイマ 2 回分として計算する（race.inc の初め）。音はコマの初めから終わりまで鳴らし続ける（描く処理のあちこちに置いた音の点。sound.inc）。
        INCLUDE "g850.inc"
        INCLUDE "hardware.inc"
        INCLUDE "ticks.inc"         ; 音の点の間のステート数（tick_cal.py が作る）
        ORG   0100H

; ---- 決まった数（横の位置は道の端が ±EDGE。奥行きは PC-E500 版と同じ） ----
EDGE    EQU   512               ; 道の端（横の位置）
WALL    EQU   736               ; これより外へは出ない
LANE    EQU   320               ; 車線（-LANE、0、LANE）
OFFSPD  EQU   64                ; 道の外での最高速度（× 1.25 が km/h）
CARS    EQU   2                 ; ほかの車の数
NITEMS  EQU   2                 ; 道に出るアイテムの数
HITZ    EQU   480               ; これより近い車、アイテムと当たる（奥行き）
HITX    EQU   133               ; 横がこれより近い車と当たる
ITEMX   EQU   147               ; 横がこれより近いアイテムを取る
FAR     EQU   7000              ; これより遠くへ行った車は出し直す
ZOBJ    EQU   2976              ; これより遠い道ばたの物は描かない（ライン 4）
TPS     EQU   56                ; 1 秒のタイマの回数（1 コマに 2 回進める。1 秒 = 28 コマ）
TURBO_T EQU   172               ; ターボの長さ（タイマの回数、約 3 秒）
TURBO_V EQU   40                ; ターボで上がる最高速度
CRASH_T EQU   41                ; 当たった後、加速しないコマ数
STAGES  EQU   8
RANKS   EQU   4                 ; ハイスコアの数
FRAME_PAD EQU 130               ; 1 コマの終わりに待つ回数（音を鳴らしながら。1 回 55 ステート）。高さ ÷ 2 を引くので 129 以上
; 音（sound.inc）: 半周期のステート数（実機の 8 MHz のとき）。SND_K は反転した後の処理の分（録音で合わせる）
HALF_2K EQU   2000              ; 2 kHz
HALF_4K EQU   1000              ; 4 kHz
SND_K   EQU   184
PAD_2K  EQU   1                 ; 2 kHz、4 kHz を鳴らすコマの終わりに待つ回数（反転にかかる分を引いた）
PAD_4K  EQU   1
TALLY_W EQU   9750              ; 集計で 1 つ数えた後に待つ回数（26 ステート。8 MHz で 1 つ約 57 ミリ秒になるように録音で合わせる）
SPR_T0  EQU   235               ; 絵の 1 列のステート数（ずらさないとき）。tick_cal.py で確かめる
SPR_T1  EQU   265               ; ずらすとき（+ 43 × ずらす量）
SPR_T2  EQU   81                ; 下の行にもかかるときに足す分
DEMO_LEN EQU  366               ; タイトルの後ろで走るコマ数

; 道ばたの物の種類
OB_PINE EQU   0
OB_PALM EQU   1
OB_CACT EQU   2
OB_BLDG EQU   3
OB_LAMP EQU   4
OB_POST EQU   5
OB_ROCK EQU   6

; 走りの様子（race_state）
RS_RUN  EQU   0
RS_GOAL EQU   1
RS_OVER EQU   2

START:  JP    main

; コースと効果音の表は、番地が動かないように先頭に置く（テストが track0 と sfx_* の番地を使う）
        INCLUDE "tracks.inc"
; 効果音の列（DB 音, コマ数 …、コマ数 0 で終わり。音の決まりは sound.inc の snd_update）。
; PC-E500 版と同じ音とコマ数（あちらの 1 コマ 48 ミリ秒を、こちらの 1 コマに直した）。
; 2 kHz、4 kHz を鳴らすコマは反転が多く長い（8 MHz で約 38 ミリ秒、約 48 ミリ秒）ので、録音で長さを合わせた。
SFX_2K  EQU   1                 ; 2 kHz（PC-E500 のブザーの 2 kHz）
SFX_4K  EQU   2                 ; 4 kHz
SFX_Z   EQU   255               ; ざらざら
sfx_count: DB SFX_2K,5,0,0
sfx_go:    DB SFX_4K,13,0,0
sfx_check: DB SFX_4K,4,0,2,SFX_4K,4,0,2,SFX_4K,8,0,0
sfx_goal:  DB SFX_4K,4,0,2,SFX_4K,4,0,2,SFX_2K,5,SFX_4K,15,0,0
sfx_warn:  DB SFX_2K,4,0,0
sfx_pass:  DB SFX_4K,2,0,0
sfx_turbo: DB SFX_2K,3,SFX_4K,3,SFX_2K,3,SFX_4K,3,SFX_2K,3,SFX_4K,7,0,0
sfx_clock: DB SFX_4K,3,0,3,SFX_4K,3,0,0
sfx_coin:  DB SFX_4K,3,0,2,SFX_4K,6,0,0
sfx_oil:   DB SFX_Z,19,0,0
sfx_crash: DB SFX_Z,16,SFX_2K,5,0,0

main:   CALL  game_start        ; 割り込みを止め、CALL の ENTER が離されるまで待つ
        LD    (save_sp),SP
        XOR   A
        LD    (pad_now),A
title:  CALL  title_screen      ; SPACE で戻る
        CALL  select_car
        CALL  new_game
stage_go:
        CALL  stage_intro
        CALL  race
        LD    A,(race_state)
        CP    RS_GOAL
        JR    NZ,game_over
        CALL  stage_clear
        LD    HL,stage
        INC   (HL)
        LD    A,(HL)
        CP    STAGES
        JR    C,stage_go
        CALL  ending
        JR    after_game
game_over:
        CALL  over_screen
after_game:
        CALL  enter_name
        JR    title

; BREAK: どこからでもここへ来て BASIC に戻る
quit:   LD    SP,(save_sp)
        CALL  game_end          ; 音を止め、キーが離されるまで待ち、画面を消す
        RET

; ---- 新しいゲーム ----
new_game:
        XOR   A
        LD    (stage),A
        LD    HL,score
        LD    (HL),A
        INC   HL
        LD    (HL),A
        INC   HL
        LD    (HL),A
        INC   HL
        LD    (HL),A
        RET

; ---- ステージの値を読む（stage → st_*） ----
load_stage:
        LD    A,(stage)
        LD    L,A
        LD    H,0
        ADD   HL,HL             ; × 2
        LD    D,H
        LD    E,L
        ADD   HL,HL
        ADD   HL,HL
        ADD   HL,HL             ; × 16
        ADD   HL,DE             ; × 18
        LD    DE,stage_tab
        ADD   HL,DE
        LD    DE,st_track
        LD    BC,ST_SIZE
        LDIR
        RET

; ---- 選んだ車の値を読む（car → c_*） ----
load_car:
        LD    A,(car)
        LD    L,A
        LD    H,0
        LD    D,H
        LD    E,L
        ADD   HL,HL
        ADD   HL,HL
        ADD   HL,HL             ; × 8
        ADD   HL,DE             ; × 9
        LD    DE,car_tab
        ADD   HL,DE
        LD    DE,c_top
        LD    BC,CAR_SIZE
        LDIR
        RET

        INCLUDE "race.inc"
        INCLUDE "draw.inc"
        INCLUDE "screens.inc"
        INCLUDE "sound.inc"

; ---- 車の表（9 バイトずつ）: 最高速度、加速（1 回に ÷ 8）、ハンドル、すべり（1〜3）、
;      表の棒（速さ、加速、グリップ 1〜5）、DW 部品 ----
CAR_SIZE EQU  9
car_tab:
        DB    176,14,9,1,2,5,5
        DW    car0
        DB    192,12,7,2,3,3,3
        DW    car1
        DB    212,9,6,3,5,2,1
        DW    car2
        
car_names:
        DW    s_car0,s_car1,s_car2
car_descs:
        DW    s_desc0,s_desc1,s_desc2

; ---- ステージの表（18 バイトずつ）: DW コース、空、名前、副題
;      DB 左の物、右の物、初めの時間、チェックポイントの時間、区間の数（最後がゴール）、
;         ほかの車の速さ（km/h ÷ 4）、速さのばらつき、アイテムの間（2 コマの回数）
;      DW 1 区間の DIST（256 ごと）
ST_SIZE EQU   18
stage_tab:
        DW    track0,sky0,s_st0,s_sub0
        DB    OB_PALM,OB_POST,32,22,3,48,5,50
        DW    240
        DW    track1,sky1,s_st1,s_sub1
        DB    OB_PINE,OB_PINE,32,22,3,48,6,55
        DW    250
        DW    track2,sky2,s_st2,s_sub2
        DB    OB_CACT,OB_ROCK,30,20,3,50,6,55
        DW    280
        DW    track3,sky3,s_st3,s_sub3
        DB    OB_BLDG,OB_LAMP,32,22,3,48,6,60
        DW    250
        DW    track4,sky4,s_st4,s_sub4
        DB    OB_PINE,OB_ROCK,35,22,3,48,5,60
        DW    260
        DW    track5,sky5,s_st5,s_sub5
        DB    OB_PINE,OB_POST,32,20,3,49,6,55
        DW    260
        DW    track6,sky6,s_st6,s_sub6
        DB    OB_PALM,OB_LAMP,32,20,3,50,6,55
        DW    270
        DW    track7,sky7,s_st7,s_sub7
        DB    OB_BLDG,OB_POST,32,20,4,51,5,50
        DW    230

; ---- 変数（初めの値があるもの） ----
stage:  DB    0                 ; 0〜7
car:    DB    1                 ; 0〜2
demo:   DB    0                 ; 1 = 自動で走る（タイトルの後ろ）
demo_st: DB   0                 ; タイトルの後ろで走るステージ
score:  DS    4                 ; 得点（BCD、上の桁が先）
hiscores:                       ; 名前 3 字、得点 4 バイト（BCD）× RANKS
        DB    "POK",00H,03H,00H,00H
        DB    "RAC",00H,02H,00H,00H
        DB    "G85",00H,01H,00H,00H
        DB    "AAA",00H,00H,50H,00H
cd_str: DB    "3",0             ; スタートの数字

        INCLUDE "data.inc"
        INCLUDE "game.inc"
        INCLUDE "pad.inc"
        INCLUDE "random.inc"

; ---- 変数（0 から。BIN では 0 が並ぶ） ----
save_sp: DW   0
pad_old: DB   0
; ステージの値（stage_tab から写す）
st_track: DW  0
st_sky: DW    0
st_name: DW   0
st_sub: DW    0
st_objl: DB   0
st_objr: DB   0
st_time: DB   0
st_bonus: DB  0
st_secs: DB   0
st_cbase: DB  0
st_crange: DB 0
st_irate: DB  0
st_cpd: DW    0
; 車の値（car_tab から写す）
c_top:  DB    0
c_acc:  DB    0
c_steer: DB   0
c_grip: DB    0
c_bars: DS    3
c_spr:  DW    0
demo_t: DW    0                 ; 自動で走るコマの残り
; 走り（race_vars〜race_vars_end は race_init で 0 にする）
race_vars:
race_state: DB 0
goal_t: DB    0                 ; ゴールや時間切れの後のコマ
speed:  DB    0                 ; 速さ（× 1.25 が km/h）
spdf:   DB    0                 ; 速さの小数（÷ 8）
plat:   DW    0                 ; 自分の車の横の位置（符号付き）
pos:    DW    0                 ; コースの位置（下位 8 ビットは縞の中）
stp:    DW    0                 ; このコマに進む量
seg_ptr: DW   0                 ; いまの区間
seg_rem: DW   0                 ; 区間の残り
bg:     DW    0                 ; 空のずれ（上位バイトがドット）
odo:    DS    3                 ; 走った距離（上の 2 バイトが DIST）
next_cp: DW   0                 ; 次のチェックポイント（ゴール）の DIST
section: DB   0                 ; いまの区間（0 から）
time:   DB    0                 ; 残り時間（秒）
tfrac:  DB    0                 ; 1 秒の中のタイマの回数
cdown:  DB    0                 ; スタートまでのタイマの回数
cd_last: DB   0                 ; 前に出した数字
passes: DB    0                 ; このステージで追い越した数
crash:  DB    0                 ; 当たった後の残りコマ
turbo:  DB    0                 ; ターボの残り（タイマの回数）
item_t: DB    0                 ; 次のアイテムまで
item_tf: DB   0                 ; アイテムの時間の端数
msg_t:  DB    0                 ; 知らせの残りコマ
msg_ptr: DW   0                 ; 知らせの文字
msg_big: DB   0                 ; 1 = 大きい字
steer:  DB    0                 ; 0 まっすぐ、1 左、2 右
brake:  DB    0                 ; 1 = ブレーキ中
offroad: DB   0                 ; 1 = 道の外
count:  DB    0                 ; コマの数
dist_last: DB 0                 ; 点を足した DIST（下位バイト）
demo_hit: DB  0                 ; 1 = 自動で走っている間に SPACE が押された
sfx_ptr: DW   0                 ; 効果音の次の音（0 = なし）
sfx_n:  DB    0                 ; いまの音の残りコマ
sfx_code: DB  0                 ; いまの音
rivals: DS    CARS*6            ; 車: 奥行き（2、符号付き）、横の位置（2）、速さ（1）、車種（1）
items:  DS    NITEMS*6          ; アイテム: 奥行き（2）、横の位置（2）、種類（1）、あり（1）
race_vars_end:
; 描くときの作業用
lined:  DS    34                ; ラインごとの道の中心（x + 56）。d の位置
rd_v:   DW    0                 ; 中心のずれ（上位がドット）
rd_w:   DW    0                 ; v の増え方
rd_cc:  DW    0                 ; いまの区間のカーブ ÷ 2
rd_nc:  DW    0                 ; 次の区間のカーブ ÷ 2（rd_cc のすぐ後に置く。draw_road が rd_nc - 2 で rd_cc を指す）
rd_base: DW   0                 ; そのラインの行の先頭 - 56
rd_d:   DB    0                 ; ライン
rd_st:  DB    0                 ; 縞
rd_mask: DB   0                 ; そのラインのビット
rd_c:   DB    0                 ; 中心（x + 56）
rd_hw:  DB    0                 ; 道幅の半分
rd_ra:  DB    0                 ; 横線の左端（x + 56）
rd_rb:  DB    0                 ; 右端
prev_l: DB    0                 ; 1 つ手前のラインの左端
prev_r: DB    0                 ; 右端
ob_z:   DW    0
ob_side: DB   0                 ; 0 左、1 右
ob_type: DB   0
ob_d:   DB    0
ob_x:   DB    0                 ; 物の中心（x + 56）
ob_top: DB    0
ob_cb:  DB    0
ob_w:   DB    0
ob_bot: DB    0
ob_j:   DB    0
vx:     DB    0                 ; 縦線の x + 56
vy0:    DB    0
vy1:    DB    0
vpat:   DB    0                 ; 縦線の模様
vl_bm:  DB    0
sp_y:   DB    0                 ; キャラクタの上の y
sp_s:   DB    0
sp_r:   DB    0
sp_ph:  DB    0
pm_out: DW    0
gb_a:   DW    0                 ; ゲートの板: 消すマスク（2 行分）
gb_p:   DW    0                 ; 模様（2 行分。列ごとに gb_m をかける）
gb_m:   DB    0                 ; 模様のマスク（列ごとに 55h と AAh）
pm_step: DW   0
pm_n:   DB    0
pl_buf: DS    32                ; 組み立てた自分の車
tx:     DB    0                 ; 字の x（ドット）
trow:   DB    0                 ; 字の行（0〜5）
tinv:   DB    0                 ; 字を反転するとき FFh
numbuf: DS    9                 ; 数を字にする所
s_stg:  DB    "1/8",0           ; 計器のステージ（1 字目を書きかえる）
sel:    DB    0
snd_acc: DW   0                 ; 音の波を数える
spr_tl: DW    0                 ; 絵の 1 列のステート数（負の数。音の点に使う）
snd_pad: DW   0                 ; コマの終わりに待つ回数（反転が多い音ほど減らす）
tune_key: DB  0                 ; 1 = 曲をキーで止める
nm_tune: DB   0                 ; 1 = 名前の画面で曲を鳴らす
nm_pos: DB    0
nm_rank: DB   0
nm_chr: DS    3
tb_off: DS    4                 ; ターボの線のずれ（線ごと）
nm_blink: DB  0                ; 名前の画面のコマ（ビット 3 が 1 の間は、いまの字を消す）
screen: DS    864               ; 仮想画面（144 × 48）
prog_end:
        END   START
