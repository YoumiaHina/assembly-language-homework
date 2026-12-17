; Chess86  主文件。MASM 5.0 / 8086 实模式。
.8086
STACKSEG SEGMENT PARA STACK 'STACK'
    DB 4096 DUP (?)
STACKSEG ENDS

; 一帧 320 x 200 像素。单独分段，避免和棋局、历史共用 64 KB。
FRAME SEGMENT PARA PUBLIC 'FAR_DATA'
    Pixels DB 64000 DUP (?)
FRAME ENDS

DATASEG SEGMENT PARA PUBLIC 'DATA'
    INCLUDE STATE.INC
    INCLUDE ART.INC
DATASEG ENDS

CODESEG SEGMENT PARA PUBLIC 'CODE'
    ASSUME CS:CODESEG, DS:DATASEG, SS:STACKSEG
START:
    mov ax,DATASEG              ; 先把数据段的段地址放进 AX
    mov ds,ax                   ; 之后 board[si] 默认从 DS 指向的段取数
    cld                         ; 串指令向高地址推进
    call NewGame
    call VideoOn
    call ResetClock
MainLoop:
    call TickClock
    cmp dirty,0                 ; dirty 为 0 表示棋盘和计时都没有变化
    je ReadEvents               ; 相等就跳过绘图，继续处理输入
    call Paint
ReadEvents:
    call PollMouse
    mov ah,01h                  ; 检查键盘，不等待
    int 16h
    jz NoKey                    ; ZF=1 表示键盘缓冲区为空
    xor ah,ah                   ; 读出按键，AL 是字符，AH 是扫描码
    int 16h
    call HandleKey
NoKey:
    cmp quitting,0
    jne LeaveGame
    sti                         ; 允许响应外部的可屏蔽中断
    hlt                         ; 等待中断唤醒，避免空转
    jmp MainLoop
LeaveGame:
    call VideoOff
    mov ax,4C00h                ; AH=4CH 退出程序，AL=0 表示正常结束
    int 21h

    INCLUDE RULES.INC
    INCLUDE PLAY.INC
    INCLUDE FILES.INC
    INCLUDE INPUT.INC
    INCLUDE VIDEO.INC
    INCLUDE UI.INC
CODESEG ENDS
END START
