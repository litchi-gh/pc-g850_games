; data.inc: make_data.py が作る（手で直さない）

; 字（20h〜5Fh、5 バイトずつ。縦 8 点の列が左から、ビット 0 が上）
font:
        DB    000H,000H,000H,000H,000H,000H,000H,05FH,000H,000H,000H,000H,000H,000H,000H,000H,000H,000H,000H,000H
        DB    000H,000H,000H,000H,000H,000H,000H,000H,000H,000H,000H,000H,000H,000H,000H,000H,004H,003H,000H,000H
        DB    000H,000H,000H,000H,000H,000H,000H,000H,000H,000H,044H,028H,010H,028H,044H,008H,008H,03EH,008H,008H
        DB    000H,040H,020H,000H,000H,008H,008H,008H,008H,008H,000H,000H,040H,000H,000H,060H,010H,008H,004H,003H
        DB    03EH,041H,049H,041H,03EH,044H,042H,07FH,040H,040H,071H,049H,049H,049H,046H,041H,049H,049H,049H,036H
        DB    00FH,008H,008H,008H,07FH,04FH,049H,049H,049H,031H,03EH,049H,049H,049H,031H,001H,001H,079H,005H,003H
        DB    036H,049H,049H,049H,036H,046H,049H,049H,049H,03EH,000H,000H,022H,000H,000H,000H,000H,000H,000H,000H
        DB    008H,01CH,03EH,07FH,000H,000H,000H,000H,000H,000H,000H,07FH,03EH,01CH,008H,001H,001H,059H,009H,006H
        DB    000H,000H,000H,000H,000H,07EH,009H,009H,009H,07EH,07FH,049H,049H,049H,036H,03EH,041H,041H,041H,041H
        DB    07FH,041H,041H,041H,03EH,07FH,049H,049H,049H,041H,07FH,009H,009H,009H,001H,03EH,041H,041H,049H,079H
        DB    07FH,008H,008H,008H,07FH,041H,041H,07FH,041H,041H,020H,040H,041H,041H,03FH,07FH,008H,014H,022H,041H
        DB    07FH,040H,040H,040H,040H,07FH,002H,00CH,002H,07FH,07FH,006H,008H,030H,07FH,03EH,041H,041H,041H,03EH
        DB    07FH,009H,009H,009H,006H,03EH,041H,051H,021H,05EH,07FH,009H,009H,019H,066H,046H,049H,049H,049H,031H
        DB    001H,001H,07FH,001H,001H,03FH,040H,040H,040H,03FH,00FH,030H,040H,030H,00FH,07FH,020H,018H,020H,07FH
        DB    063H,014H,008H,014H,063H,003H,004H,078H,004H,003H,061H,051H,049H,045H,043H,07FH,07FH,07FH,07FH,07FH
        DB    000H,000H,000H,000H,000H,07FH,041H,041H,041H,07FH,000H,000H,000H,000H,000H,000H,000H,000H,000H,000H

; 自分の車 0 の部品（16 列 × 2 バイト × 4）
car0:
        DB    000H,000H,078H,000H,0FCH,078H,0FEH,0DCH,0FFH,096H,0FFH,03CH,07FH,07FH,07FH,07DH
        DB    07FH,07DH,07FH,07FH,0FFH,03CH,0FFH,096H,0FEH,0DCH,0FCH,078H,078H,000H,000H,000H
        DB    000H,000H,004H,000H,006H,004H,007H,006H,007H,004H,007H,007H,007H,005H,007H,005H
        DB    007H,007H,007H,004H,007H,006H,006H,004H,004H,000H,000H,000H,000H,000H,000H,000H
        DB    000H,000H,020H,000H,020H,020H,020H,020H,020H,000H,020H,020H,020H,020H,020H,020H
        DB    020H,020H,020H,020H,020H,020H,020H,000H,020H,020H,020H,020H,020H,000H,000H,000H
        DB    000H,000H,040H,000H,0C0H,040H,0C0H,080H,0C0H,040H,0C0H,080H,0C0H,040H,040H,040H
        DB    040H,040H,0C0H,040H,0C0H,080H,0C0H,040H,0C0H,080H,0C0H,040H,040H,000H,000H,000H

; 自分の車 1 の部品（16 列 × 2 バイト × 4）
car1:
        DB    078H,000H,0FCH,078H,0FEH,0DCH,0FFH,096H,0FFH,03CH,07FH,07FH,07FH,075H,07FH,035H
        DB    07FH,035H,07FH,075H,07FH,07FH,0FFH,03CH,0FFH,096H,0FEH,0DCH,0FCH,078H,078H,000H
        DB    004H,000H,006H,004H,007H,006H,007H,004H,007H,007H,007H,005H,007H,005H,007H,005H
        DB    007H,005H,007H,007H,007H,004H,007H,006H,006H,004H,004H,000H,000H,000H,000H,000H
        DB    020H,000H,020H,020H,020H,020H,020H,020H,020H,000H,020H,020H,020H,020H,020H,020H
        DB    020H,020H,020H,020H,020H,020H,020H,000H,020H,020H,020H,020H,020H,020H,020H,000H
        DB    040H,000H,0C0H,040H,0C0H,080H,0C0H,040H,0C0H,080H,0C0H,040H,040H,040H,040H,000H
        DB    040H,000H,040H,040H,0C0H,040H,0C0H,080H,0C0H,040H,0C0H,080H,0C0H,040H,040H,000H

