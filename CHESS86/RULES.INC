; 规则层。入口 LegalMove 接收 SI=起点、DI=终点，返回 AL=1 或 0。
; 每个查询都保留 SI、DI，方便外层继续遍历棋盘。其余通用寄存器可被改写。

; 计算横纵距离和滑行步长。向下加 8，向右加 1，右下加 9。
Distances PROC NEAR
    mov ax,di
    mov bx,si
    and al,7                     ; 取编号的低三位，等同于除以 8 的余数
    and bl,7
    sub al,bl                    ; 终点列减起点列，负数表示向左
    mov dx,0
    jz DxDone
    mov dx,1
    jns DxDone
    neg al
    neg dx
DxDone:
    mov xDist,al
    mov ax,di
    mov bx,si
    and al,38h                   ; 00111000B 只保留编号的行号部分
    and bl,38h
    sub al,bl
    jz DyDone
    js GoingUp
    add dx,8
    jmp short DyDone
GoingUp:
    neg al
    sub dx,8
DyDone:
    mov cl,3
    shr al,cl
    mov yDist,al
    mov rayStep,dx
    ret
Distances ENDP

; 这里判断“攻击范围”，不递归调用 LegalMove。兵斜攻，王只攻相邻格。
; 调用者已经排除起终点相同的情况。
Attacks PROC NEAR
    call Distances
    mov al,board[si]
    and al,7
    cmp al,PAWN
    je AttackPawn
    cmp al,KNIGHT
    je AttackKnight
    cmp al,KING
    je AttackKing
    cmp al,BISHOP
    je Diagonal
    cmp al,ROOK
    je Straight
    cmp al,QUEEN
    jne AttackNo
    mov al,xDist
    cmp al,yDist
    je TraceRay
Straight:
    cmp xDist,0
    je TraceRay
    cmp yDist,0
    jne AttackNo
    jmp short TraceRay
Diagonal:
    mov al,xDist
    cmp al,yDist
    jne AttackNo
TraceRay:
    mov bx,si
RayNext:
    add bx,rayStep
    cmp bx,di
    je AttackYes
    cmp board[bx],0
    je RayNext                   ; 只检查起点和终点之间的格子
    jmp short AttackNo
AttackKnight:
    mov al,xDist
    mul yDist                    ; 两个非负整数的积为 2，只可能是 1x2 或 2x1
    cmp ax,2
    je AttackYes
    jmp short AttackNo
AttackKing:
    cmp xDist,1
    ja AttackNo
    cmp yDist,1
    jbe AttackYes
    jmp short AttackNo
AttackPawn:
    cmp xDist,1
    jne AttackNo
    cmp yDist,1
    jne AttackNo
    test board[si],BLACK
    jnz BlackAttack
    cmp di,si
    jb AttackYes
    jmp short AttackNo
BlackAttack:
    cmp di,si
    ja AttackYes
AttackNo:
    xor al,al
    ret
AttackYes:
    mov al,1
    ret
Attacks ENDP

; 找到当前行棋方的王，再看对方有无棋子攻击它。找不到王视为非法。
InCheck PROC NEAR
    push si
    push di
    mov al,turn
    or al,KING
    xor di,di
FindKing:
    cmp board[di],al
    je ScanThreats
    inc di
    cmp di,64
    jb FindKing
    mov al,1
    jmp short ThreatDone
ScanThreats:
    xor si,si
ThreatLoop:
    mov al,board[si]
    or al,al
    jz NextThreat
    xor al,turn
    test al,BLACK
    jz NextThreat
    call Attacks
    or al,al
    jnz ThreatDone
NextThreat:
    inc si
    cmp si,64
    jb ThreatLoop
    xor al,al
ThreatDone:
    pop di
    pop si
    ret
InCheck ENDP

; 兵只能向前直走，斜线只用于吃子。起始行可以跨两格，途中必须为空。
PawnMove PROC NEAR
    cmp board[di],0
    jne PawnCapture
    mov ax,di
    cmp al,epSquare
    je PawnEp
    mov bx,si
    mov dx,8
    cmp turn,BLACK
    je PawnStep
    neg dx
PawnStep:
    add bx,dx
    cmp bx,di
    je PawnGood
    cmp bx,64
    jae PawnBad
    cmp board[bx],0
    jne PawnBad
    add bx,dx
    cmp bx,di
    jne PawnBad
    mov ax,si
    and al,38h
    cmp turn,BLACK
    je BlackStart
    cmp al,48
    je PawnGood
    jmp short PawnBad
BlackStart:
    cmp al,8
    je PawnGood
    jmp short PawnBad
PawnEp:
    mov bx,di
    add bx,8
    cmp turn,WHITE
    je EpCheck
    sub bx,16
EpCheck:
    cmp bx,64
    jae PawnBad
    mov al,turn
    xor al,BLACK
    or al,PAWN
    cmp board[bx],al
    jne PawnBad
PawnCapture:
    call Attacks
    ret
PawnGood:
    mov al,1
    ret
PawnBad:
    xor al,al
    ret
PawnMove ENDP

; 易位还要检查起点和经过格是否受攻，终点交给统一的试走检查。
CastleOK PROC NEAR
    mov bx,60
    mov al,1
    cmp turn,WHITE
    je CastleSide
    mov bx,4
    mov al,4
