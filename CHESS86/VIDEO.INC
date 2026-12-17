; 图形底层。先画在 FRAME 段，再一次复制到 A000H，避免边擦边画。
VideoOn PROC NEAR
    mov ax,0013h
    int 10h
    mov dx,03C8h                 ; 从 VGA 调色板的第 0 项开始装入
    xor al,al
    out dx,al
    inc dx
    mov si,OFFSET palette
    mov cx,32*3
PalLoop:
    lodsb
    out dx,al
    loop PalLoop
    mov ax,3533h
    int 21h                      ; 未安装鼠标驱动时仍可用键盘
    mov ax,es
    or ax,bx
    jz NoDriver
    xor ax,ax
    int 33h
    or ax,ax
    jz NoDriver
    mov mouseOn,1
    mov ax,7
    xor cx,cx
    mov dx,639
    int 33h
    mov ax,8
    xor cx,cx
    mov dx,199
    int 33h
    mov ax,4
    mov cx,386
    mov dx,193
    int 33h
    mov ax,1
    int 33h
NoDriver:
    ret
VideoOn ENDP

VideoOff PROC NEAR
    cmp mouseOn,0
    je RestoreText
    mov ax,2
    int 33h
RestoreText:
    mov ax,3
    int 10h
    ret
VideoOff ENDP

Present PROC NEAR
    cmp mouseOn,0
    je ShowFrame
    mov ax,2
    int 33h                       ; 暂时隐藏鼠标，避免留下旧光标
ShowFrame:
    push ds
    mov ax,FRAME
    mov ds,ax
    mov ax,0A000h
    mov es,ax
    xor si,si
    xor di,di
    mov cx,32000
    cld
    rep movsw
    pop ds
    cmp mouseOn,0
    je PresentEnd
    mov ax,1
    int 33h
PresentEnd:
    ret
Present ENDP

; 输入 AX=x、BX=y，输出 DI=y*320+x。13H 模式下每个像素占 1 字节。
PixelOffset PROC NEAR
    push dx
    mov di,ax
    mov ax,320
    mul bx
    add di,ax
    pop dx
    ret
PixelOffset ENDP

; AX、BX 给左上角，CX、DX 是宽高，drawCol 是色号。保留 SI、BP。
FillRect PROC NEAR
    call PixelOffset
    mov al,drawCol
    mov bx,320
    sub bx,cx
NextRow:
    push cx
    rep stosb
    pop cx
    add di,bx
    dec dx
    jnz NextRow
    ret
FillRect ENDP

; 宏只负责装入参数，真正的绘制在过程里完成。
Box MACRO px,py,wid,ht,tint
    mov ax,px
    mov bx,py
    mov cx,wid
    mov dx,ht
    mov drawCol,tint
    call FillRect
ENDM

; 零结尾字符串。SI 指向字符，bigType=1 时每个像素放大为 2x2。
DrawText PROC NEAR
    push si
    push bp
    call PixelOffset
    mov dl,drawCol
NextLetter:
    lodsb
    or al,al
    jz TextDone
    sub al,32
    mov bl,7
    mul bl
    mov bx,OFFSET font5
    add bx,ax
    push di
    mov bp,7
GlyphRow:
    mov ah,[bx]
    inc bx
    mov cx,5
    cmp bigType,0
    jne BigRow
SmallBit:
    shl ah,1
    jnc SkipSmall
    mov es:[di],dl
SkipSmall:
    inc di
    loop SmallBit
    add di,315
    jmp short GlyphNext
BigRow:
    shl ah,1
    jnc SkipBig
    mov es:[di],dl
    mov es:[di+1],dl
    mov es:[di+320],dl
    mov es:[di+321],dl
SkipBig:
    add di,2
    loop BigRow
    add di,630
GlyphNext:
    dec bp
    jnz GlyphRow
    pop di
    add di,6
    cmp bigType,0
    je NextLetter
    add di,6
    jmp NextLetter
TextDone:
    pop bp
    pop si
    ret
DrawText ENDP

WriteAt MACRO px,py,ink,strng
    push si
    mov ax,px
    mov bx,py
    mov drawCol,ink
    mov si,OFFSET strng
    call DrawText
    pop si
ENDM

; AL 是带颜色的棋子编号，drawX、drawY 是该格左上角。
Figure PROC NEAR
    push si
    mov figInk,10
    mov figFill,11
    mov figMid,12
    mov figLight,13
    test al,BLACK
    jz FigIndex
    mov figInk,14
    mov figFill,25
    mov figMid,17
    mov figLight,16
FigIndex:
    and ax,7
    dec ax
    mov bx,18*18
    mul bx
    mov si,OFFSET shapes
    add si,ax
    mov ax,drawX
    mov bx,drawY
    call PixelOffset
    add di,642                   ; 图案比棋格窄 4 像素，左右各留 2 像素
    mov dx,18
FigRow:
    mov cx,18
FigPixel:
    lodsb
    cmp al,'.'
    je SkipFig
    mov ah,figInk
    cmp al,'#'
    je PutFig
    mov ah,figFill
    cmp al,'F'
    je PutFig
    mov ah,figMid
    cmp al,'m'
    je PutFig
    mov ah,figLight
PutFig:
    mov es:[di],ah
SkipFig:
    inc di
    loop FigPixel
    add di,302
    dec dx
    jnz FigRow
    pop si
    ret
Figure ENDP

; 把 AX 中的非负数变成字符串，余数倒序出栈。
ToDecimal PROC NEAR
    mov di,OFFSET numBuf
    mov bx,10
    xor cx,cx
DecDivide:
    xor dx,dx
    div bx
    push dx
    inc cx
    or ax,ax
    jnz DecDivide
DecDigit:
    pop ax
    add al,'0'
    mov [di],al
    inc di
    loop DecDigit
    mov BYTE PTR [di],0
    ret
ToDecimal ENDP