; 自分の車 2 の部品（16 列 × 2 バイト × 4）
car2:
        DB    0FFH,07BH,0FFH,0D5H,0FFH,0FDH,0FFH,01DH,07FH,015H,07FH,07DH,07FH,07DH,07FH,07DH
        DB    07FH,07DH,07FH,07DH,07FH,07DH,07FH,015H,0FFH,01DH,0FFH,0FDH,0FFH,0D5H,0FFH,07BH
        DB    007H,003H,007H,005H,007H,005H,007H,005H,007H,005H,007H,005H,007H,005H,007H,005H
        DB    007H,005H,007H,005H,007H,005H,007H,005H,007H,005H,007H,005H,007H,007H,004H,000H
        DB    020H,020H,020H,000H,020H,020H,020H,020H,020H,020H,020H,000H,020H,020H,020H,020H
        DB    020H,020H,020H,020H,020H,000H,020H,020H,020H,020H,020H,020H,020H,000H,020H,020H
        DB    0C0H,040H,0C0H,080H,0C0H,040H,0C0H,080H,0C0H,000H,040H,040H,040H,040H,040H,040H
        DB    040H,040H,040H,040H,040H,040H,0C0H,000H,0C0H,080H,0C0H,040H,0C0H,080H,0C0H,040H

; 砂ぼこり（DB 幅、2 コマ）
dust:
        DB    006H,020H,020H,090H,090H,060H,060H,060H,060H,090H,090H,020H,020H,0A0H,0A0H,050H
        DB    050H,000H,000H,078H,078H,000H,000H,050H,050H

; ほかの車（DB 幅、コマ 0 乗用車、1 バン）
rival_xs:
        DB    004H,0C0H,0C0H,040H,040H,040H,040H,0C0H,0C0H,0E0H,0E0H,060H,060H,060H,060H,0E0H
        DB    0E0H

; ほかの車（DB 幅、コマ 0 乗用車、1 バン）
rival_s:
        DB    008H,0E0H,0E0H,0F0H,0E0H,078H,070H,078H,070H,078H,070H,078H,070H,0F0H,0E0H,0E0H
        DB    0E0H,0F0H,0C0H,0F8H,0F0H,078H,050H,078H,070H,078H,070H,078H,050H,0F8H,0F0H,0F0H
        DB    0C0H

; ほかの車（DB 幅、コマ 0 乗用車、1 バン）
rival_m:
        DB    00CH,070H,000H,0F8H,070H,0FCH,0A8H,0FCH,038H,07CH,078H,07CH,078H,07CH,078H,07CH
        DB    078H,0FCH,038H,0FCH,0A8H,0F8H,070H,070H,000H,000H,000H,07EH,000H,0FEH,07EH,0FEH
        DB    0D2H,0FEH,072H,07EH,072H,07EH,072H,0FEH,072H,0FEH,0D2H,0FEH,07EH,07EH,000H,000H
        DB    000H

; ほかの車（DB 幅、コマ 0 乗用車、1 バン）
rival_l:
        DB    010H,070H,000H,0F8H,070H,0FFH,0F8H,0FFH,0AEH,0FFH,03AH,07FH,06AH,07FH,07AH,07FH
        DB    07AH,07FH,07AH,07FH,07AH,07FH,06AH,0FFH,03AH,0FFH,0AEH,0FFH,0F8H,0F8H,070H,070H
        DB    000H,000H,000H,07FH,000H,0FFH,07FH,0FFH,0E9H,0FFH,0B9H,0FFH,079H,07FH,079H,07FH
        DB    079H,07FH,079H,07FH,079H,0FFH,079H,0FFH,0B9H,0FFH,0E9H,0FFH,07FH,07FH,000H,000H
        DB    000H

; アイテム（DB 幅、コマ 0 ターボ、1 時計、2 コイン、3 オイル）
item_s:
        DB    005H,0C0H,080H,0E0H,040H,0E0H,0E0H,0E0H,040H,0C0H,080H,0E0H,040H,0E0H,0A0H,0E0H
        DB    0E0H,0E0H,0A0H,0E0H,040H,0E0H,040H,0E0H,0E0H,0E0H,0E0H,0E0H,0E0H,0E0H,040H,080H
        DB    080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H,080H,080H

; アイテム（DB 幅、コマ 0 ターボ、1 時計、2 コイン、3 オイル）
item_m:
        DB    009H,0C0H,0C0H,0E0H,060H,0F0H,0F0H,0F8H,058H,0FCH,0CCH,0F8H,058H,0F0H,0F0H,0E0H
        DB    060H,0C0H,0C0H,038H,000H,07CH,038H,0FEH,044H,0FEH,082H,0FEH,09AH,0FEH,092H,0FEH
        DB    054H,07CH,028H,038H,010H,038H,000H,07CH,038H,0FEH,07CH,0FEH,0C6H,0FEH,0FEH,0FEH
        DB    0C6H,0FEH,07CH,07CH,038H,038H,000H,080H,080H,0C0H,0C0H,0E0H,0E0H,0E0H,0E0H,0E0H
        DB    0E0H,0E0H,0E0H,0E0H,0E0H,0C0H,0C0H,080H,080H

; アイテム（DB 幅、コマ 0 ターボ、1 時計、2 コイン、3 オイル）
item_l:
        DB    00DH,0C0H,0C0H,0E0H,060H,0F0H,0F0H,0F8H,058H,0FCH,0CCH,0FEH,066H,0FFH,0F3H,0FEH
        DB    066H,0FCH,0CCH,0F8H,058H,0F0H,0F0H,0E0H,060H,0C0H,0C0H,000H,000H,03CH,000H,07EH
        DB    03CH,0FFH,042H,0FFH,081H,0FFH,081H,0FFH,09DH,0FFH,091H,0FFH,091H,0FFH,052H,07EH
        DB    02CH,03CH,010H,010H,000H,000H,000H,03CH,000H,07EH,03CH,0FFH,07EH,0FFH,0D7H,0FFH
        DB    0E3H,0FFH,0DFH,0FFH,0E3H,0FFH,0D7H,0FFH,07EH,07EH,03CH,03CH,000H,000H,000H,040H
        DB    040H,0E0H,0E0H,0F0H,0F0H,0F0H,0F0H,0F8H,0F8H,0F8H,0F8H,0F8H,0F8H,0F8H,0F8H,0F8H
        DB    0F8H,0F0H,0F0H,0F0H,0F0H,0E0H,0E0H,040H,040H

