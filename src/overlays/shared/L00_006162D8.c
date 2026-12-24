/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x10];
    u8 drawn;
    u8 pad32[2];
    u16 flags;
} Moby;

typedef struct {
    Moby *moby;
    s16 f4;
    s16 joint;
    u8 pad8[3];
    s8 alpha;
} Vars;

typedef struct {
    u8 f0;
    u8 blend;
    u8 texture;
    u8 render;
    u32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern vu0_q D_0022C9C0[];
extern s32 func_L00_005E7AC0(u32 *, s32);
extern void func_0046C978(Moby *, s32, vu0_q *);
extern void func_00490AC8(Particle *);

/* Follows its object or one of its joints, a little towards the camera; fades in while the object is drawn and out
 * otherwise, and frees itself once the object is gone and it has faded. */
void func_L00_006162D8(Particle *p) {
    Vars *vars;
    Moby *moby;
    vu0_q position;
    vu0_q offset;
    s32 alpha;
    s32 limit;

    if (p == 0) {
        return;
    }
    vars = &p->vars;
    p->angle++;
    moby = vars->moby;
    if (moby == 0 || moby->state == 0xFE || moby->state == 0xFD) {
        if (func_L00_005E7AC0(&p->color, 4)) {
            func_00490AC8(p);
        }
        return;
    }
    alpha = (s32)p->color >> 24;
    limit = vars->alpha;
    if (moby->drawn != 0 && !(moby->flags & 2)) {
        if (alpha < limit) {
            alpha += 4;
            if (limit < alpha) {
                alpha = limit;
            }
        }
    } else {
        alpha -= 4;
        if (alpha < 0) {
            alpha = 0;
        }
    }
    p->color = (p->color & 0xFFFFFF) | (alpha << 24);
    if (vars->joint == -1) {
        p->position = vars->moby->position;
        return;
    }
    func_0046C978(vars->moby, vars->joint, &position);
    offset = vu0_sub_xyz(D_0022C9C0[0], position);
    offset = vu0_resize_at(&offset, 0.4f);
    p->position = vu0_add_xyz(position, offset);
}
