/* cflags: -mvu0-use-vf0-vf2 */
/* SIZE ours 340 / disc 436. The coordinate loop replaces retail's unrolled VU0 updates; state branches are also scheduled differently.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L07_00407258 nonmatching/shared/func_L07_00407258.c --diff
 */
#include "vu0.h"

extern vu0_q D_L07_00391A70[];
extern u8 D_0022239C[];
extern void func_L07_004075F0(void *);
extern void func_004493E8(void *, void (*)(void *), void *);
extern void func_L07_00407410(u8 *);
extern void func_00473A88(u8 *, u8, s32);

void func_L07_00407258(u8 *object)
{
    static const u32 heights[] = {0x40000000, 0x41000000, 0xC2BE0000, 0x42D20000};
    s32 i;

    for (i = 0; i < 4; i++) {
        vu0_q position = D_L07_00391A70[i];
        vu0_q scalar;
        u32 y = i < 2 ? 0x41200000 : 0x43FF0000;

        __asm__("vsub.x %0, $vf0, $vf0" : "+j"(position));
        __asm__("qmtc2 %1, %0" : "=j"(scalar) : "r"(heights[i]));
        __asm__("vaddx.z %0, $vf0, %1x" : "+j"(position) : "j"(scalar));
        __asm__("qmtc2 %1, %0" : "=j"(scalar) : "r"(y));
        __asm__("vaddx.y %0, $vf0, %1x" : "+j"(position) : "j"(scalar));
        D_L07_00391A70[i] = position;
    }

    switch (object[0x20]) {
    case 0:
        object[0x30] = 0xFF;
        *(u16 *)(object + 0x34) |= 0x104;
        func_00473A88(object, 1, -1);
        break;
    case 1:
        func_L07_00407410(object);
        if (object[0xBE] & 4) {
            object[0xBE] &= ~4;
            func_00473A88(object, 2, -1);
        } else {
            func_004493E8(D_0022239C, func_L07_004075F0, object);
        }
        break;
    case 2:
        func_L07_00407410(object);
        if (object[0xBE] & 4) {
            object[0xBE] &= ~4;
            func_00473A88(object, 1, -1);
        }
        break;
    }
}
