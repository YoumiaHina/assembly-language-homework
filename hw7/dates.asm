; 日期模块独占 CALCCODE。两个公开入口使用远返回，内部辅助过程使用近返回。
DATASEG SEGMENT PARA PUBLIC 'DATA'
    EXTRN YEAR_VALUE:WORD, MONTH_VALUE:WORD
    MONTH_DAYS DW 31,28,31,30,31,30,31,31,30,31,30,31
DATASEG ENDS

CALCCODE SEGMENT PARA PUBLIC 'CODE'
    ASSUME CS:CALCCODE, DS:DATASEG
    PUBLIC MONTH_LENGTH, FIRST_DAY

; [BP+2] 保存返回 IP，[BP+4] 保存返回 CS，随后依次为年份和月份。
MONTH_LENGTH PROC FAR
    PUSH BP
    MOV BP, SP
    PUSH BX
    MOV AX, [BP+6]
    MOV BX, [BP+8]
    CALL DAYS_IN_MONTH
    POP BX
    POP BP
    RETF 4                      ; 返回 AX 为天数，同时释放两个字参数。
MONTH_LENGTH ENDP

; 输入 AX 为年份，BX 为月份。返回 AX 为天数，保留 BX。
DAYS_IN_MONTH PROC NEAR
    PUSH BX
    DEC BX
    SHL BX, 1                   ; 每个表项占一个字。
    CMP BX, 2                   ; 二月的表项偏移为 2。
    JE CHECK_FEB
    XOR AX, AX
    JMP SHORT ADD_BASE
CHECK_FEB:
    CALL IS_LEAP
ADD_BASE:
    ADD AX, MONTH_DAYS[BX]
    POP BX
    RET
DAYS_IN_MONTH ENDP

; 数据段传参的远过程：读取年份和月份，AX 返回星期日为 0 的列号。
; 以 1900 年 1 月 1 日为星期一，逐年、逐月累加并对 7 取余。
FIRST_DAY PROC FAR
    PUSH BX
    PUSH DX
    PUSH SI
    PUSH DI
    MOV SI, 1900
    MOV DI, 1
YEAR_LOOP:
    CMP SI, YEAR_VALUE
    JAE MONTHS_BEGIN
    MOV AX, SI
    CALL IS_LEAP
    INC AX                      ; 平年星期前移 1 列，闰年前移 2 列。
    ADD DI, AX
    CMP DI, 7
    JB YEAR_NEXT
    SUB DI, 7
YEAR_NEXT:
    INC SI
    JMP SHORT YEAR_LOOP
MONTHS_BEGIN:
    MOV SI, 1
MONTH_LOOP:
    CMP SI, MONTH_VALUE
    JAE WEEKDAY_RETURN
    MOV BX, SI
    MOV AX, YEAR_VALUE
    CALL DAYS_IN_MONTH
    ADD AX, DI
    XOR DX, DX
    MOV BX, 7
    DIV BX
    MOV DI, DX
    INC SI
    JMP SHORT MONTH_LOOP
WEEKDAY_RETURN:
    MOV AX, DI
    POP DI
    POP SI
    POP DX
    POP BX
WEEKDAY_RET:
    RETF                        ; 远返回同时恢复 IP 和 CS。
FIRST_DAY ENDP

; 寄存器传参的近过程：AX 输入年份，AX 返回 1 表示闰年、0 表示平年。
; 能被 400 整除，或能被 4 整除且不能被 100 整除，即为闰年。
IS_LEAP PROC NEAR
    PUSH BX
    PUSH CX
    PUSH DX
    MOV CX, AX
    XOR DX, DX
    MOV BX, 400
    DIV BX
    OR DX, DX
    JZ LEAP_YES
    MOV AX, CX
    XOR DX, DX
    MOV BX, 100
    DIV BX
    OR DX, DX
    JZ LEAP_NO
    MOV AX, CX
    XOR DX, DX
    MOV BX, 4
    DIV BX
    OR DX, DX
    JNZ LEAP_NO
LEAP_YES:
    MOV AX, 1
    JMP SHORT LEAP_RETURN
LEAP_NO:
    XOR AX, AX
LEAP_RETURN:
    POP DX
    POP CX
    POP BX
    RET
IS_LEAP ENDP

CALCCODE ENDS
END
