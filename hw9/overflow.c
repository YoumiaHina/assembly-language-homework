#include <dos.h>
#include <limits.h>
#include <stdio.h>

#if INT_MAX != 32767
#error This program requires a 16-bit DOS C compiler.
#endif

static volatile unsigned char overflowed;

/* 由 INTO 调用。记录溢出后以 IRET 返回。 */
static void __interrupt __far overflow_isr(void)
{
    overflowed = 1;
}

static int add_checked(int left, int right, int *sum)
{
    volatile int result = 0;

    overflowed = 0;
    /* ADD 写入 OF，紧接着由 INTO 判断是否触发 4 号中断。 */
    _asm {
        mov ax, left
        add ax, right
        into
        mov result, ax
    }
    if (overflowed)
        return 0;

    *sum = result;
    return 1;
}

int main(void)
{
    static const int operands[][2] = {
        {12000, 2000},
        {INT_MAX, 1},
        {INT_MIN, -1},
        {-1, 1}
    };
    struct {
        int valid;
        int sum;
    } results[sizeof operands / sizeof operands[0]];
    void (__interrupt __far *old_isr)(void);
    unsigned int i;

    /* 临时替换向量。服务程序只置标志，由主流程负责报错。 */
    old_isr = _dos_getvect(4);
    _dos_setvect(4, overflow_isr);
    for (i = 0; i < sizeof operands / sizeof operands[0]; ++i)
        results[i].valid = add_checked(operands[i][0], operands[i][1],
                                       &results[i].sum);
    _dos_setvect(4, old_isr);

    for (i = 0; i < sizeof operands / sizeof operands[0]; ++i) {
        printf("%d + (%d)", operands[i][0], operands[i][1]);
        if (results[i].valid)
            printf(" = %d\n", results[i].sum);
        else
            puts(": signed 16-bit overflow (INT 4)");
    }
    return 0;
}
