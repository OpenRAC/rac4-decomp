/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    s8 state;
} Moby;

typedef struct {
    Moby *moby;
    f32 alpha;
    f32 turn;
    s16 frame;
    s16 joint;
    f32 rate;
    f32 length;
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

extern u8 *D_0027690C[];
extern vu0_q D_0022CAC0__pal[];
extern s32 func_00453D20(s16 *);
extern void func_0046D258(Moby *, s32, vu0_q *);
extern void func_004915B0(Particle *);

/* An animated glow on a joint of its object, a little towards the camera: its size settles at 159600 while it turns
 * and it fades in to a peak and out again. Frees itself with the object. */
void func_L00_006155A0(Particle *p) {
    Vars *vars;
    vu0_q position;
    vu0_q offset;

    if (p == 0) {
        return;
    }
    vars = &p->vars;
    if (func_00453D20(&p->life) != 0 || p->vars.moby == 0 || p->vars.moby->state < 0) {
        func_004915B0(p);
        return;
    }
    vars->frame = (vars->frame + 1) & 0xF;
    if (p->size < 159600.0f) {
        p->size += 4788.0f;
        if (159600.0f < p->size) {
            p->size = 159600.0f;
        }
    } else if (159600.0f < p->size) {
        p->size -= 19152.0f;
        if (p->size < 159600.0f) {
            p->size = 159600.0f;
        }
    }
    vars->turn += 0.0012f;
    p->angle = (s32)(vars->turn * 255.0f);
    p->texture = D_0027690C[0][vars->frame];
    if (p->size <= 159600.0f || vars->rate > 0.0f) {
        vars->alpha += vars->rate;
    }
    if (p->size <= 159600.0f) {
        if (0.3f < vars->alpha) {
            vars->rate = -vars->rate;
            vars->alpha += vars->rate;
        } else if (vars->alpha < 0.0f) {
            func_004915B0(p);
            return;
        }
    } else {
        if (0.15f < vars->alpha) {
            vars->rate = -vars->rate;
            vars->alpha += vars->rate;
        } else if (vars->alpha < 0.0f) {
            func_004915B0(p);
            return;
        }
    }
    p->color = (p->color & 0xFFFFFF) + ((s32)(vars->alpha * 256.0f) << 24);
    vars->length += (1.0f - vars->length) * 0.21000001f;
    func_0046D258(vars->moby, vars->joint, &position);
    offset = vu0_sub_xyz(D_0022CAC0__pal[0], position);
    offset = vu0_resize_at(&offset, vars->length);
    p->position = vu0_add_xyz(position, offset);
}
