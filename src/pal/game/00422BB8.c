/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct Type2 {
    u8 pad0[0x40];
    vu0_q f40;
    vu0_q f50;
    u8 pad60[0x1C];
    s16 f7C;
} Type2;

typedef struct Type1 {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Type2 *fAC;
} Type1;

extern void func_004EB800(s32 id, vu0_q *dir, s32 a, s32 b);
extern void func_004EB098(vu0_q *pos, vu0_q *dir, f32 scale);
extern s16 func_004EDE40(void *arg0);
extern void func_004EEDC8__pal(vu0_q *dst, vu0_q *src, s32 flags);

// Saves obj's position into its child at +0x50, offsets the position by the child's vector at +0x40 (xyz only),
// passes that vector on to func_004EB800 and func_004EB098, then fixes the position when func_004EDE40(0) is set.
void func_00422BB8(Type1 *obj) {
    vu0_q *where = &obj->f10;
    Type2 *p = obj->fAC;
    vu0_q pos;

    p->f50 = obj->f10;
    __asm__("vadd.xyz %0, %1, %2" : "=j"(pos) : "0"(obj->f10), "j"(p->f40));
    obj->f10 = pos;
    func_004EB800(p->f7C, &p->f40, 0, 0);
    func_004EB098(where, &p->f40, 0.0048f);
    if (func_004EDE40(0)) {
        func_004EEDC8__pal(where, where, 0);
    }
}
