; 手工绘制的 18x18 点阵。每行是一行像素，用字符便于直接改图。
; . 透明，# 描边，F 主色，m 暗面，H 高光。两方使用不同调色表。
shapes LABEL BYTE
; 兵
    DB '..................'
    DB '..................'
    DB '.......####.......'
    DB '......#HHHH#......'
    DB '.....#HHFFFm#.....'
    DB '.....#HFFFFm#.....'
    DB '.....#FFFFmm#.....'
    DB '......#Fmmm#......'
    DB '......######......'
    DB '.....#HHFFFm#.....'
    DB '......#FFFm#......'
    DB '......#FFmm#......'
    DB '.....#FFFmmm#.....'
    DB '....#HHFFFFmm#....'
    DB '....##########....'
    DB '...#HHFFFFFFmm#...'
    DB '..#HFFFFFFFFmmm#..'
    DB '..##############..'
; 马
    DB '..................'
    DB '......##...##.....'
    DB '......#H###H#.....'
    DB '.....#HHHHFFm#....'
    DB '....#FFFFFmmFm#...'
    DB '...#FF#FFFFmmFm#..'
    DB '..#HFFFFFFFm#mm#..'
    DB '.#HFFFFFmFFm#mm#..'
    DB '.#FFm##mFFFmm#m#..'
    DB '..###.#FFFmmm###..'
    DB '.....#HFFFmmm#....'
    DB '....#HFFFFFmm#....'
    DB '....#HFFFFFFm#....'
    DB '....#FFFFFFmm#....'
    DB '....##########....'
    DB '...#HHFFFFFFmm#...'
    DB '..#HFFFFFFFFmmm#..'
    DB '..##############..'
; 象
    DB '........##........'
    DB '.......#HH#.......'
    DB '.......#Fm#.......'
    DB '......##HH##......'
    DB '.....#HHFF#m#.....'
    DB '....#HHFF#FFm#....'
    DB '....#HFF#FFFm#....'
    DB '....#HFFFFFFm#....'
    DB '.....#FFFFmm#.....'
    DB '......######......'
    DB '.....#HHFFFm#.....'
    DB '......#FFmm#......'
    DB '.....#FFFmmm#.....'
    DB '....#HFFFFFmm#....'
    DB '....##########....'
    DB '...#HHFFFFFFmm#...'
    DB '..#HFFFFFFFFmmm#..'
    DB '..##############..'
; 车
    DB '..................'
    DB '..####.####.####..'
    DB '..#HH#.#HH#.#HH#..'
    DB '..#HF###FF###Fm#..'
    DB '..#HFFFFFFFFFmm#..'
    DB '...#FFFFFFFFmm#...'
    DB '....##########....'
    DB '....#HHFFFFmm#....'
    DB '.....#HFFFFm#.....'
    DB '.....#HFFFFm#.....'
    DB '.....#HFFFFm#.....'
    DB '.....#HFFFmm#.....'
    DB '....#FFFFFFFF#....'
    DB '....#HFFFFFmm#....'
    DB '....##########....'
    DB '...#HHFFFFFFmm#...'
    DB '..#HFFFFFFFFmmm#..'
    DB '..##############..'
; 后
    DB '........##........'
    DB '...##..#HH#..##...'
    DB '..#HH#..##..#HH#..'
    DB '...##..#HF#..##...'
    DB '##.#H#.#FF#.#H#.##'
    DB '#H##HF#HFFF#FF##H#'
    DB '.#HHFFFFFFFFFFFm#.'
    DB '..#HFmFFFFFmFFm#..'
    DB '..#FFmFFmmFmFFm#..'
    DB '...#FFFFFFFFmm#...'
    DB '....##########....'
    DB '....#HHFFFFmm#....'
    DB '.....#FFFFmm#.....'
    DB '....#HFFFFFmm#....'
    DB '....##########....'
    DB '...#HHFFFFFFmm#...'
    DB '..#HFFFFFFFFmmm#..'
    DB '..##############..'