; 空 0（256 列で 1 周。ビット 7 が地平線 y = 15）
sky0:
        DB    080H,080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H,080H,080H,080H,0C0H,0C0H,0C0H,0E0H
        DB    0E0H,0A0H,0E0H,0A0H,0D0H,0B0H,0D0H,0B0H,0D8H,0A8H,0D8H,0A8H,0D8H,0A8H,0D8H,0A8H
        DB    0D8H,0A8H,0D8H,0A8H,0D8H,0B0H,0D0H,0B0H,0D0H,0A0H,0E0H,0A0H,0C0H,080H,080H,080H
        DB    0C0H,0C0H,0C0H,0C0H,0C0H,0C0H,080H,0A0H,0A0H,0E0H,0E0H,0E0H,0C0H,0C0H,0C0H,080H
        DB    080H,080H,0C0H,0C4H,0DFH,0D1H,0F1H,0D1H,09FH,084H,080H,0E0H,0E0H,0E0H,0E0H,0E0H
        DB    0C0H,080H,080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H,080H,080H,080H,0C0H,0C0H,0E0H
        DB    0E0H,0E0H,0E0H,0A0H,082H,085H,0C5H,0C6H,0C5H,0C5H,0C2H,0C0H,080H,080H,080H,0C0H
        DB    0C0H,0A0H,0E0H,0A0H,0D0H,0B0H,0D0H,0B0H,0D0H,0B0H,0D0H,0B0H,0D0H,0A0H,0E0H,0A0H
        DB    0C0H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H,0A0H,0A0H,0A0H,0E0H,0E0H,0C0H,0C0H,0C0H,0C0H
        DB    080H,080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H,080H,080H,0A0H,0E0H,0E0H,0E0H,0E0H
        DB    0C2H,0C5H,085H,086H,085H,0C5H,0C2H,0C0H,0C0H,0C0H,0C0H,080H,080H,080H,0C0H,0E0H
        DB    0E0H,0E0H,0E0H,0E0H,0C0H,0A0H,0E0H,0A0H,0D0H,0B0H,0D0H,0B0H,0D8H,0A8H,0D8H,0A8H
        DB    0D8H,0ACH,0D4H,0ACH,0D4H,0ACH,0D4H,0ACH,0D4H,0ACH,0D4H,0ACH,0D4H,0ACH,0D4H,0ACH
        DB    0D8H,0A8H,0D8H,0A8H,0D8H,0B0H,0D0H,0B0H,0D0H,0A0H,0E0H,0A0H,0C0H,0C0H,0C0H,0C0H
        DB    0C0H,080H,080H,080H,0C0H,0C0H,0C2H,0C5H,0C5H,0C6H,085H,0A5H,0A2H,0E0H,0E0H,0E0H
        DB    0C0H,0C0H,0C0H,080H,080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H,080H,080H,080H,0E0H

; 空 1（256 列で 1 周。ビット 7 が地平線 y = 15）
sky1:
        DB    0AAH,0D5H,0ABH,0D5H,0AAH,0D5H,0AAH,0D6H,0ABH,0D5H,0AAH,0D6H,0ABH,0D5H,0ABH,0D5H
        DB    0AAH,0D5H,0ABH,0D5H,0AAH,0D5H,0AAH,0D6H,0ABH,0D6H,0ACH,0D4H,0AAH,0D6H,0ACH,0D4H
        DB    0AAH,0D5H,0AAH,0D6H,0ABH,0D5H,0ABH,0D5H,0AAH,0D5H,0AAH,0D6H,0ABH,0D5H,0AAH,0D6H
        DB    0ABH,0D5H,0AAH,0D6H,0ABH,0D5H,0ABH,0D5H,0AAH,0D5H,0ABH,0D5H,0ABH,0D5H,0AFH,0D6H
        DB    0AFH,0D7H,0AAH,0D8H,0ACH,0D4H,0A8H,0D8H,0ACH,0D4H,0A8H,0D8H,0ACH,0D4H,0A8H,0D8H
        DB    0A8H,0D8H,0B0H,0D0H,0A8H,0D8H,0B0H,0D0H,0A8H,0D8H,0B0H,0D0H,0ACH,0D4H,0A8H,0D4H
        DB    0AAH,0D6H,0ACH,0D4H,0AAH,0D6H,0ACH,0D4H,0AAH,0D6H,0ACH,0D4H,0AAH,0D6H,0ACH,0D4H
        DB    0AAH,0D6H,0AAH,0D6H,0ABH,0D5H,0AAH,0D4H,0AAH,0D6H,0ACH,0D8H,0ACH,0D4H,0A8H,0D8H
        DB    0ACH,0D4H,0A8H,0D4H,0AAH,0D6H,0ACH,0D6H,0ABH,0D5H,0AAH,0D6H,0ABH,0D5H,0AAH,0D6H
        DB    0ABH,0D5H,0AAH,0D6H,0AAH,0D5H,0ABH,0D5H,0AAH,0D5H,0AAH,0D5H,0AAH,0D5H,0AAH,0D5H
        DB    0AAH,0D5H,0ABH,0D5H,0AAH,0D5H,0AAH,0D6H,0ABH,0D5H,0AAH,0D6H,0ABH,0D5H,0AAH,0D6H
        DB    0ABH,0D5H,0ACH,0D4H,0AAH,0D7H,0ADH,0DEH,0ADH,0D5H,0AAH,0D8H,0ACH,0D4H,0A8H,0D8H
        DB    0AAH,0D6H,0ACH,0D4H,0AAH,0D6H,0ACH,0D4H,0AAH,0D6H,0ACH,0D4H,0ACH,0D4H,0A8H,0D8H
        DB    0AAH,0D6H,0ACH,0D4H,0AAH,0D6H,0ACH,0D4H,0AAH,0D6H,0ACH,0D8H,0ACH,0D4H,0B0H,0D0H
        DB    0A8H,0D8H,0B0H,0D0H,0A8H,0D8H,0B0H,0D0H,0A8H,0D4H,0A8H,0D8H,0ACH,0D4H,0A8H,0D8H
        DB    0ACH,0D4H,0A8H,0D8H,0ACH,0D4H,0A8H,0D4H,0AAH,0D6H,0AAH,0D6H,0ABH,0D5H,0ABH,0D5H

