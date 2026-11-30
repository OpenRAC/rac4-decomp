#include "common.h"

extern const u8 D_00191F81[];
extern const char D_0021E240[];
extern s32 func_0011AE00(const char *left, const char *right, u32 count);
extern u32 func_0011AB04(const char *string);

void func_00163448__pal(char *path) {
    if (func_0011AE00(D_0021E240, path, 7) == 0) {
        u32 i = 7;
        char *cursor = path + i;
        for (; i < func_0011AB04(path); i++) {
            s32 c = (u8)*cursor;
            s32 upper = c - 0x20;
            if (!(D_00191F81[c] & 2)) {
                upper = c;
            }
            *cursor = upper;
            cursor++;
        }
    }
}
