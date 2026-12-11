; 课堂作业：用 BIOS 读取并回显字符，按任意一个 Shift 键退出。
STACKSEG SEGMENT PARA STACK 'STACK'
    DB 256 DUP (?)
STACKSEG ENDS

CODESEG SEGMENT PARA PUBLIC 'CODE'
    ASSUME CS:CODESEG, SS:STACKSEG

START:
    ; DOS 装载 EXE 时，DS 指向程序段前缀（PSP）。
    ; 先压入段地址和偏移，退出时 RETF 到 PSP:0000H 执行 INT 20H。
    PUSH DS
    XOR AX, AX
    PUSH AX

    MOV AH, 0FH
    INT 10H
    MOV CS:VIDEO_PAGE, BH        ; 记录当前活动显示页。

POLL_KEY:
    MOV AH, 02H
    INT 16H
    TEST AL, 03H                 ; 位 0 为右 Shift，位 1 为左 Shift。
    JNZ FINISH

    MOV AH, 01H
    INT 16H
    JZ POLL_KEY                  ; 无字符时继续检查 Shift 状态。
    XOR AH, AH
    INT 16H                      ; AL 为字符，AH 为扫描码。

    CMP AL, 0DH
    JE NEW_LINE
    CMP AL, 08H
    JE ECHO_CHAR
    CMP AL, 20H
    JB POLL_KEY                  ; 跳过扩展键和其他控制字符。
    CMP AL, 7FH
    JE POLL_KEY

ECHO_CHAR:
    CALL PUT_CHAR
    JMP SHORT POLL_KEY

NEW_LINE:
    CALL PUT_CHAR                ; 回车后补换行，移到下一行行首。
    MOV AL, 0AH
    CALL PUT_CHAR
    JMP SHORT POLL_KEY

FINISH:
    RETF

PUT_CHAR PROC NEAR
    MOV AH, 0EH
    MOV BH, CS:VIDEO_PAGE
    MOV BL, 07H
    INT 10H                      ; 在活动页的光标位置写出 AL。
    RET
PUT_CHAR ENDP

VIDEO_PAGE DB 0
CODESEG ENDS
END START
