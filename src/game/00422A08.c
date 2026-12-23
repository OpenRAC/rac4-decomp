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

extern void func_004EA8D0(s32 id, vu0_q *dir, s32 a, s32 b);
extern void func_004EA168(vu0_q *pos, vu0_q *dir, f32 scale);
extern s16 func_004EDE40(void *arg0);
extern void func_004EDD90(vu0_q *dst, vu0_q *src, s32 flags);

// Saves obj's position into its child at +0x50, offsets the position by the child's vector at +0x40 (xyz only),
// passes that vector on to func_004EA8D0 and func_004EA168, then fixes the position when func_004EDE40(0) is set.
void func_00422A08(Type1 *obj) {
    vu0_q *where = &obj->f10;
    Type2 *p = obj->fAC;
    vu0_q pos;

    p->f50 = obj->f10;
    __asm__("vadd.xyz %0, %1, %2" : "=j"(pos) : "0"(obj->f10), "j"(p->f40));
    obj->f10 = pos;
    func_004EA8D0(p->f7C, &p->f40, 0, 0);
    func_004EA168(where, &p->f40, 0.0033333334f);
    if (func_004EDE40(0)) {
        func_004EDD90(where, where, 0);
    }
}