; 王
    DB '........##........'
    DB '.......#HH#.......'
    DB '.....###FF###.....'
    DB '.....#HHFFFm#.....'
    DB '.....###FF###.....'
    DB '...###.#Fm#.###...'
    DB '..#HHH#####HHHm#..'
    DB '.#HFFFFFFmFFFFmm#.'
    DB '.#HFFFFFFmFFFFmm#.'
    DB '..#HFFFFFmFFFmm#..'
    DB '...#FFFFFmFFmm#...'
    DB '....##########....'
    DB '....#HHFFFFmm#....'
    DB '....#FFFFFmmm#....'
    DB '....##########....'
    DB '...#HHFFFFFFmm#...'
    DB '..#HFFFFFFFFmmm#..'
    DB '..##############..'
; VGA 调色板，每个分量是 0 到 63 的数。编号从 0 开始。
palette LABEL BYTE
    DB 4,6,9    ; 0
    DB 7,11,15    ; 1
    DB 12,16,22    ; 2
    DB 24,32,36    ; 3
    DB 40,45,47    ; 4
    DB 61,60,55    ; 5
    DB 58,46,24    ; 6
    DB 24,52,41    ; 7
    DB 56,51,42    ; 8
    DB 20,33,34    ; 9
    DB 3,8,12    ; 10
    DB 63,60,49    ; 11
    DB 52,37,20    ; 12
    DB 63,63,60    ; 13
    DB 3,5,8    ; 14
    DB 63,62,54    ; 15，留给鼠标指针
    DB 21,28,34    ; 16
    DB 5,8,14    ; 17
    DB 61,51,24    ; 18
    DB 36,44,38    ; 19
    DB 58,50,32    ; 20
    DB 54,25,21    ; 21
    DB 8,18,20    ; 22
    DB 55,33,30    ; 23
    DB 31,58,51    ; 24
    DB 10,16,22    ; 25，黑色棋子的主色
    DB 29,21,15    ; 26
    DB 7,13,15    ; 27
    DB 53,46,34    ; 28
    DB 17,25,29    ; 29
    DB 24,46,37    ; 30
    DB 35,16,14    ; 31
; 自制 5x7 字体。按 ASCII 从空格排到 Z，每个字节高五位是一行。
font5 LABEL BYTE
    DB 0,0,0,0,0,0,0    ; 
    DB 32,32,32,32,32,0,32    ; !
    DB 0,0,0,0,0,0,0    ; 
    DB 80,80,248,80,248,80,80    ; #
    DB 0,0,0,0,0,0,0    ; 
    DB 0,0,0,0,0,0,0    ; 
    DB 0,0,0,0,0,0,0    ; 
    DB 0,0,0,0,0,0,0    ; 
    DB 0,0,0,0,0,0,0    ; 
    DB 0,0,0,0,0,0,0    ; 
    DB 0,0,0,0,0,0,0    ; 
    DB 0,32,32,248,32,32,0    ; +
    DB 0,0,0,0,0,0,0    ; 
    DB 0,0,0,112,0,0,0    ; -
    DB 0,0,0,0,0,96,96    ; .
    DB 8,8,16,32,64,128,128    ; /
    DB 112,136,152,168,200,136,112    ; 0
    DB 32,96,32,32,32,32,112    ; 1
    DB 112,136,8,16,32,64,248    ; 2
    DB 240,8,8,112,8,8,240    ; 3
    DB 16,48,80,144,248,16,16    ; 4
    DB 248,128,128,240,8,8,240    ; 5
    DB 48,64,128,240,136,136,112    ; 6
    DB 248,8,16,32,64,64,64    ; 7
    DB 112,136,136,112,136,136,112    ; 8
    DB 112,136,136,120,8,16,96    ; 9
    DB 0,32,32,0,32,32,0    ; :
    DB 0,0,0,0,0,0,0    ; 
    DB 8,16,32,64,32,16,8    ; <
    DB 0,0,248,0,248,0,0    ; =
    DB 128,64,32,16,32,64,128    ; >
    DB 112,136,8,16,32,0,32    ; ?
    DB 0,0,0,0,0,0,0    ; 
    DB 112,136,136,248,136,136,136    ; A
    DB 240,136,136,240,136,136,240    ; B
    DB 120,128,128,128,128,128,120    ; C
    DB 240,136,136,136,136,136,240    ; D
    DB 248,128,128,240,128,128,248    ; E
    DB 248,128,128,240,128,128,128    ; F
    DB 120,128,128,184,136,136,120    ; G
    DB 136,136,136,248,136,136,136    ; H
    DB 112,32,32,32,32,32,112    ; I
    DB 56,16,16,16,144,144,96    ; J
    DB 136,144,160,192,160,144,136    ; K
    DB 128,128,128,128,128,128,248    ; L
    DB 136,216,168,168,136,136,136    ; M
    DB 136,200,168,152,136,136,136    ; N
    DB 112,136,136,136,136,136,112    ; O
    DB 240,136,136,240,128,128,128    ; P
    DB 112,136,136,136,168,144,104    ; Q
    DB 240,136,136,240,160,144,136    ; R
    DB 120,128,128,112,8,8,240    ; S
    DB 248,32,32,32,32,32,32    ; T
    DB 136,136,136,136,136,136,112    ; U
    DB 136,136,136,136,136,80,32    ; V
    DB 136,136,136,168,168,168,80    ; W
    DB 136,136,80,32,80,136,136    ; X
    DB 136,136,80,32,32,32,32    ; Y
    DB 248,8,16,32,64,128,248    ; Z
