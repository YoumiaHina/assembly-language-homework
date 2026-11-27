; 两个宏都在调用处展开。含 CALL 的宏只在执行这条 CALL 时压入返回地址。
; 装入提示串、数值边界和最大位数。返回 AX 为数值，CF 表示格式或范围错误。
READ_FIELD MACRO msg, lo_bound, hi_bound, n_digits
    LEA DX, msg
    MOV BX, lo_bound
    MOV CX, hi_bound
    MOV SI, n_digits
    CALL READ_NUMBER
ENDM

; 输出数据段中以 '$' 结束的字符串，恢复调用前的 DX。
WRITE_TEXT MACRO msg
    PUSH DX
    LEA DX, msg
    CALL PRINT_STRING
    POP DX
ENDM
