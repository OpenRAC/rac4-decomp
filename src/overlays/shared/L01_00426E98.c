#include "common.h"

extern s32 func_L00_006F3958(void *);
extern s32 func_L00_00700708();
extern s32 func_L01_00426D38(void *object);

/* Check other's request against object's state, then scan the mask in other's table for a bit object refuses. */
/* C flag ternary idiom adapted from rac3-decomp func_L40_003F0970 */
s32 func_L01_00426E98(u8 *object, u8 *other) {
    s32 ok;
    u8 flag;
    s32 i;
    u8 *p;
    u8 *s2;

    ok = 0;
    p = *(u8 **)(object + 0x2EFC);
    s2 = *(u8 **)(other + 0xAC);
    if (!(flag = p != 0 ? (p[0x27B] != 0 && *(s32 *)(object + 0x25CC) == 0x31) : 0)) {
        if (*(s32 *)(object + 0x25D4) != 0x14) {
            if (!(*(f32 *)(object + 0x2E20) <= 0.0f)) {
                if (*(s32 *)(object + 0x25CC) != 0x39 && *(s32 *)(object + 0x25CC) != 0x68 && *(s32 *)(object + 0x25CC) != 0x6A && *(s32 *)(object + 0x25CC) != 0x76 && *(s32 *)(object + 0x25CC) != 0x7A && *(s32 *)(object + 0x25CC) != 0x7B && *(s32 *)(object + 0x25CC) != 0x7E && *(s32 *)(object + 0x25CC) != 0x7F && *(s32 *)(object + 0x25CC) != 0x94 && *(s32 *)(object + 0x25CC) != 0x99) {
                    if (!func_L00_006F3958(object)) {
                        if (*(s32 *)(object + 0x2EF4) == 0) {
                            ok = (func_L01_00426D38(other) == 0);
                        }
                    }
                }
            }
        }
    }
    i = 1;
    if (ok) {
        do {
            if (((*(s32 *)(s2 + 0xC) >> i) & 1) &&
                (u8)func_L00_00700708(*(u8 **)(object + 0x26E4), i) == 0) {
                return 1;
            }
        } while (++i < 0x14);
    }
    return 0;
}
