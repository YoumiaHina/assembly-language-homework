; DOS 文件句柄。一个存档包含版本、快照数、当前局面、悔棋历史和校验字。
; 返回 AX 为 16 位校验值。它用来发现误改或截断，不用于加密。
Checksum PROC NEAR
    xor ax,ax
SumNext:
    rol ax,1
    xor al,[si]
    inc si
    loop SumNext
    ret
Checksum ENDP

SaveGame PROC NEAR
    mov dirty,1
    mov notice,6
    mov ax,POSLEN
    mul undoN
    add ax,HEADERLEN
    mov fileSize,ax
    mov cx,ax
    mov si,OFFSET saveMark
    call Checksum
    mov digest,ax
    mov dx,OFFSET saveName
    xor cx,cx
    mov ah,3Ch                   ; 新建或覆盖 CHESS86.SAV
    int 21h
    jc SaveEnd
    mov bx,ax
    mov dx,OFFSET saveMark
    mov cx,fileSize
    mov ah,40h
    int 21h
    jc SaveClose
    cmp ax,fileSize
    jne SaveClose
    mov dx,OFFSET digest
    mov cx,2
    mov ah,40h
    int 21h
    jc SaveClose
    cmp ax,2
    jne SaveClose
    mov notice,4
SaveClose:
    mov ah,3Eh
    int 21h
    jnc SaveEnd
    mov notice,6
SaveEnd:
    ret
SaveGame ENDP

; 利用离屏显存暂存整个文件。所有检查通过后再替换当前局面。
LoadGame PROC NEAR
    call Deselect
    mov notice,6
    mov dx,OFFSET saveName
    mov ax,3D00h                 ; 只读打开
    int 21h
    jc LoadEnd
    mov bx,ax
    push ds
    mov ax,FRAME
    mov ds,ax
    xor dx,dx
    mov cx,HEADERLEN+MAXUNDO*POSLEN+3
    mov ah,3Fh
    int 21h
    pop ds
    jc LoadClose
    mov fileSize,ax
    mov ah,3Eh
    int 21h
    cmp fileSize,HEADERLEN+2
    jb LoadEnd
    mov ax,FRAME
    mov es,ax
    mov ax,WORD PTR saveMark
    cmp es:[0],ax
    jne LoadEnd
    mov ax,WORD PTR saveMark+2
    cmp es:[2],ax
    jne LoadEnd
    mov bx,es:[4]
    cmp bx,MAXUNDO
    ja LoadEnd
    mov ax,POSLEN
    mul bx
    add ax,HEADERLEN+2
    cmp ax,fileSize
    jne LoadEnd
    sub ax,2
    mov cx,ax
    xor si,si
    push ds
    push es
    pop ds
    call Checksum
    pop ds
    cmp ax,es:[si]
    jne LoadEnd
    call CheckRecords
    jc LoadEnd
    jmp short LoadReady
LoadClose:
    mov ah,3Eh
    int 21h
LoadEnd:
    ret
LoadReady:
    mov cx,fileSize
    sub cx,2
    push ds
    push es
    pop ds
    pop es
    xor si,si
    mov di,OFFSET saveMark
    cld
    rep movsb
    push es
    pop ds
    mov cursorSq,52
    mov notice,5
    call UpdateStatus
    call ResetClock
    ret
LoadGame ENDP

; 逐个检查快照。ES:SI 指向当前待验证快照，避免坏文件产生越界下标。
CheckRecords PROC NEAR
    mov cx,es:[4]
    inc cx
    mov si,6
NextRecord:
    test BYTE PTR es:[si+64],7Fh
    jnz RecBad
    cmp BYTE PTR es:[si+69],30
    ja RecBad
    mov bx,66
CheckSquare:
    mov al,es:[bx+si]
    cmp al,NONE
    je SquareOK
    cmp al,64
    jae RecBad
SquareOK:
    inc bx
    cmp bx,69
    jb CheckSquare
    xor bx,bx
    xor dx,dx
CheckPiece:
    mov al,es:[bx+si]
    or al,al
    jz PieceOK
    cmp al,KING
    jne TestBK
    inc dl
TestBK:
    cmp al,BLACK+KING
    jne TestCode
    inc dh
TestCode:
    and al,7Fh
    jz RecBad
    cmp al,KING
    ja RecBad
PieceOK:
    inc bx
    cmp bx,64
    jb CheckPiece
    cmp dx,0101h
    jne RecBad
    add si,POSLEN
    loop NextRecord
    clc
    ret
RecBad:
    stc
    ret
CheckRecords ENDP
