#include "common.h"

extern s32 func_L00_006F3958(void *);
extern s32 func_L01_00426D38(void *object);

/* Test whether the object can take this request: returns 1 when it can, 0 when a check blocks it. */
/* C flag ternary idiom adapted from rac3-decomp func_L40_003F0970 */
s32 func_L01_00427008(u8 *object, void *a1, s32 a2) {
    s32 r;
    u8 *p;
    u8 flag;

    r = 0;
    if (*(s32 *)(object + 0x25D4) != 0x14) {
        if (!(*(f32 *)(object + 0x2E20) <= 0.0f)) {
            if (*(s32 *)(object + 0x25CC) != 0x39 && *(s32 *)(object + 0x25CC) != 0x68 && *(s32 *)(object + 0x25CC) != 0x6A && *(s32 *)(object + 0x25CC) != 0x76 && *(s32 *)(object + 0x25CC) != 0x7A && *(s32 *)(object + 0x25CC) != 0x7B && *(s32 *)(object + 0x25CC) != 0x7E && *(s32 *)(object + 0x25CC) != 0x7F && *(s32 *)(object + 0x25CC) != 0x94 && *(s32 *)(object + 0x25CC) != 0x99) {
                if (!func_L00_006F3958(object)) {
                    p = *(u8 **)(object + 0x2EFC);
                    if (!(flag = p != 0 ? (p[0x27B] != 0 && *(s32 *)(object + 0x25CC) == 0x31) : 0)) {
                        if (*(s32 *)(object + 0x2EF4) == 0) {
                            if (a2 == 0 || !func_L01_00426D38(a1)) {
                                r = 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return r;
}