bigType DB 0
letter DB 0,0
txtName DB 'CHESS',0
txt86 DB '86',0
txtWhite DB 'WHITE TO MOVE',0
txtBlack DB 'BLACK TO MOVE',0
txtCheck DB 'CHECK',0
txtMate DB 'CHECKMATE',0
txtStale DB 'STALEMATE',0
txtDraw DB 'MATERIAL DRAW',0
txtWinW DB 'WHITE WINS',0
txtWinB DB 'BLACK WINS',0
txtQuiet DB 'CHOOSE A PIECE',0
txtPicked DB 'PICK A TARGET',0
txtIllegal DB 'ILLEGAL MOVE',0
txtEmpty DB 'NO MOVES YET',0
txtUndone DB 'MOVE UNDONE',0
txtSaved DB 'GAME SAVED',0
txtLoaded DB 'GAME LOADED',0
txtFileFail DB 'FILE ERROR',0
feedback DW OFFSET txtQuiet,OFFSET txtIllegal,OFFSET txtEmpty,OFFSET txtUndone
         DW OFFSET txtSaved,OFFSET txtLoaded,OFFSET txtFileFail
txtTime DB 'TIME',0
txtMove DB 'MOVE',0
txtLast DB 'LAST',0
txtOut DB 'TAKEN',0
txtUndo DB 'U UNDO',0
txtNew DB 'N NEW',0
txtSave DB 'S SAVE',0
txtLoad DB 'L LOAD',0
txtHelp DB 'H HELP',0
txtExit DB 'ESC EXIT',0
txtStart DB 'START A NEW GAME?',0
txtRead DB 'LOAD SAVED GAME?',0
txtQuit DB 'LEAVE CHESS 86?',0
txtYes DB 'Y  YES',0
txtNo DB 'N  NO',0
txtWarn DB 'UNSAVED MOVES WILL BE LOST',0
txtPromo DB 'PROMOTE PAWN',0
txtCancel DB 'ESC TO CANCEL',0
txtGuide DB 'HOW TO PLAY',0
help1 DB 'CLICK OR USE ARROWS AND ENTER',0
help2 DB 'RIGHT CLICK OR ESC    DESELECT',0
help3 DB 'DOT  MOVE       RED  CAPTURE',0
help4 DB 'U  UNDO         N  NEW GAME',0
help5 DB 'S  SAVE         L  LOAD GAME',0
help6 DB 'CASTLE BY MOVING THE KING TWO FILES',0
help7 DB 'CLICK OR PRESS ANY KEY TO RETURN',0
takenWhite DB 16 DUP (0)
takenBlack DB 16 DUP (0)
