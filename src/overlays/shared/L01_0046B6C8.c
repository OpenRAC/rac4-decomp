#include "common.h"
#include "vu0.h"

extern u8 *D_00222C18;
extern s32 D_00297680[];
extern u8 D_00222B28;
extern s32 func_00452D98(u8 *, s32, f32, f32);
extern void func_L01_0046B7D8(u8 *, s32, vu0_q);

/* Walks the point list the object's state selects and, for each listed point that is in view, emits it with its listed value. */
void func_L01_0046B6C8(u8 *obj) {
    u8 *state = *(u8 **)(obj + 0xAC);
    s32 index = *(s32 *)(state + 0x200);
    u8 *list;
    s32 i;

    if (index != -1) {
        list = D_00222C18 + (index * 0x30 + 0x20);
        for (i = 0; i < *(s16 *)(list + 0x10) && i < 0x20; i++) {
            if ((*(s32 **)(list + 0x1C))[i] >= 0) {
                if (func_00452D98(&D_00222B28, (s32)(state + i * 0x10), 256.0f, vu0_lane_w(*(vu0_q *)(state + i * 0x10))) != -1) {
                    func_L01_0046B7D8(obj, D_00297680[(*(s32 **)(list + 0x1C))[i]], *(vu0_q *)(state + i * 0x10));
                }
            }
        }
    }
}
