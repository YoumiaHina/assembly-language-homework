; 键盘、鼠标都把事件交给 Activate 或 HandleKey。弹窗打开时锁住棋盘。
; AH 是扫描码，AL 是字符。大小写字母都可用。
HandleKey PROC NEAR
    mov dirty,1
    cmp al,'A'
    jb KeyModeCheck
    cmp al,'Z'
    ja KeyModeCheck
    or al,20h
KeyModeCheck:
    cmp mode,0
    je KeyPlay
    cmp mode,5
    je ClosePanel
    cmp al,27
    je ClosePanel
    cmp mode,1
    je ChoosePromotion
    cmp al,'n'
    je ClosePanel
    cmp al,13
    je KeyYes
    cmp al,'y'
    jne KeyIgnore
KeyYes:
    cmp mode,2
    je KeyNew
    cmp mode,3
    je KeyLoad
    mov quitting,1
    ret
KeyNew:
    call NewGame
    ret
KeyLoad:
    call LoadGame
    ret
ClosePanel:
    mov mode,0
KeyIgnore:
    ret
ChoosePromotion:
    xor bx,bx
FindChoice:
    cmp al,promoKeys[bx]
    je ChoiceFound
    inc bx
    cmp bx,4
    jb FindChoice
    ret
ChoiceFound:
    mov al,promoTypes[bx]
    mov promote,al
    xor ax,ax
    mov al,selected
    mov si,ax
    mov al,cursorSq
    mov di,ax
    call CommitMove
    ret
KeyPlay:
    mov notice,0
    cmp al,27
    jne KeyAction
    cmp selected,NONE
    jne CancelKey
    mov mode,4
    ret
CancelKey:
    call Deselect
    ret
KeyAction:
    cmp al,'u'
    je KeyUndo
    cmp al,8
    je KeyUndo
    cmp al,'n'
    je AskNew
    cmp al,'l'
    je AskLoad
    cmp al,'s'
    je KeySave
    cmp al,'h'
    je KeyHelp
    cmp al,'?'
    je KeyHelp
    mov keyMode,1
    cmp al,13
    je KeyActivate
    cmp al,' '
    je KeyActivate
    mov al,cursorSq
    cmp ah,48h
    je MoveUp
    cmp ah,50h
    je MoveDown
    cmp ah,4Bh
    je MoveLeft
    cmp ah,4Dh
    je MoveRight
    ret
KeyActivate:
    call Activate
    ret
KeyUndo:
    call UndoMove
    ret
KeySave:
    call SaveGame
    ret
AskNew:
    mov mode,2
    ret
AskLoad:
    mov mode,3
    ret
KeyHelp:
    mov mode,5
    ret
MoveUp:
    sub al,8
    jmp short WrapRow
MoveDown:
    add al,8
WrapRow:
    and al,63
    mov cursorSq,al
    ret
MoveLeft:
    dec al
    jmp short WrapFile
MoveRight:
    inc al
WrapFile:
    and al,7
    and cursorSq,38h
    or cursorSq,al
    ret
HandleKey ENDP

PollMouse PROC NEAR
    cmp mouseOn,0
    je PollEnd
    mov ax,5                     ; 查询上次调用后按下的次数，避免漏掉快速单击
    mov bx,1                     ; 右键取消，按住不重复触发
    int 33h
    or bx,bx
    jz CheckLeft
    cmp mode,0
    jne MouseCancel
    call Deselect
    ret
MouseCancel:
    mov mode,0
    mov dirty,1
    ret
CheckLeft:
    mov ax,5
    xor bx,bx                    ; 左键，CX 和 DX 是按下时的坐标
    int 33h
    or bx,bx
    jz PollEnd
MousePoint:
    shr cx,1                     ; 13H 模式下鼠标驱动给出 0..639，屏幕只有 320 列
    mov mouseX,cx
    mov mouseY,dx
    call ClickAt
PollEnd:
    ret
PollMouse ENDP

; 棋盘左上角为 (14,10)，每格 22 像素。两次除法得到行列。
ClickAt PROC NEAR
    mov keyMode,0
    mov dirty,1
    mov cx,mouseX
    mov dx,mouseY
    cmp mode,0
    je ClickMain
    jmp ClickDialog
ClickMain:
    cmp cx,200
    jae PanelClick
    sub cx,14                    ; 减掉左边距，换算为棋盘内的横坐标
    cmp cx,176
    jae ClickEnd
    sub dx,10
    cmp dx,176
    jae ClickEnd
    mov ax,dx                    ; DX 已经减去棋盘的上边距
    mov bl,22                    ; 棋格宽高都是 22 像素
    div bl                       ; AX / BL，商 AL 是行号，余数 AH 不用
    mov bh,8
    mul bh                       ; 无符号乘法，AX = AL * BH
    mov dl,al                    ; 暂存 行号 * 8，防止下次除法覆盖 AL
    mov ax,cx
    div bl                       ; 横坐标除以 22，商 AL 是列号
    add dl,al                    ; 行号 * 8 + 列号 = 棋盘编号
    mov cursorSq,dl
    call Activate
ClickEnd:
    ret
PanelClick:
    sub cx,200
    cmp cx,112
    jae ClickEnd
    cmp cx,54
    jb PanelY
    cmp cx,58
    jb ClickEnd
PanelY:
    sub dx,141
    cmp dx,54
    jae ClickEnd
    mov ax,dx
    mov bl,18
    div bl
    cmp ah,16
    jae ClickEnd
    xor ah,ah
    shl ax,1
    cmp cx,58
    jb ButtonID
    inc ax
ButtonID:
    mov bx,ax
    mov al,btnAction[bx]
    call HandleKey
    ret
ClickDialog:
    cmp mode,5
    je ClickNo
    cmp mode,1
    je PromoClick
    sub dx,108
    cmp dx,22
    jae ClickEnd
    sub cx,75
    cmp cx,80
    jb ClickYes
    sub cx,90
    cmp cx,80
    jae ClickEnd
ClickNo:
    mov al,27
    call HandleKey
    ret
ClickYes:
    mov al,'y'
    call HandleKey
    ret
PromoClick:
    sub dx,87
    cmp dx,40
    jae ClickEnd
    sub cx,84
    cmp cx,152
    jae ClickEnd
    mov ax,cx
    mov bl,38
    div bl
    xor ah,ah
    mov bx,ax
    mov al,promoKeys[bx]
    call HandleKey
    ret
ClickAt ENDP
