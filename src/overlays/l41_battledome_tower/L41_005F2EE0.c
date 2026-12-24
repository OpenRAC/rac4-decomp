/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct Type1 Type1;
typedef struct {
    u8 pad0[0x3C];
    s32 (*f3C)(Type1 *, s32, s32, s32, s32);
} Type2;

struct Type1 {
    u8 pad0[0x14];
    Type2 *f14;
    u8 pad18[0x1C10 - 0x18];
    vu0_q f1C10;
    u8 pad1C20[0x10];
    s32 f1C30;
    s32 f1C34;
    s32 f1C38;
    s32 f1C3C;
    u8 pad1C40[0x25CC - 0x1C40];
    s32 f25CC;
};

/* Sets the point and radius an actor heads for and, unless it is already on the way, starts that state. */
void func_L41_005F2EE0(Type1 *self, vu0_q *point, f32 radius, s32 arg3, s32 arg4) {
    self->f1C10 = *point;
    self->f1C10 = vu0_set_w(self->f1C10, vu0_w_float(radius));
    self->f1C30 = 0;
    self->f1C34 = 0;
    if ((u32)(self->f25CC - 100) >= 4) {
        self->f14->f3C(self, 0x66, 2, 0, 1);
        self->f1C34 = 1;
        self->f1C3C = arg3;
        self->f1C38 = arg4;
    }
}
