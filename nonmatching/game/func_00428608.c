/* Not matching yet: SIZE ours 348 / disc 356 (tools/try_func.py func_00428608 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf5 */
#include "vu0.h"
typedef struct {
    vu0_q f0;
    f32 f10;
    f32 f14;
    s32 f18;
    u8 *f1C;
    f32 f20;
    u8 pad24[0xC];
} Ent1;

extern Ent1 D_00222EC0[];
extern f32 func_00472690(void);
extern f32 func_00472630(f32, f32);
extern f32 func_004725D8(f32, f32);
extern void func_004EA1C8(vu0_q *, vu0_q *, s32);

/* Claims a free slot for a new swirl piece and aims it around the hero's object. */
void func_00428608(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 i;

    for (i = 0; i < 0xC; i++) {
        Ent1 *e = &D_00222EC0[i];
        if (e->f1C == 0) {
            vu0_q dir;
            vu0_q pos;
            e->f1C = moby;
            e->f10 = func_00472690();
            e->f14 = func_00472630(1200.0f, 1400.0f) * 0.0174532924f * 0.016666668f;
            e->f18 = 0x25;
            e->f20 = func_004725D8(0.3f, 0.4f);
            func_004EA1C8((vu0_q *)(*(u8 **)(*(u8 **)(vars + 0x1C) + 0x2EF0) + 0x10), &dir, 0);
            pos = *(vu0_q *)(*(u8 **)(*(u8 **)(vars + 0x1C) + 0x2EF0) + 0x10);
            e->f0 = vu0_resize(vu0_cross_xyz(pos, vu0_add_xyz(pos, dir), pos), e->f20);
            break;
        }
    }
}
