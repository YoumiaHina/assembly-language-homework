; 格子编号从左上角 a8=0 到右下角 h1=63。编号=行*8+列。
; 第 7 位为颜色，低 3 位为种类。0 专指空格。白方先走。
WHITE   EQU 0
BLACK   EQU 80h
PAWN    EQU 1
KNIGHT  EQU 2
BISHOP  EQU 3
ROOK    EQU 4
QUEEN   EQU 5
KING    EQU 6
NONE    EQU 0FFh
MAXUNDO EQU 256

initial DB 84h,82h,83h,85h,86h,83h,82h,84h
        DB 8 DUP (81h),32 DUP (0),8 DUP (1)
        DB 4,2,3,5,6,3,2,4
; 从 board 到 posEnd 是一个完整快照，改变字段后长度由汇编器重算。
saveMark DB 'C86',1
undoN    DW 0
board    DB 64 DUP (0)
turn     DB WHITE
rights   DB 0Fh                 ; 低四位分别是白短、白长、黑短、黑长易位权
epSquare DB NONE                ; 上一步两格兵越过的格子，限下一手使用
lastFrom DB NONE
lastTo   DB NONE
nTaken   DB 0
taken    DB 30 DUP (0)          ; 被吃掉的子，按时间顺序
plyNo    DW 0                   ; 白或黑走一次算一手
elapsed  DW 0                   ; 已用秒数，悔棋和读档都会恢复
posEnd   LABEL BYTE
POSLEN   EQU posEnd - board
history  DB (MAXUNDO * POSLEN) DUP (?)
HEADERLEN EQU history - saveMark
trial    DB 64 DUP (0)          ; 试走只改棋盘，不消耗易位权，也不写历史
xDist    DB 0
yDist    DB 0
rayStep  DW 0
midSq    DW 0
promote  DB QUEEN
victim   DB 0
homeMask DB 7,15,15,15,3,15,15,11
         DB 48 DUP (15)
         DB 13,15,15,15,12,15,15,14
; 选中状态和提示不是棋局的一部分。撤销后重新计算。
selected DB NONE
cursorSq DB 52                  ; 键盘从 e2 开始
keyMode  DB 0
targets  DB 64 DUP (0)
status   DB 0                   ; 0 普通，1 将军，2 将死，3 逼和，4 子力不足
mode     DB 0                   ; 0 下棋，1 升变，2 新局，3 读档，4 退出，5 帮助
notice   DB 0                   ; 右侧的临时操作反馈
dirty    DB 1
quitting DB 0
mouseOn  DB 0
mouseX   DW 0
mouseY   DW 0
prevTick DW 0
prevDayHi DW 0
fraction DW 0
saveName DB 'CHESS86.SAV',0
fileSize DW 0
digest   DW 0
; 下面是绘图用的临时变量
drawCol DB 0
drawX DW 0
drawY DW 0
sqBG DB 0
figInk DB 0
figFill DB 0
figMid DB 0
figLight DB 0
numBuf DB 6 DUP (0)
clockText DB '00:00',0
lastText DB 'E2 - E4',0
btnAction DB 'unslh',27
promoKeys DB 'qrbn'
promoTypes DB QUEEN,ROOK,BISHOP,KNIGHT
pieceChars DB ' PNBRQK'
fileNames DB 'ABCDEFGH'
