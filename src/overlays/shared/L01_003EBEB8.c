/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q pos;
    vu0_q second;
    vu0_q origin;
    vu0_q attached;
    f32 angle[3];
    f32 velocity[3];
    f32 scale[3];
    f32 angle2[3];
    f32 velocity2[3];
    f32 scale2[3];
    s32 timer;
    s32 source;
    u8 *target;
    s32 remaining;
    s32 duration;
    s32 finished;
} ElectricArc;

extern ElectricArc D_00394490[];
extern f32 func_00453B10(f32, f32);
extern f32 func_00453928(f32);
extern f32 func_00453940(f32);
extern u8 *func_00476690(void *);
extern vu0_q func_L01_0059F420(void *, s32);
extern s32 func_004534D0(s32 *);

static __inline__ vu0_q move_xyz(vu0_q old, vu0_q v) {
    __asm__("vmove.xyz %0, %1" : "+j"(old) : "j"(v));
    return old;
}

void func_L01_003EBEB8(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 i;
    ElectricArc *arcs = D_00394490;

    for (i = 0; i < 3; i++) {
        ElectricArc *arc = &arcs[i];
        u8 *record;

        if (arc->source != (s32)moby) {
            continue;
        }
        arc->origin = *(vu0_q *)(vars + 0x50);
        if (arc->remaining) {
            arc->angle[0] = func_00453B10(arc->angle[0], arc->velocity[0] * 100.0f);
            arc->angle[1] = func_00453B10(arc->angle[1], arc->velocity[1] * 100.0f);
            arc->angle[2] = func_00453B10(arc->angle[2], arc->velocity[2] * 100.0f);
            arc->angle2[0] = func_00453B10(arc->angle2[0], arc->velocity2[0] * 100.0f);
            arc->angle2[1] = func_00453B10(arc->angle2[1], arc->velocity2[1] * 100.0f);
            arc->angle2[2] = func_00453B10(arc->angle2[2], arc->velocity2[2] * 100.0f);
        } else {
            arc->angle[0] = func_00453B10(arc->angle[0], arc->velocity[0] * 50.0f);
            arc->angle[1] = func_00453B10(arc->angle[1], arc->velocity[1] * 50.0f);
            arc->angle[2] = func_00453B10(arc->angle[2], arc->velocity[2] * 50.0f);
            arc->angle2[0] = func_00453B10(arc->angle2[0], arc->velocity2[0] * 50.0f);
            arc->angle2[1] = func_00453B10(arc->angle2[1], arc->velocity2[1] * 50.0f);
            arc->angle2[2] = func_00453B10(arc->angle2[2], arc->velocity2[2] * 50.0f);
        }
        {
            f32 x = func_00453928(arc->angle[0]) * arc->scale[0];
            f32 y = func_00453940(arc->angle[1]) * arc->scale[1];
            f32 z = -func_00453940(arc->angle[2]) * arc->scale[2];
            arc->pos = move_xyz(arc->pos, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
        }
        {
            f32 x = func_00453928(arc->angle2[0]) * arc->scale2[0];
            f32 y = func_00453940(arc->angle2[1]) * arc->scale2[1];
            f32 z = -func_00453940(arc->angle2[2]) * arc->scale2[2];
            arc->second = move_xyz(arc->second, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
        }
        if (arc->target) {
            record = func_00476690(arc->target);
            if (record) {
                arc->attached = vu0_add_xyz(vu0_scale_xyz(func_L01_0059F420(arc->target, 1), vu0_load_x(*(f32 *)(record + 0x14))), *(vu0_q *)(arc->target + 0x10));
            } else {
                arc->attached = *(vu0_q *)(arc->target + 0x10);
            }
            arc->attached = vu0_lerp_xyz(arc->origin, arc->attached, vu0_float_x(1.0f - (f32)arc->remaining / (f32)arc->duration));
        }
        if (func_004534D0(&arc->remaining)) {
            if (!arc->finished) {
                arc->finished = 1;
            }
            if (func_004534D0(&arc->timer)) {
                arc->source = 0;
            }
        }
    }
}
