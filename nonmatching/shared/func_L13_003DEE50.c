/* cflags: -mvu0-use-vf0-vf2 */
/* SIZE ours 172 / disc 144. The transform and state updates differ in frame size and VU0 copies and stores.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L13_003DEE50 nonmatching/shared/func_L13_003DEE50.c --diff
 */
#include "vu0.h"

typedef struct Obj Obj;
extern void func_00473A88(Obj *, u8, s32);

void func_L13_003DEE50(Obj *object)
{
    u8 *bytes = (u8 *)object;
    u8 *p = *(u8 **)(bytes + 0xAC);
    vu0_q position = *(vu0_q *)(bytes + 0x10);

    *(vu0_q *)(p + 0x20) = position;
    *(s32 *)(p + 0x4C) = -1;
    *(vu0_q *)(p + 0x30) = *(vu0_q *)(bytes + 0xF0);

    if (*(s16 *)(p + 0x46) != 0) {
        vu0_q offset = *(vu0_q *)p;
        vu0_q rotation = *(vu0_q *)(p + 0x30);
        vu0_q angle = *(vu0_q *)(p + 0x10);

        __asm__("vadd.xyz %0, %0, %1" : "+j"(position) : "j"(offset));
        *(vu0_q *)(bytes + 0x10) = position;
        bytes[0xBE] |= 4;
        __asm__("vadd.xyz %0, %0, %1" : "+j"(rotation) : "j"(angle));
        *(vu0_q *)(bytes + 0xF0) = rotation;
        func_00473A88(object, 2, -1);
    } else {
        func_00473A88(object, 4, -1);
    }
}
