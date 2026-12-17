; 绘制顺序是背景、棋盘、侧栏、对话框。dirty=1 时才重画。
Paint PROC NEAR
    mov ax,FRAME
    mov es,ax
    cld
    xor di,di
    xor ax,ax
    mov cx,32000
    rep stosw
    call DrawBoard
    call Sidebar
    cmp mode,0
    je PaintEnd
    call Dialog
PaintEnd:
    call Present
    mov dirty,0
    ret
Paint ENDP

DrawBoard PROC NEAR
    Box 11,7,182,182,3
    Box 12,8,180,180,0
    xor si,si
    mov drawY,10
BoardRow:
    mov drawX,14
BoardCell:
    call Tile
    add drawX,22
    inc si
    test si,7
    jnz BoardCell
    add drawY,22
    cmp si,64
    jb BoardRow
    xor si,si
    mov drawX,23
    mov drawY,18
CoordLoop:
    mov al,fileNames[si]
    mov letter,al
    WriteAt drawX,191,4,letter
    mov ax,si
    neg al
    add al,'8'
    mov letter,al
    WriteAt 3,drawY,4,letter
    add drawX,22
    add drawY,22
    inc si
    cmp si,8
    jb CoordLoop
    ret
DrawBoard ENDP

; SI=格子编号。行列奇偶相同则浅色，否则深色。
Tile PROC NEAR
    mov ax,si
    mov cl,3
    shr ax,cl
    xor ax,si
    and al,1
    add al,8
    mov sqBG,al
    mov ax,si
    cmp al,lastFrom
    je LastColor
    cmp al,lastTo
    jne TileCheck
LastColor:
    add sqBG,11
TileCheck:
    cmp status,1
    je KingTint
    cmp status,2
    jne TileSelect
KingTint:
    mov ah,turn
    or ah,KING
    cmp board[si],ah
    jne TileSelect
    mov sqBG,21
TileSelect:
    cmp al,selected
    jne TileFill
    mov sqBG,18
TileFill:
    mov bx,drawY
    mov cx,22
    mov dx,22
    mov al,sqBG
    mov drawCol,al
    mov ax,drawX
    call FillRect
    mov al,board[si]
    or al,al
    jz TileHint
    call Figure
TileHint:
    cmp selected,NONE
    je TileCursor
    cmp targets[si],0
    je TileCursor
    cmp board[si],0
    jne CaptureMark
    mov ax,drawX
    mov bx,drawY
    call PixelOffset
    add di,2889
    mov ax,1616h
    mov es:[di],ax
    mov es:[di+320],ax
    mov es:[di+640],ax
    mov es:[di+960],ax
    mov es:[di+2],ax
    mov es:[di+322],ax
    mov es:[di+642],ax
    mov es:[di+962],ax
    mov WORD PTR es:[di+321],1818h
    mov WORD PTR es:[di+641],1818h
    jmp short TileCursor
CaptureMark:
    mov al,31
    call Outline
TileCursor:
    cmp keyMode,0
    je TileDone
    mov ax,si
    cmp al,cursorSq
    jne TileDone
    mov al,13
    call Outline
TileDone:
    ret
Tile ENDP

; 用指定颜色描出一格的四条边。
Outline PROC NEAR
    mov drawCol,al
    mov ax,drawX
    mov bx,drawY
    call PixelOffset
    mov al,drawCol
    mov bx,di
    mov cx,22
    rep stosb
    mov di,bx
    mov cx,20
Vertical:
    add di,320
    mov es:[di],al
    mov es:[di+21],al
    loop Vertical
    add di,320
    mov cx,22
    rep stosb
    ret
Outline ENDP

Sidebar PROC NEAR
    mov bigType,1
    WriteAt 201,9,5,txtName
    WriteAt 265,9,6,txt86
    mov bigType,0
    Box 294,10,5,5,6
    Box 301,17,5,5,6
    Box 301,10,5,5,2
    Box 294,17,5,5,2
    Box 200,30,112,30,1
    Box 200,30,3,30,7
    call ShowStatus
    call Statistics
    call ShowCaptured
    call Buttons
    ret
Sidebar ENDP

ShowStatus PROC NEAR
    mov si,OFFSET txtWhite
    cmp turn,WHITE
    je EndTest
    mov si,OFFSET txtBlack
EndTest:
    cmp status,2
    jb TurnName
    je Winner
    mov si,OFFSET txtStale
    cmp status,3
    je TurnName
    mov si,OFFSET txtDraw
    jmp short TurnName
Winner:
    mov si,OFFSET txtWinB
    cmp turn,WHITE
    je TurnName
    mov si,OFFSET txtWinW
TurnName:
    mov drawCol,5
    mov ax,210
    mov bx,35
    call DrawText
    cmp notice,4
    jb CheckText
    mov drawCol,7
    jmp short ShowNotice
CheckText:
    mov drawCol,7
    mov si,OFFSET txtMate
    cmp status,2
    je SecondLine
    mov drawCol,23
    mov si,OFFSET txtCheck
    cmp status,1
    je SecondLine
    mov drawCol,4
    mov si,OFFSET txtUndo
    cmp status,3
    jae SecondLine
    mov si,OFFSET txtPicked
    cmp notice,0
    jne ShowNotice
    cmp selected,NONE
    jne SecondLine
ShowNotice:
    xor bx,bx
    mov bl,notice
    shl bx,1
    mov si,feedback[bx]
    cmp notice,1
    je RedNotice
    cmp notice,6
    jne SecondLine
RedNotice:
    mov drawCol,23
