#include "common.h"
#include "vu0.h"

extern char D_0021F568[];
extern char D_0021F570[];
extern char D_0021F580[];
extern char D_003D1240[];
extern s32 func_0011D920(char *, const char *, ...);

void func_004979A8(char *buf, s32 value, s32 show_plus)
{
    s32 sign;

    if (value >= 0) {
        sign = show_plus ? '+' : ' ';
    } else {
        sign = '-';
    }
    value = abs_asm(value);
    if (value < 1000) {
        func_0011D920(buf, D_0021F568, sign, value);
    } else if (value < 1000000) {
        func_0011D920(buf, D_0021F570, sign, value / 1000, value % 1000);
    } else if (value < 1000000000) {
        func_0011D920(buf, D_0021F580, sign, value / 1000000, value % 1000000 / 1000, value % 1000);
    } else {
        func_0011D920(buf, D_003D1240, sign, value / 1000000000, value % 1000000000 / 1000000,
                      value % 1000000 / 1000, value % 1000);
    }
}