; 空 2（256 列で 1 周。ビット 7 が地平線 y = 15）
sky2:
        DB    080H,080H,080H,080H,0E0H,0A8H,0D6H,0AAH,0D6H,0AAH,0D6H,0AAH,0D6H,0AAH,0D6H,0AAH
        DB    0D6H,0AAH,0D6H,0AAH,0D6H,0AAH,0D6H,0AAH,0D6H,0AAH,0D6H,0AAH,0D6H,0AAH,0D6H,0AAH
        DB    0D6H,0AAH,0D6H,0A8H,0E0H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H
        DB    080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H
        DB    080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H
        DB    0E0H,0A0H,0D8H,0A8H,0D8H,0A8H,0D8H,0A8H,0D8H,0A8H,0D8H,0A8H,0D8H,0A8H,0D8H,0A8H
        DB    0D8H,0A8H,0D8H,0A0H,0E0H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H
        DB    080H,080H,080H,080H,080H,084H,09FH,09BH,0B5H,09BH,09FH,084H,080H,080H,080H,080H
        DB    0F0H,0ACH,0D5H,0ABH,0D5H,0ABH,0D5H,0ABH,0D5H,0ABH,0D5H,0ABH,0D5H,0ABH,0D5H,0ABH
        DB    0D5H,0ABH,0D5H,0ABH,0D5H,0ABH,0D5H,0ABH,0D5H,0ABH,0D5H,0ABH,0D5H,0ABH,0D5H,0ABH
        DB    0D5H,0ABH,0D5H,0ABH,0D5H,0ABH,0D5H,0ABH,0D5H,0ABH,0D5H,0ACH,0F0H,080H,080H,080H
        DB    080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H
        DB    080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,0E0H
        DB    0D0H,0ACH,0D4H,0ACH,0D4H,0ACH,0D4H,0ACH,0D4H,0ACH,0D4H,0ACH,0D4H,0ACH,0D0H,0E0H
        DB    080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H
        DB    080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H,080H

; 空 3（256 列で 1 周。ビット 7 が地平線 y = 15）
sky3:
        DB    08EH,0CFH,0AFH,08FH,0FFH,08FH,08FH,0CFH,0AFH,08FH,08FH,0FFH,080H,0C8H,0A4H,092H
        DB    0C8H,080H,0FFH,081H,0A5H,091H,0C9H,0A5H,081H,0FFH,083H,093H,0CBH,0A3H,093H,083H
        DB    0FFH,087H,0C7H,0A7H,097H,0C7H,087H,0FFH,08FH,0AFH,08FH,0CFH,0AFH,08FH,0FBH,080H
        DB    092H,0C8H,0A4H,092H,080H,0FFH,081H,0C9H,0A5H,091H,0C9H,081H,0FFH,083H,0A3H,093H
        DB    0CBH,0A3H,083H,0FFH,087H,097H,0C7H,0A7H,097H,087H,0FFH,08FH,0CFH,0AFH,08FH,0CFH
        DB    08FH,0FFH,080H,0A4H,092H,0C8H,0A4H,080H,0FFH,081H,091H,0C9H,0A4H,091H,081H,0FFH
        DB    083H,0CBH,0A3H,093H,0CBH,083H,0FFH,087H,0A7H,097H,0C7H,0A7H,087H,0FFH,08FH,08FH
        DB    0CFH,0AFH,08FH,08DH,0FFH,080H,0C8H,0A4H,092H,0C8H,080H,0FFH,081H,0A5H,091H,0C9H
        DB    0A5H,081H,0FFH,083H,093H,0CBH,0A3H,093H,083H,0FFH,083H,0C7H,0A7H,097H,0C7H,087H
        DB    0FFH,08FH,0AFH,08FH,0CFH,0AFH,08FH,0FFH,080H,092H,0C8H,0A4H,092H,080H,0FFH,081H
        DB    0C9H,0A5H,091H,0C9H,081H,0FFH,083H,0A3H,093H,0CBH,0A3H,083H,0FFH,087H,097H,0C7H
        DB    0A7H,097H,087H,0FFH,08FH,0CFH,0AFH,08FH,0CEH,08FH,0FFH,080H,0A4H,092H,0C8H,0A4H
        DB    080H,0FFH,081H,091H,0C9H,0A5H,091H,081H,0FFH,083H,0CBH,0A3H,093H,0CBH,083H,0FDH
        DB    087H,0A7H,097H,0C7H,0A7H,087H,0FFH,08FH,08FH,0CFH,0AFH,08FH,08FH,0FFH,080H,0C8H
        DB    0A4H,092H,0C8H,080H,0FFH,081H,0A5H,091H,0C9H,0A5H,081H,0FFH,083H,093H,0CBH,0A3H
        DB    093H,083H,0FFH,087H,0C7H,0A7H,097H,0C7H,087H,0FFH,08FH,0AFH,08FH,0C7H,0AFH,08FH