SecondLine:
    mov ax,210
    mov bx,48
    call DrawText
    ret
ShowStatus ENDP

; AX 小于 100，转换成十位在 AL、个位在 AH 的两个字符。
TwoDigits PROC NEAR
    mov bl,10
    div bl
    add ax,3030h
    ret
TwoDigits ENDP

; AL 是 0..63 的格子编号，将坐标写到 DS:DI。
ChessName PROC NEAR
    mov ah,al
    and al,7
    add al,'A'
    mov [di],al
    mov cl,3
    shr ah,cl
    mov al,'8'
    sub al,ah
    mov [di+1],al
    ret
ChessName ENDP

Statistics PROC NEAR
    WriteAt 202,68,4,txtTime
    WriteAt 262,68,4,txtMove
    mov ax,elapsed
    xor dx,dx
    mov bx,60
    div bx
    call TwoDigits
    mov WORD PTR clockText,ax
    mov ax,dx
    call TwoDigits
    mov WORD PTR clockText+3,ax
    WriteAt 202,79,5,clockText
    mov ax,plyNo
    cmp status,2
    jb ShowMoveNo
    or ax,ax
    jz ShowMoveNo
    dec ax
ShowMoveNo:
    shr ax,1
    inc ax
    call ToDecimal
    WriteAt 262,79,5,numBuf
    Box 200,91,112,1,2
    WriteAt 202,98,4,txtLast
    cmp lastFrom,NONE
    je NoLast
    mov al,lastFrom
    mov di,OFFSET lastText
    call ChessName
    mov al,lastTo
    add di,5
    call ChessName
    WriteAt 268,98,6,lastText
    ret
NoLast:
    Box 298,101,12,1,3
    ret
Statistics ENDP

; 分两行列出被吃掉的白子和黑子，分别用浅色和蓝色字母表示。
ShowCaptured PROC NEAR
    WriteAt 202,110,4,txtOut
    mov al,nTaken
    xor ah,ah
    call ToDecimal
    WriteAt 292,110,5,numBuf
    xor si,si
    xor di,di
    xor bx,bx
CaptureLoop:
    cmp bl,nTaken
    jae CaptureListEnd
    mov al,taken[bx]
    mov ah,al
    and al,7
    push bx
    xor bx,bx
    mov bl,al
    cmp bl,KING
    ja SkipCapture
    mov al,pieceChars[bx]
    test ah,BLACK
    jnz BlackList
    cmp si,15
    jae SkipCapture
    mov takenWhite[si],al
    inc si
    jmp short SkipCapture
BlackList:
    cmp di,15
    jae SkipCapture
    mov takenBlack[di],al
    inc di
SkipCapture:
    pop bx
    inc bx
    jmp CaptureLoop
CaptureListEnd:
    mov takenWhite[si],0
    mov takenBlack[di],0
    Box 202,121,5,5,5
    Box 202,131,5,5,3
    WriteAt 212,120,5,takenWhite
    WriteAt 212,130,4,takenBlack
    ret
ShowCaptured ENDP

Buttons PROC NEAR
    Box 200,141,54,16,22
    Box 258,141,54,16,22
    Box 200,159,54,16,1
    Box 258,159,54,16,1
    Box 200,177,54,16,1
    Box 258,177,54,16,1
    WriteAt 209,146,24,txtUndo
    WriteAt 270,146,24,txtNew
    WriteAt 209,164,5,txtSave
    WriteAt 267,164,5,txtLoad
    WriteAt 209,182,4,txtHelp
    WriteAt 261,182,4,txtExit
    ret
Buttons ENDP

Dialog PROC NEAR
    Box 36,47,252,112,0
    Box 32,43,252,112,6
    Box 33,44,250,110,1
    cmp mode,5
    jne DialogChoice
    jmp GuidePanel
DialogChoice:
    cmp mode,1
    jne AskPanel
    jmp PromotionPanel
AskPanel:
    mov si,OFFSET txtStart
    cmp mode,2
    je AskTitle
    mov si,OFFSET txtRead
    cmp mode,3
    je AskTitle
    mov si,OFFSET txtQuit
AskTitle:
    mov ax,110
    mov bx,69
    mov drawCol,6
    call DrawText
    WriteAt 81,87,4,txtWarn
    Box 75,108,80,22,22
    Box 165,108,80,22,2
    WriteAt 97,116,24,txtYes
    WriteAt 193,116,5,txtNo
    ret
PromotionPanel:
    mov bigType,1
    WriteAt 89,58,6,txtPromo
    mov bigType,0
    mov drawX,91
    mov drawY,89
    xor si,si
PromoCell:
    mov ax,drawX
    sub ax,6
    mov bx,87
    mov cx,36
    mov dx,40
    mov drawCol,9
    call FillRect
    mov al,promoTypes[si]
    or al,turn
    call Figure
    mov al,promoKeys[si]
    sub al,32
    mov letter,al
    mov ax,drawX
    add ax,8
    mov bx,115
    mov drawCol,13
    push si
    mov si,OFFSET letter
    call DrawText
    pop si
    add drawX,38
    inc si
    cmp si,4
    jb PromoCell
    WriteAt 121,137,4,txtCancel
    ret
GuidePanel:
    WriteAt 126,52,6,txtGuide
    WriteAt 54,68,5,help1
    WriteAt 54,79,5,help2
    WriteAt 54,90,7,help3
    WriteAt 54,101,5,help4
    WriteAt 54,112,5,help5
    WriteAt 54,123,5,help6
    WriteAt 64,139,4,help7
    ret
Dialog ENDP
