/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern u8 *D_00222D14;
extern u8 *D_0022201C;
extern u8 *D_0021DFF0;
extern vu0_q D_00242360[];

/* Shows the object and its linked parts again, tells the 0x261E owner and
 * moves the 0x1A27 part to the floor under it. */
void func_L01_004CF340(u8 *object, s32 arg1) {
    u8 *linked = *(u8 **)(object + 0xAC);
    s32 i;

    if (*(u8 **)(linked + 0xC) != 0) {
        u8 *p;

        *(u16 *)(*(u8 **)(linked + 0xC) + 0x34) &= 0xFFBE;
        *(u16 *)(*(u8 **)(linked + 0xC) + 0x34) |=
            *(u16 *)(*(u8 **)(*(u8 **)(linked + 0xC) + 0x24) + 0x44) & 0x1000;
        p = *(u8 **)(linked + 0xC);
        *(s32 *)(p + 0x98) = *(s32 *)(*(u8 **)(p + 0x24) + 0x10);
    }
    if (*(u8 **)(linked + 0x20) != 0) {
        u8 *q = *(u8 **)(*(u8 **)(linked + 0x20) + 0xAC);
        if (q != 0) {
            *(s16 *)(q + 0x16) = 0;
        }
        *(u16 *)(*(u8 **)(linked + 0x20) + 0x34) &= 0xFFBE;
    }
    if (*(u8 **)(linked + 0x24) != 0) {
        *(u16 *)(*(u8 **)(linked + 0x24) + 0x34) &= 0xFFBE;
    }
    {
        s32 idx = *(s32 *)(linked + 0x2F4);

        if (idx != -1) {
            u8 *p = D_00222D14 + (idx << 8);

            if (p != 0 && *(s16 *)(p + 0xBC) == 0x261E && D_0022201C != 0) {
                void (*fn)(void *, s32) = *(void (**)(void *, s32))(D_0022201C + 0xC);

                if (fn != 0) {
                    (*(void (**)(void *, s32))(D_0022201C + 0x10))(p, 0x2554);
                    if (*(s8 *)(D_0021DFF0 + 0x2F) != 0) {
                        (*(void (**)(void *, s32))(D_0022201C + 0x10))(p, 0x261F);
                    }
                }
            }
        }
    }
    if (arg1 != 0) {
        for (i = 0; i < 2; i++) {
            s32 idx;

            if (i == 0) {
                idx = *(s32 *)(linked + 0x2B8);
            } else {
                idx = *(s32 *)(linked + 0x2F8);
            }
            if (idx != -1) {
                u8 *p = D_00222D14 + (idx << 8);

                if (p != 0) {
                    *(u16 *)(p + 0x34) &= 0xFFBE;
                    *(u16 *)(p + 0x34) |= *(u16 *)(*(u8 **)(p + 0x24) + 0x44) & 0x1000;
                    *(s32 *)(p + 0x98) = *(s32 *)(*(u8 **)(p + 0x24) + 0x10);
                }
            }
        }
    }
    *(u16 *)(object + 0x34) &= 0xFFBE;
    *(u16 *)(object + 0x34) |= *(u16 *)(*(u8 **)(object + 0x24) + 0x44) & 0x1000;
    *(s32 *)(object + 0x98) = *(s32 *)(*(u8 **)(object + 0x24) + 0x10);
    {
        u8 *part = *(u8 **)(linked + 0xC);

        if (part != 0 && D_0021DFF0[0x2A] == 0 && *(s16 *)(part + 0xBC) == 0x1A27) {
            vu0_q from = *(vu0_q *)(part + 0x10);
            vu0_q to = *(vu0_q *)(*(u8 **)(linked + 0xC) + 0x10);
            from = vu0_add_z(from, vu0_const_x(0x3F800000));
            to = vu0_sub_z(to, vu0_const_x(0x3F000000));
            if (func_00441088(&from, &to, 0x1002, *(u8 **)(linked + 0xC), 0) != 0) {
                *(vu0_q *)(*(u8 **)(linked + 0xC) + 0x10) = D_00242360[0];
                *(vu0_q *)(*(u8 **)(linked + 0xC) + 0x10) =
                    vu0_sub_z(*(vu0_q *)(*(u8 **)(linked + 0xC) + 0x10),
                              vu0_const_x(0x3E99999A));
            }
            *(f32 *)(*(u8 **)(*(u8 **)(linked + 0xC) + 0xAC) + 0x54) =
                *(f32 *)(*(u8 **)(linked + 0xC) + 0x18);
        }
    }
}
