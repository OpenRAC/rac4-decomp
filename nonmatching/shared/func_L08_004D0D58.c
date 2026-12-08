/* cflags: -mvu0-use-vf0-vf4 */
/* SIZE ours 148 / disc 164. The velocity and position integration has different loop setup and vector writeback scheduling.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L08_004D0D58 nonmatching/shared/func_L08_004D0D58.c --diff
 */
#include "vu0.h"

void func_L08_004D0D58(u8 *object)
{
    u8 *p = *(u8 **)(object + 0xAC);
    s32 group;

    for (group = 0; group < 3; group++) {
        u8 *chain = p + group * 0x1E0;
        u8 *link = chain;
        s32 i;
        vu0_q gravity;

        if (*(s32 *)(chain + 0x1F0) <= 0) {
            continue;
        }
        __asm__("qmtc2 %1, %0" : "=j"(gravity) : "r"(0xBB326750));
        for (i = 0; i < *(s32 *)(chain + 0x1F0); i++, link += 0x50) {
            vu0_q force = *(vu0_q *)(link + 0x40);
            vu0_q velocity = *(vu0_q *)(link + 0x30);
            vu0_q position = *(vu0_q *)(link + 0x20);
            vu0_q damping;

            __asm__("vaddx.z %0, %0, %1x" : "+j"(force) : "j"(gravity));
            __asm__("vadd.xyz %0, %0, %1" : "+j"(velocity) : "j"(force));
            __asm__("vadd.xyz %0, %0, %1" : "+j"(position) : "j"(velocity));
            *(vu0_q *)(link + 0x30) = velocity;
            *(vu0_q *)(link + 0x20) = position;
            __asm__("qmtc2 %1, %0" : "=j"(damping) : "r"(*(s32 *)(chain + 0x1FC)));
            __asm__("vmulx.xyz %0, %0, %1x" : "+j"(velocity) : "j"(damping));
            *(vu0_q *)(link + 0x30) = velocity;
        }
    }
}
