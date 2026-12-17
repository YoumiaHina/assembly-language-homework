; 棋局管理。只有 CommitMove 才把试走变为正式的一手。
NewGame PROC NEAR
    push ds
    pop es
    cld
    mov di,OFFSET board
    xor ax,ax
    mov cx,POSLEN
    rep stosb
    CopyGrid initial,board
    mov rights,15
    mov epSquare,NONE
    mov lastFrom,NONE
    mov lastTo,NONE
    mov undoN,0
    mov cursorSq,52
    mov status,0
    mov notice,0
    call Deselect
    call ResetClock
    ret
NewGame ENDP

Deselect PROC NEAR
    mov selected,NONE
    mov promote,QUEEN
    mov mode,0
    mov dirty,1
    ret
Deselect ENDP

; 保存走棋前的快照。达到上限时只丢掉最早的一手。
Remember PROC NEAR
    push si
    push di
    push ds
    pop es
    cld
    cmp undoN,MAXUNDO
    jb HistorySpace
    mov si,OFFSET history + POSLEN
    mov di,OFFSET history
    mov cx,(MAXUNDO-1)*POSLEN
    rep movsb
    dec undoN
HistorySpace:
    mov ax,POSLEN                ; 一份快照是 104 字节
    mul undoN                    ; 已有快照数乘以每份的长度
    mov di,OFFSET history
    add di,ax                    ; DI 指向下一个可用位置
    mov si,OFFSET board
    mov cx,POSLEN
    rep movsb
    inc undoN
    pop di
    pop si
    ret
Remember ENDP

UndoMove PROC NEAR
    call Deselect
    mov notice,2
    cmp undoN,0
    je UndoEnd
    mov al,lastFrom
    mov cursorSq,al
    dec undoN
    mov ax,POSLEN
    mul undoN
    mov si,OFFSET history
    add si,ax
    mov di,OFFSET board
    push ds
    pop es
    mov cx,POSLEN
    cld
    rep movsb
    call UpdateStatus
    call ResetClock
    mov notice,3
UndoEnd:
    ret
UndoMove ENDP

; 输入 SI、DI 必须已经通过 LegalMove。升变之前先由用户选定 promote。
CommitMove PROC NEAR
    call Remember
    call MovePieces
    mov al,homeMask[si]
    and al,homeMask[di]          ; 王离开、车离开或角上的车被吃，都可能取消易位权
    and rights,al
    mov epSquare,NONE
    mov al,board[di]
    and al,7
    cmp al,PAWN
    jne RecordMove
    mov ax,si
    sub ax,di
    cmp ax,16
    je SetEp
    cmp ax,-16
    jne RecordMove
SetEp:
    mov ax,si
    add ax,di
    shr ax,1
    mov epSquare,al              ; 两格兵的起终点取平均，得到越过的格子
RecordMove:
    cmp victim,0
    je SetLast
    xor bx,bx
    mov bl,nTaken
    cmp bl,30
    jae SetLast
    mov al,victim
    mov taken[bx],al
    inc nTaken
SetLast:
    mov ax,si
    mov lastFrom,al
    mov ax,di
    mov lastTo,al
    mov cursorSq,al
    inc plyNo
    xor turn,BLACK               ; 与 80H 异或，白 00H 与黑 80H 相互切换
    mov notice,0
    call Deselect
    call UpdateStatus
    ret
CommitMove ENDP

; 无合法着法时，被将军就是将死，未被将军就是逼和。
UpdateStatus PROC NEAR
    call InCheck
    mov status,al
    call AnyMove
    or al,al
    jnz TestMaterial
    mov al,3
    sub al,status                ; 3 - 1 = 2 将死，3 - 0 = 3 逼和
    mov status,al
    ret
TestMaterial:
    ; 常见死局。仅剩双王，或双王加单马，或只有同色格上的象。
    xor bx,bx
    xor dx,dx                    ; DL 记录马的数目，DH 记录象所在格的颜色
MatLoop:
    mov al,board[bx]
    and al,7
    jz NextMat
    cmp al,KING
    je NextMat
    cmp al,KNIGHT
    jne TestBishop
    inc dl
    cmp dx,1
    ja MatReturn
    jmp short NextMat
TestBishop:
    cmp al,BISHOP
    jne MatReturn
    or dl,dl
    jnz MatReturn
    mov ax,bx
    mov cl,3
    shr al,cl
    xor al,bl
    and al,1
    inc al
    or dh,al
    cmp dh,3
    je MatReturn
NextMat:
    inc bx
    cmp bx,64
    jb MatLoop
    mov status,4
MatReturn:
    ret
UpdateStatus ENDP

; 鼠标和键盘共用同一个落点入口。cursorSq 是点击或回车所在的格。
Activate PROC NEAR
    mov dirty,1
    mov notice,0
    cmp status,2
    jae ActDone
    xor bx,bx
    mov bl,cursorSq
    cmp selected,bl
    je ActCancel
    mov al,board[bx]
    or al,al
    jz ActTarget
    xor al,turn
    test al,BLACK
    jnz ActTarget
    mov selected,bl              ; 记住选中的格子
    mov si,bx                    ; SI 一直保存起点
    xor di,di                    ; DI 从第 0 格开始试
MarkTargets:
    call LegalMove
    mov targets[di],al           ; 把返回的 0 或 1 记入提示表
    inc di                       ; 换下一个终点
    cmp di,64
    jb MarkTargets
    ret
ActCancel:
    call Deselect
    ret
ActTarget:
    cmp selected,NONE
    je ActDone
    cmp targets[bx],0            ; 第二次点击直接复用上一次计算的合法性
    je ActBad
    mov di,bx
    xor ax,ax
    mov al,selected
    mov si,ax
    mov al,board[si]
    and al,7
    cmp al,PAWN
    jne ActCommit
    cmp di,8
    jb ActPromo
    cmp di,56
    jae ActPromo
ActCommit:
    call CommitMove
ActDone:
    ret
ActPromo:
    mov mode,1                   ; 等待选择后、车、象或马，暂时不改棋盘
    ret
ActBad:
    mov notice,1
    ret
Activate ENDP

; BIOS 的 CX:DX 是午夜起的计时滴答。约 18.21 个滴答为一秒。
ResetClock PROC NEAR
    xor ah,ah
    int 1Ah
    mov prevTick,dx
    mov prevDayHi,cx
    mov fraction,0
    ret
ResetClock ENDP

TickClock PROC NEAR
    xor ah,ah
    int 1Ah
    mov bx,dx
    sub bx,prevTick
    mov prevTick,dx
    cmp cx,prevDayHi
    jae NormalTime
    add bx,00B0h                 ; 跨过午夜，补上一天 1800B0H 的低字
NormalTime:
    mov prevDayHi,cx
    or bx,bx
    jz TickEnd
    cmp mode,2
    jae TickEnd
    cmp status,2
    jae TickEnd
    cmp elapsed,5999
    jae TickEnd
    cmp bx,600
    ja TickEnd
    mov ax,100
    mul bx
    add fraction,ax
TickMore:
    cmp fraction,1821
    jb TickEnd
    sub fraction,1821
    inc elapsed
    mov dirty,1
    cmp elapsed,5999
    jb TickMore
TickEnd:
    ret
TickClock ENDP