; 空 4（256 列で 1 周。ビット 7 が地平線 y = 15）
sky4:
        DB    0A8H,0C8H,0A8H,0C8H,0A8H,0C8H,0A8H,0C8H,0A8H,0C8H,0A8H,0D4H,0A4H,0D4H,0A4H,0D4H
        DB    0A4H,0D2H,0AAH,0D2H,0A9H,0D5H,0A9H,0D5H,0A9H,0D5H,0A9H,0D5H,0A9H,0D5H,0A9H,0D5H
        DB    0A9H,0D5H,0A9H,0D5H,0AAH,0D2H,0AAH,0D4H,0A4H,0D4H,0A4H,0D4H,0A8H,0C8H,0A8H,0C8H
        DB    0A8H,0D4H,0A4H,0D4H,0A4H,0D4H,0A4H,0D4H,0A8H,0C8H,0A8H,0C8H,0A8H,0D0H,090H,0D0H
        DB    0A0H,0D0H,090H,0D0H,090H,0D0H,090H,0C8H,0A8H,0C8H,0A4H,0D4H,0A4H,0D2H,0AAH,0D2H
        DB    0A9H,0D5H,0A9H,0D5H,0A9H,0D5H,0A9H,0D5H,0A9H,0D5H,0A9H,0D5H,0A9H,0D5H,0A9H,0D5H
        DB    0A9H,0D5H,0A9H,0D2H,0AAH,0D2H,0AAH,0D2H,0AAH,0D2H,0AAH,0D2H,0AAH,0D2H,0AAH,0D4H
        DB    0A4H,0D4H,0A4H,0D4H,0A4H,0C8H,0A8H,0C8H,0A8H,0D0H,090H,0D0H,090H,0A0H,0A0H,0A0H
        DB    0A0H,0A0H,090H,0D0H,0A8H,0C8H,0A8H,0D4H,0A4H,0D4H,0AAH,0D2H,0AAH,0D2H,0A9H,0D5H
        DB    0A9H,0D5H,0A9H,0D5H,0A9H,0D2H,0AAH,0D2H,0AAH,0D2H,0AAH,0D2H,0A9H,0D5H,0A9H,0D5H
        DB    0A9H,0D5H,0A9H,0D5H,0A9H,0D5H,0A9H,0D5H,0A9H,0D2H,0AAH,0D2H,0AAH,0D2H,0A4H,0D4H
        DB    0A4H,0C8H,0A8H,0C8H,090H,0D0H,090H,0D0H,090H,0D0H,090H,0D0H,090H,0D0H,090H,0D0H
        DB    090H,0D0H,0A8H,0C8H,0A4H,0D4H,0A4H,0D4H,0A4H,0D4H,0AAH,0D2H,0AAH,0D2H,0AAH,0D2H
        DB    0AAH,0D2H,0AAH,0D2H,0AAH,0D2H,0AAH,0D2H,0AAH,0D5H,0A9H,0D5H,0A9H,0D5H,0A9H,0D5H
        DB    0A9H,0D5H,0A9H,0D5H,0A9H,0D5H,0A9H,0D2H,0AAH,0D2H,0A4H,0D4H,0A4H,0C8H,0A8H,0C8H
        DB    0A8H,0C8H,0A8H,0D0H,090H,0C8H,0A8H,0C8H,0A8H,0C8H,0A8H,0C8H,0A8H,0C8H,0A8H,0C8H

; 空 5（256 列で 1 周。ビット 7 が地平線 y = 15）
sky5:
        DB    083H,082H,082H,082H,082H,082H,082H,085H,084H,084H,084H,084H,084H,084H,085H,084H
        DB    084H,084H,084H,084H,084H,085H,084H,084H,084H,084H,084H,082H,083H,082H,082H,082H
        DB    082H,082H,082H,083H,082H,082H,082H,082H,082H,084H,085H,084H,084H,084H,088H,088H
        DB    088H,089H,088H,090H,090H,090H,090H,090H,091H,090H,090H,0A0H,0A0H,0A0H,0A0H,0A1H
        DB    090H,090H,090H,090H,090H,090H,091H,090H,090H,090H,090H,088H,088H,089H,088H,088H
        DB    088H,088H,088H,088H,089H,088H,090H,090H,090H,090H,090H,091H,090H,090H,090H,090H
        DB    090H,090H,091H,090H,090H,090H,090H,090H,090H,091H,090H,088H,088H,088H,088H,088H
        DB    085H,084H,084H,084H,084H,084H,082H,083H,082H,082H,082H,082H,082H,082H,083H,082H
        DB    082H,082H,082H,082H,082H,083H,082H,084H,084H,084H,084H,084H,085H,084H,084H,084H
        DB    084H,084H,084H,085H,084H,084H,084H,084H,084H,084H,085H,082H,082H,082H,082H,082H
        DB    082H,083H,082H,082H,082H,082H,082H,082H,083H,084H,084H,084H,084H,084H,088H,089H
        DB    088H,088H,088H,090H,090H,090H,091H,090H,090H,090H,090H,0A0H,0A0H,0A1H,0A0H,0A0H
        DB    090H,090H,090H,090H,091H,090H,090H,090H,090H,090H,090H,089H,088H,088H,088H,088H
        DB    088H,088H,089H,088H,088H,088H,090H,090H,090H,091H,090H,090H,090H,090H,090H,090H
        DB    091H,090H,090H,090H,090H,090H,090H,091H,090H,090H,090H,088H,088H,088H,089H,088H
        DB    084H,084H,084H,084H,084H,085H,082H,082H,082H,082H,082H,082H,083H,082H,082H,082H

; 空 6（256 列で 1 周。ビット 7 が地平線 y = 15）
sky6:
        DB    080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H,080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H
        DB    080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H,080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H
        DB    080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H,082H,085H,0C5H,0C6H,0C5H,0C5H,0C2H,0C0H
        DB    080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H,080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H
        DB    080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H,080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H
        DB    080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H,080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H
        DB    080H,080H,0C0H,0C0H,0C2H,0C0H,0C4H,0C0H,088H,080H,0D0H,0C2H,0E0H,0C4H,0C0H,0C8H
        DB    080H,090H,0C0H,0E0H,0C0H,0C0H,0C0H,0C0H,080H,080H,0F0H,0D8H,0D4H,0D4H,0D6H,0D6H
        DB    0D6H,0D6H,0D6H,0D4H,0D4H,0D8H,0F0H,0C0H,080H,080H,0C0H,0C0H,0C0H,0E0H,0C0H,0D0H
        DB    080H,088H,0C0H,0C4H,0E0H,0C2H,0D0H,0C0H,088H,080H,0C4H,0C0H,0C2H,0C0H,0C0H,0C0H
        DB    080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H,080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H
        DB    080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H,080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H
        DB    080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H,082H,085H,0C5H,0C6H,0C5H,0C5H,0C2H,0C0H
        DB    080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H,080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H
        DB    080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H,080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H
        DB    080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H,080H,080H,0C0H,0C0H,0C0H,0C0H,0C0H,0C0H

