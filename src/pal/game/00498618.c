#include "common.h"
#include "vu0.h"

extern u8 D_00171E75[];
extern char D_0021F5E8[];
extern char D_0021F5F0[];
extern char D_0021F600[];
extern char D_0021F610[];
extern char D_0021F620[];
extern char D_003D12A0[];
extern char D_003D12B8[];
extern s32 func_0011D920(char *, const char *, ...);

/* Writes a number with its sign and groups of three digits; language 4 has its own separator. */
void func_00498618(char *buf, s32 value, s32 show_plus) {
    s32 sign;

    if (value >= 0) {
        sign = show_plus ? '+' : ' ';
    } else {
        sign = '-';
    }
    value = abs_asm(value);
    if (value < 1000) {
        func_0011D920(buf, D_0021F5E8, sign, value);
    } else if (value < 1000000) {
        if (D_00171E75[0] == 4) {
            func_0011D920(buf, D_0021F5F0, sign, value / 1000, value % 1000);
        } else {
            func_0011D920(buf, D_0021F600, sign, value / 1000, value % 1000);
        }
    } else if (value < 1000000000) {
        if (D_00171E75[0] == 4) {
            func_0011D920(buf, D_0021F610, sign, value / 1000000, value % 1000000 / 1000, value % 1000);
        } else {
            func_0011D920(buf, D_0021F620, sign, value / 1000000, value % 1000000 / 1000, value % 1000);
        }
    } else {
        if (D_00171E75[0] == 4) {
            func_0011D920(buf, D_003D12A0, sign, value / 1000000000, value % 1000000000 / 1000000,
                          value % 1000000 / 1000, value % 1000);
        } else {
            func_0011D920(buf, D_003D12B8, sign, value / 1000000000, value % 1000000000 / 1000000,
                          value % 1000000 / 1000, value % 1000);
        }
    }
}
