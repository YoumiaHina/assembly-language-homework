; 计算模块把三个原始数组转换为每行 16 字节的记录。
DATASEG SEGMENT PARA PUBLIC 'DATA'
    EXTRN YEARS:BYTE, INCOMES:DWORD, EMPLOYEES:WORD
DATASEG ENDS
TABLESEG SEGMENT PARA PUBLIC 'DATA'
    EXTRN RECORDS:BYTE
TABLESEG ENDS

CODESEG SEGMENT PARA PUBLIC 'CODE'
    ASSUME CS:CODESEG, DS:DATASEG, ES:TABLESEG
    PUBLIC BUILD_TABLE

; 成功清 CF，数据无效置 CF，保存全部使用的通用寄存器及 DS、ES。
BUILD_TABLE PROC NEAR
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI
    PUSH DI
    PUSH BP
    PUSH DS
    PUSH ES
    MOV AX, DATASEG
    MOV DS, AX
    MOV AX, TABLESEG
    MOV ES, AX
    XOR SI, SI                   ; 年份和收入数组中，每项均占 4 字节。
    XOR BP, BP                   ; 雇员数组中，每项占 2 字节。
    LEA DI, RECORDS
    MOV CX, 21
BUILD_ROW:
    MOV AX, WORD PTR YEARS[SI]
    MOV ES:[DI], AX
    MOV AX, WORD PTR YEARS[SI+2]
    MOV ES:[DI+2], AX
    MOV AX, WORD PTR INCOMES[SI]
    MOV DX, WORD PTR INCOMES[SI+2]
    MOV ES:[DI+5], AX            ; 收入低字在前，高字在后。
    MOV ES:[DI+7], DX
    MOV BX, DS:EMPLOYEES[BP]     ; BP 默认使用 SS，显式指定原始数据段 DS。
    MOV ES:[DI+0AH], BX
    OR BX, BX
    JZ BUILD_ERROR
    CMP DX, BX                  ; 无符号 DX:AX / BX 的商必须能放入 AX。
    JAE BUILD_ERROR
    DIV BX                      ; AX 为整数商，DX 为余数。
    MOV ES:[DI+0DH], AX
    ADD SI, 4
    ADD BP, 2
    ADD DI, 16
    LOOP BUILD_ROW
    CLC
    JMP SHORT BUILD_RETURN
BUILD_ERROR:
    STC
BUILD_RETURN:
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
BUILD_TABLE ENDP
CODESEG ENDS
END