; 空 7（256 列で 1 周。ビット 7 が地平線 y = 15）
sky7:
        DB    0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0AFH,0DDH,0AEH,0DDH,0ACH,0DCH
        DB    0ACH,0DCH,0ACH,0DCH,080H,080H,080H,080H,080H,080H,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH
        DB    0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0AFH,0DDH,0AEH,0DDH,0ACH,0DCH
        DB    080H,080H,080H,080H,080H,080H,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH
        DB    0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0AFH,0DDH,0AEH,0DDH,0ACH,0DCH
        DB    080H,080H,080H,080H,080H,080H,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH
        DB    0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0AFH,0DDH,082H,081H,080H,080H
        DB    080H,080H,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH
        DB    0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0AFH,0DDH,082H,081H,080H,080H
        DB    080H,080H,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH
        DB    0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,080H,080H,087H,081H,082H,081H,0ACH,0DCH
        DB    0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH
        DB    0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,080H,080H,087H,081H,082H,081H,0ACH,0DCH
        DB    0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH
        DB    0ACH,0DCH,0ACH,0DCH,080H,080H,080H,080H,080H,080H,0AFH,0DDH,0AEH,0DDH,0ACH,0DCH
        DB    0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH,0ACH,0DCH

; 道の 1 ラインごとの表。近い（d = 32、y = 47）から遠い（d = 1、y = 16）の順。1 つ 8 バイト:
;   DW 描く行の先頭 - 56（x に 56 を足した値を足すと、その列の番地）
;   DB ビット、縞のときに路肩を太くする分、車線の線の位置
;   DW 奥行き
;   DB 0（そろえ）
road_tab:
        DW    screen+664
        DB    080H,3,21
        DW    372
        DB    0               ; d = 32
        DW    screen+664
        DB    040H,3,21
        DW    384
        DB    0               ; d = 31
        DW    screen+664
        DB    020H,3,20
        DW    397
        DB    0               ; d = 30
        DW    screen+664
        DB    010H,3,19
        DW    410
        DB    0               ; d = 29
        DW    screen+664
        DB    008H,3,19
        DW    425
        DB    0               ; d = 28
        DW    screen+664
        DB    004H,3,18
        DW    441
        DB    0               ; d = 27
        DW    screen+664
        DB    002H,2,17
        DW    458
        DB    0               ; d = 26
        DW    screen+664
        DB    001H,2,17
        DW    476
        DB    0               ; d = 25
        DW    screen+520
        DB    080H,2,16
        DW    496
        DB    0               ; d = 24
        DW    screen+520
        DB    040H,2,15
        DW    518
        DB    0               ; d = 23
        DW    screen+520
        DB    020H,2,15
        DW    541
        DB    0               ; d = 22
        DW    screen+520
        DB    010H,2,14
        DW    567
        DB    0               ; d = 21
        DW    screen+520
        DB    008H,2,13
        DW    595
        DB    0               ; d = 20
        DW    screen+520
        DB    004H,2,13
        DW    627
        DB    0               ; d = 19
        DW    screen+520
        DB    002H,2,12
        DW    661
        DB    0               ; d = 18
        DW    screen+520
        DB    001H,1,11
        DW    700
        DB    0               ; d = 17
        DW    screen+376
        DB    080H,1,11
        DW    744
        DB    0               ; d = 16
        DW    screen+376
        DB    040H,1,10
        DW    794
        DB    0               ; d = 15
        DW    screen+376
        DB    020H,1,9
        DW    850
        DB    0               ; d = 14
        DW    screen+376
        DB    010H,1,9
        DW    916
        DB    0               ; d = 13
        DW    screen+376
        DB    008H,1,8
        DW    992
        DB    0               ; d = 12
        DW    screen+376
        DB    004H,1,7
        DW    1082
        DB    0               ; d = 11
        DW    screen+376
        DB    002H,1,7
        DW    1190
        DB    0               ; d = 10
        DW    screen+376
        DB    001H,1,6
        DW    1323
        DB    0               ; d = 9
        DW    screen+232
        DB    080H,0,5
        DW    1488
        DB    0               ; d = 8
        DW    screen+232
        DB    040H,0,5
        DW    1701
        DB    0               ; d = 7
        DW    screen+232
        DB    020H,0,4
        DW    1984
        DB    0               ; d = 6
        DW    screen+232
        DB    010H,0,3
        DW    2381
        DB    0               ; d = 5
        DW    screen+232
        DB    008H,0,3
        DW    2976
        DB    0               ; d = 4
        DW    screen+232
        DB    004H,0,2
        DW    3968
        DB    0               ; d = 3
        DW    screen+232
        DB    002H,0,1
        DW    5952
        DB    0               ; d = 2
        DW    screen+232
        DB    001H,0,1
        DW    11904
        DB    0               ; d = 1

; 奥行き ÷ 32 → ライン d（2〜32）。0 は遠すぎる、33 はいちばん手前より近い
z_line:
        DB    33,33,33,33,33,33,33,33,33,33,33,32,30,28,26,24
        DB    23,21,20,19,18,17,17,16,15,15,14,14,13,13,12,12
        DB    11,11,11,10,10,10,10,9,9,9,9,9,8,8,8,8
        DB    8,8,7,7,7,7,7,7,7,7,6,6,6,6,6,6
        DB    6,6,6,6,5,5,5,5,5,5,5,5,5,5,5,5
        DB    5,5,5,5,4,4,4,4,4,4,4,4,4,4,4,4
        DB    4,4,4,4,4,4,4,4,4,4,4,4,3,3,3,3
        DB    3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3
        DB    3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3
        DB    3,3,3,3,3,3,3,3,3,3,3,2,2,2,2,2
        DB    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2
        DB    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2
        DB    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2
        DB    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2
        DB    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2
        DB    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2

