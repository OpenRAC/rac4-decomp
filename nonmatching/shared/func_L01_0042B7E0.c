/* cflags: -mvu0-use-vf0-vf4 */
/* NTSC-U: SIZE ours 288 / disc 332.
 * The position and distance paths schedule VU loads and scalar branches differently.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_0042B7E0 nonmatching/shared/func_L01_0042B7E0.c --diff
 */
#include "vu0.h"

extern u8 D_00222A9C[];
extern void func_004493E8(void *, void (*)(u8 *), u8 *);
extern void func_0046BDD0(u8 *);
extern void func_L01_0042B4E0(u8 *);
extern void func_L01_0042B720(u8 *);
extern void func_L01_0042B930(u8 *);

/* Advances an active object's position and increments its bounded age. */
void func_L01_0042B7E0(u8 *obj)
{
    u8 *state = *(u8 **)(obj + 0xAC);
    vu0_q pos;
    vu0_q distance;
    vu0_q scale;
    vu0_q step;
    vu0_q spill;
    f32 radius;
    u16 age;

    if (obj[0x20] == 0) {
        if ((obj[0xBE] & 1) == 0) {
            obj[0xBE] |= 1;
            func_L01_0042B4E0(obj);
        }
        pos = *(vu0_q *)(obj + 0x10);
        __asm__("vmove.xyzw %0, %2\n\t"
                "vsub.xyz %0, %0, %3\n\t"
                "vmul.xyzw %0, %0, %0\n\t"
                "vaddy.x %0, %0, %0y\n\t"
                "sqc2 %0, %1"
                : "=&j"(distance), "=m"(spill)
                : "j"(pos), "j"(*(vu0_q *)(state + 0x70)));
        radius = *(f32 *)(state + 0xAC);
        if (vec_x(distance) < radius * radius) {
            __asm__("vadd.xyz %0, %1, %2"
                    : "=j"(pos) : "0"(pos), "j"(*(vu0_q *)state));
            *(vu0_q *)(obj + 0x10) = pos;
            func_L01_0042B720(obj);
        } else {
            union { f32 f; u32 u; } bits;
            bits.f = radius;
            __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(bits.u));
            __asm__("vmulx.xyz %0, %1, %2x"
                    : "=j"(step) : "0"(*(vu0_q *)(state + 0x90)), "j"(scale));
            __asm__("vadd.xyz %0, %1, %2"
                    : "=j"(pos) : "0"(*(vu0_q *)(state + 0x70)), "j"(step));
            *(vu0_q *)(obj + 0x10) = pos;
        }
        ++*(s32 *)(state + 0xA8);
        func_004493E8(D_00222A9C, func_L01_0042B930, obj);
        if (*(u16 *)(obj + 0x6A) >= 91) {
            func_0046BDD0(obj);
            return;
        }
    }
    age = *(u16 *)(obj + 0x6A);
    if (age < 0xFFFF) {
        *(u16 *)(obj + 0x6A) = age + 1;
    }
}
