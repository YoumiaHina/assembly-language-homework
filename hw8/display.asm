; 显示模块从已填好的 TABLESEG 取数，按题图输出黑底亮红字。
TABLESEG SEGMENT PARA PUBLIC 'DATA'
    EXTRN RECORDS:BYTE
TABLESEG ENDS

CODESEG SEGMENT PARA PUBLIC 'CODE'
    ASSUME CS:CODESEG, DS:TABLESEG
    PUBLIC SHOW_TABLE

; 80 列彩色文本模式，每个字符占 2 字节，低字节为字符，高字节为属性。
; 行号从 1 开始，四列起点依次为 5、25、45、65，行列号均从 0 计数。
SHOW_TABLE PROC NEAR
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI
    PUSH DI
    PUSH BP
    PUSH DS
    PUSH ES
    MOV AX, 0003H
    INT 10H                     ; 设置 80×25 文本模式并清屏。
    MOV AX, TABLESEG
    MOV DS, AX
    MOV AX, 0B800H
    MOV ES, AX
    LEA SI, RECORDS
    MOV BP, 170                 ; 第 1 行第 5 列，偏移为 1*160+5*2。
    MOV CX, 21
SHOW_ROW:
    MOV DI, BP
    XOR BX, BX
SHOW_YEAR:
    MOV AL, [SI+BX]
    MOV AH, 0CH
    MOV ES:[DI], AX
    ADD DI, 2
    INC BX
    CMP BX, 4
    JB SHOW_YEAR

    MOV DI, BP
    ADD DI, 40
    MOV AX, [SI+5]
    MOV DX, [SI+7]
    CALL PRINT_DWORD
    MOV DI, BP
    ADD DI, 80
    MOV AX, [SI+0AH]
    XOR DX, DX
    CALL PRINT_DWORD
    MOV DI, BP
    ADD DI, 120
    MOV AX, [SI+0DH]
    XOR DX, DX
    CALL PRINT_DWORD

    ADD SI, 16
    ADD BP, 160
    LOOP SHOW_ROW
    MOV AH, 02H
    XOR BH, BH
    MOV DX, 1700H              ; 光标放在第 23 行第 0 列，供 DOS 提示符使用。
    INT 10H
    POP ES
    POP DS
    POP BP
    POP DI
    POP SI
    POP DX
    POP CX
    POP BX
    POP AX
    RET
SHOW_TABLE ENDP

; 输入 DX:AX 为 32 位无符号整数，ES:DI 指向显示位置，保留全部使用的寄存器。
; 每轮先除高字，再用高字余数和低字组成被除数，得到完整的 32 位商。
PRINT_DWORD PROC NEAR
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI
    PUSH DI
    PUSH BP
    MOV BX, 10
    XOR BP, BP
DIVIDE_NEXT:
    MOV SI, AX                 ; 暂存原数低字。
    MOV AX, DX
    XOR DX, DX
    DIV BX                     ; 高字 / 10，AX 为商高字，DX 为余数。
    MOV CX, AX
    MOV AX, SI
    DIV BX                     ; 此时 DX < 10，第二次除法的商一定能放入 AX。
    PUSH DX                    ; 当前十进制最低位先入栈。
    INC BP
    MOV DX, CX                 ; DX:AX 组成这一轮的完整商。
    MOV SI, AX
    OR SI, DX
    JNZ DIVIDE_NEXT
    MOV CX, BP
WRITE_DIGIT:
    POP DX
    ADD DL, '0'
    MOV DH, 0CH
    MOV ES:[DI], DX
    ADD DI, 2
    LOOP WRITE_DIGIT
    POP BP
    POP DI
    POP SI
    POP DX
    POP CX
    POP BX
    POP AX
    RET
PRINT_DWORD ENDP
CODESEG ENDS
END