CastleSide:
    cmp si,bx
    jne CastleBad
    mov dx,1
    cmp di,si
    ja CastleRight
    shl al,1
    neg dx
    sub bx,4
    cmp board[bx+1],0            ; 长易位还要保证 b 线没有阻挡
    jne CastleBad
    jmp short CastleRook
CastleRight:
    add bx,3
CastleRook:
    test rights,al
    jz CastleBad
    mov al,turn
    or al,ROOK
    cmp board[bx],al
    jne CastleBad
    mov bx,si
    add bx,dx
    cmp board[bx],0
    jne CastleBad
    cmp board[di],0
    jne CastleBad
    mov midSq,bx
    call InCheck
    or al,al
    jnz CastleBad
    mov bx,midSq
    mov al,board[si]
    mov board[si],0
    mov board[bx],al
    call InCheck
    mov bx,midSq
    mov ah,board[bx]
    mov board[si],ah
    mov board[bx],0
    xor al,1
    ret
CastleBad:
    xor al,al
    ret
CastleOK ENDP

; 试走和正式走棋共用这段代码。只修改 64 格和临时变量 victim。
; 不在这里切换行棋方，否则 InCheck 会检查错误的一方。
MovePieces PROC NEAR
    mov al,board[di]
    mov victim,al
    mov al,board[si]
    mov board[si],0
    mov board[di],al
    and al,7
    cmp al,PAWN
    je MovePawn
    cmp al,KING
    jne PiecesDone
    mov ax,di
    sub ax,si
    cmp ax,2
    je ShortCastle
    cmp ax,-2
    jne PiecesDone
    mov al,board[si-4]           ; 长易位 a 线车到 d 线
    mov board[si-1],al
    mov board[si-4],0
    ret
ShortCastle:
    mov al,board[si+3]           ; 短易位 h 线车到 f 线
    mov board[si+1],al
    mov board[si+3],0
    ret
MovePawn:
    mov ax,di
    cmp al,epSquare
    jne MaybePromote
    mov bx,di
    add bx,8
    cmp turn,WHITE
    je EpRemove
    sub bx,16
EpRemove:
    mov al,board[bx]             ; 吃过路兵时被吃子不在目标格
    mov victim,al
    mov board[bx],0
MaybePromote:
    cmp di,8
    jb DoPromote
    cmp di,56
    jb PiecesDone
DoPromote:
    mov al,promote
    or al,turn
    mov board[di],al
PiecesDone:
    ret
MovePieces ENDP

; 只备份棋盘。MOVSW 一次复制两个字节，所以循环 32 次。
CopyGrid MACRO fromBuf,toBuf
    push es
    push si
    push di
    push ds
    pop es
    mov si,OFFSET fromBuf
    mov di,OFFSET toBuf
    mov cx,32
    cld
    rep movsw
    pop di
    pop si
    pop es
ENDM

LegalMove PROC NEAR
    cmp si,64
    jae Illegal                  ; 无符号比较，编号大于等于 64 就越界
    cmp di,64
    jae Illegal
    cmp si,di
    je Illegal
    mov al,board[si]             ; 从第 SI 个格子读出一个字节
    or al,al                     ; 值不变，若为 0，处理器将 ZF 置为 1
    jz Illegal                   ; 起点没有棋子
    xor al,turn                  ; 棋子和行棋方同色，异或后最高位为 0
    test al,BLACK                ; 只检查最高位，不改写 AL
    jnz Illegal                  ; 最高位为 1，选中了对手的子
    mov al,board[di]
    or al,al
    jz JudgeType
    xor al,turn
    test al,BLACK
    jz Illegal                   ; 不能吃己方棋子，也不能直接吃掉对方的王
    and al,7
    cmp al,KING
    je Illegal
JudgeType:
    mov al,board[si]
    and al,7
    cmp al,PAWN
    je JudgePawn
    cmp al,KING
    jne JudgeNormal
    call Distances
    cmp yDist,0
    jne JudgeNormal
    cmp xDist,2
    jne JudgeNormal
    call CastleOK
    jmp short JudgeResult
JudgePawn:
    call PawnMove
    jmp short JudgeResult
JudgeNormal:
    call Attacks
JudgeResult:
    or al,al
    jnz TryMove
Illegal:
    xor al,al
    ret
TryMove:
    CopyGrid board,trial         ; 先把原局面复制到临时数组
    call MovePieces              ; 在原数组上走一步
    call InCheck                 ; AL=1 表示己方王受到攻击
    CopyGrid trial,board         ; 无论是否合法都还原，宏不会改 AL
    xor al,1                     ; 被将军为 1，取反后才是“合法”
    ret
LegalMove ENDP

; 只要找到一种合法应对就返回，不必枚举完所有应对。
AnyMove PROC NEAR
    xor si,si
AnySource:
    mov al,board[si]
    or al,al
    jz AnyNext
    xor al,turn
    test al,BLACK
    jnz AnyNext
    xor di,di
AnyTarget:
    call LegalMove
    or al,al
    jnz AnyDone
    inc di
    cmp di,64
    jb AnyTarget
AnyNext:
    inc si
    cmp si,64
    jb AnySource
    xor al,al
AnyDone:
    ret
AnyMove ENDP