; 道ばたの物（d = 0〜32）: てっぺんの y、葉の下の y、幅の半分、道の中心からの距離
obj_tab:
        DB    14,14,0,3
        DB    14,15,0,5
        DB    14,16,1,7
        DB    15,17,1,10
        DB    15,18,1,12
        DB    15,18,1,14
        DB    15,19,2,17
        DB    15,20,2,19
        DB    16,21,2,21
        DB    16,21,2,24
        DB    16,22,3,26
        DB    16,23,3,28
        DB    16,23,3,31
        DB    17,24,3,33
        DB    17,25,4,35
        DB    17,26,4,38
        DB    17,26,4,40
        DB    17,27,5,42
        DB    18,28,5,45
        DB    18,29,5,47
        DB    18,29,5,49
        DB    18,30,5,52
        DB    18,31,5,54
        DB    19,32,5,56
        DB    19,32,5,59
        DB    19,33,5,61
        DB    19,34,5,63
        DB    19,34,5,66
        DB    20,35,5,68
        DB    20,36,5,70
        DB    20,37,5,73
        DB    20,37,5,75
        DB    20,38,5,77

; ビルとゲート（d = 0〜32）: ビルの屋上の y、ビルの幅の半分、ゲートの柱のてっぺんの y、板の太さ
bld_tab:
        DB    13,1,13,1
        DB    13,1,13,1
        DB    13,1,13,1
        DB    13,1,13,1
        DB    12,1,13,1
        DB    12,1,13,1
        DB    12,1,13,1
        DB    12,1,13,1
        DB    12,1,13,2
        DB    12,1,13,2
        DB    11,2,13,2
        DB    11,2,12,2
        DB    11,2,12,2
        DB    11,2,12,2
        DB    11,2,12,2
        DB    11,3,12,2
        DB    11,3,12,3
        DB    10,3,12,3
        DB    10,3,12,3
        DB    10,3,12,3
        DB    10,4,12,3
        DB    10,4,12,3
        DB    10,4,12,3
        DB    10,4,12,3
        DB    9,4,12,4
        DB    9,5,12,4
        DB    9,5,12,4
        DB    9,5,12,4
        DB    9,5,12,4
        DB    9,5,12,4
        DB    9,6,11,4
        DB    8,6,11,4
        DB    8,6,11,5

; y の下位 3 ビット → その y から下を立てるマスク、その y から上を立てるマスク
top_mask:
        DB    0FFH,0FEH,0FCH,0F8H,0F0H,0E0H,0C0H,080H
bot_mask:
        DB    001H,003H,007H,00FH,01FH,03FH,07FH,0FFH
; 4 ビット → 1 ビットずつ 2 つにした 8 ビット（大きい字）
dbl_tab:
        DB    000H,003H,00CH,00FH,030H,033H,03CH,03FH,0C0H,0C3H,0CCH,0CFH,0F0H,0F3H,0FCH,0FFH
; 行 → 仮想画面の行の先頭
row_addr:
        DW    screen+0,screen+144,screen+288,screen+432,screen+576,screen+720

; 文字列（0 で終わる）
s_push: DB    "PUSH SPACE",0
s_logo: DB    "POKE RACER",0
s_hi: DB    "HI",0
s_select: DB    "SELECT YOUR CAR",0
s_car0: DB    "SPRINT",0
s_car1: DB    "GT-500",0
s_car2: DB    "TURBO-X",0
s_desc0: DB    "LIGHT AND AGILE",0
s_desc1: DB    "WELL BALANCED",0
s_desc2: DB    "FAST BUT SLIDES",0
s_bars: DB    "SPD     ACC     GRP",0
s_stage: DB    "STAGE ",0
s_st0: DB    "SEASIDE",0
s_st1: DB    "FOREST",0
s_st2: DB    "DESERT",0
s_st3: DB    "NIGHT CITY",0
s_st4: DB    "MOUNTAIN",0
s_st5: DB    "SNOW LAND",0
s_st6: DB    "SUNSET BAY",0
s_st7: DB    "GRAND PRIX",0
s_sub0: DB    "OCEAN BREEZE ROAD",0
s_sub1: DB    "DEEP GREEN PASS",0
s_sub2: DB    "SAND HIGHWAY",0
s_sub3: DB    "NEON STREETS",0
s_sub4: DB    "TWISTY PEAKS",0
s_sub5: DB    "WHITE TRAIL",0
s_sub6: DB    "GOLDEN COAST",0
s_sub7: DB    "FINAL CIRCUIT",0
s_go: DB    "GO!",0
s_check: DB    "CHECKPOINT",0
s_goal: DB    "GOAL!",0
s_timeup: DB    "TIME UP",0
s_game: DB    "GAME",0
s_over: DB    "OVER",0
s_clear: DB    "CLEAR!",0
s_turbo: DB    "TURBO!",0
s_plus5: DB    "+5 SEC",0
s_coin: DB    "+500",0
s_oil: DB    "OIL!",0
s_crash: DB    "CRASH!",0
s_left: DB    "TIME BONUS",0
s_pass: DB    "PASS BONUS",0
s_score: DB    "SCORE",0
s_congra: DB    "CONGRATULATIONS",0
s_allclr: DB    "ALL COURSES CLEAR!",0
s_record: DB    "NEW RECORD!",0
s_name: DB    "ENTER YOUR NAME",0
s_x100: DB    "*100",0
s_x200: DB    "*200",0
s_best: DB    "BEST 4",0
s_time: DB    "TIME",0
s_km: DB    "KM",0
s_sp2: DB    "  ",0             ; 点滅で消えている TIME の数
s_sp1 EQU   s_sp2+1             ; 知らせの前後の空白

; 曲: DW 高さ（0 は休み）, DB 長さ（約 8.2 ミリ秒の数）。長さ 0 で終わり
m_title:
        DW    421
        DB    12            ; C5
        DW    0
        DB    3
        DW    531
        DB    12            ; E5
        DW    0
        DB    3
        DW    631
        DB    12            ; G5
        DW    0
        DB    3
        DW    843
        DB    25            ; C6
        DW    0
        DB    4
        DW    631
        DB    12            ; G5
        DW    0
        DB    3
        DW    1062
        DB    25            ; E6
        DW    0
        DB    4
        DW    946
        DB    12            ; D6
        DW    0
        DB    3
        DW    843
        DB    12            ; C6
        DW    0
        DB    3
        DW    946
        DB    12            ; D6
        DW    0
        DB    3
        DW    1062
        DB    25            ; E6
        DW    0
        DB    4
        DW    1263
        DB    37            ; G6
        DW    0
        DB    7
        DW    0
        DB    15
        DW    709
        DB    12            ; A5
        DW    0
        DB    3
        DW    843
        DB    12            ; C6
        DW    0
        DB    3
        DW    1062
        DB    12            ; E6
        DW    0
        DB    3
        DW    1417
        DB    25            ; A6
        DW    0
        DB    4
        DW    1263
        DB    12            ; G6
        DW    0
        DB    3
        DW    1062
        DB    12            ; E6
        DW    0
        DB    3
        DW    946
        DB    12            ; D6
        DW    0
        DB    3
        DW    843
        DB    12            ; C6
        DW    0
        DB    3
        DW    946
        DB    25            ; D6
        DW    0
        DB    4
        DW    1062
        DB    12            ; E6
        DW    0
        DB    3
        DW    843
        DB    37            ; C6
        DW    0
        DB    7
        DW    0
        DB    15
        DW    421
        DB    12            ; C5
        DW    0
        DB    3
        DW    531
        DB    12            ; E5
        DW    0
        DB    3
        DW    631
        DB    12            ; G5
        DW    0
        DB    3
        DW    843
        DB    25            ; C6
        DW    0
        DB    4
        DW    631
        DB    12            ; G5
        DW    0
        DB    3
        DW    1062
        DB    25            ; E6
        DW    0
        DB    4
        DW    946
        DB    12            ; D6
        DW    0
        DB    3
        DW    843
        DB    12            ; C6
        DW    0
        DB    3
        DW    946
        DB    12            ; D6
        DW    0
        DB    3
        DW    1062
        DB    25            ; E6
        DW    0
        DB    4
        DW    1263
        DB    37            ; G6
        DW    0
        DB    7
        DW    0
        DB    15
        DW    709
        DB    12            ; A5
        DW    0
        DB    3
        DW    843
        DB    12            ; C6
        DW    0
        DB    3
        DW    1062
        DB    12            ; E6
        DW    0
        DB    3
        DW    1417
        DB    25            ; A6
        DW    0
        DB    4
        DW    1591
        DB    12            ; B6
        DW    0
        DB    3
        DW    1686
        DB    25            ; C7
        DW    0
        DB    4
        DW    1263
        DB    12            ; G6
        DW    0
        DB    3
        DW    1062
        DB    12            ; E6
        DW    0
        DB    3
        DW    1263
        DB    12            ; G6
        DW    0
        DB    3
        DW    1686
        DB    50            ; C7
        DW    0
        DB    8
        DW    0
        DB    58
        DW    0
        DB    0
m_start:
        DW    631
        DB    12            ; G5
        DW    0
        DB    3
        DW    843
        DB    12            ; C6
        DW    0
        DB    3
        DW    1062
        DB    12            ; E6
        DW    0
        DB    3
        DW    1263
        DB    25            ; G6
        DW    0
        DB    4
        DW    1062
        DB    12            ; E6
        DW    0
        DB    3
        DW    1263
        DB    50            ; G6
        DW    0
        DB    8
        DW    0
        DB    0
m_clear:
        DW    843
        DB    12            ; C6
        DW    0
        DB    3
        DW    1062
        DB    12            ; E6
        DW    0
        DB    3
        DW    1263
        DB    12            ; G6
        DW    0
        DB    3
        DW    1686
        DB    37            ; C7
        DW    0
        DB    7
        DW    0
        DB    15
        DW    1417
        DB    12            ; A6
        DW    0
        DB    3
        DW    1591
        DB    12            ; B6
        DW    0
        DB    3
        DW    1686
        DB    50            ; C7
        DW    0
        DB    8
        DW    0
        DB    0
m_over:
        DW    631
        DB    25            ; G5
        DW    0
        DB    4
        DW    562
        DB    25            ; F5
        DW    0
        DB    4
        DW    531
        DB    25            ; E5
        DW    0
        DB    4
        DW    473
        DB    25            ; D5
        DW    0
        DB    4
        DW    421
        DB    74            ; C5
        DW    0
        DB    14
        DW    0
        DB    0
m_hiscore:
        DW    1062
        DB    12            ; E6
        DW    0
        DB    3
        DW    1263
        DB    12            ; G6
        DW    0
        DB    3
        DW    1686
        DB    25            ; C7
        DW    0
        DB    4
        DW    1263
        DB    12            ; G6
        DW    0
        DB    3
        DW    1686
        DB    37            ; C7
        DW    0
        DB    7
        DW    0
        DB    0
m_ending:
        DW    843
        DB    25            ; C6
        DW    0
        DB    4
        DW    631
        DB    12            ; G5
        DW    0
        DB    3
        DW    843
        DB    12            ; C6
        DW    0
        DB    3
        DW    1062
        DB    25            ; E6
        DW    0
        DB    4
        DW    843
        DB    12            ; C6
        DW    0
        DB    3
        DW    1062
        DB    12            ; E6
        DW    0
        DB    3
        DW    1263
        DB    25            ; G6
        DW    0
        DB    4
        DW    1062
        DB    12            ; E6
        DW    0
        DB    3
        DW    1263
        DB    12            ; G6
        DW    0
        DB    3
        DW    1686
        DB    50            ; C7
        DW    0
        DB    8
        DW    0
        DB    15
        DW    1591
        DB    12            ; B6
        DW    0
        DB    3
        DW    1417
        DB    12            ; A6
        DW    0
        DB    3
        DW    1263
        DB    12            ; G6
        DW    0
        DB    3
        DW    1686
        DB    74            ; C7
        DW    0
        DB    14
        DW    0
        DB    0
