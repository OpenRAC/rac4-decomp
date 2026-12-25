/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q velocity;
    f32 pitch;
    f32 yaw;
    s16 timer;
    s16 duration;
    s16 scale;
    s16 weight;
    s32 colors[4];
    s32 kind;
    s32 collide;
    s32 texture;
    s16 a;
    s16 b;
} Debris;

extern vu0_q D_00239880;

extern f32 func_00454328(f32, f32);
extern s32 func_004416B0(vu0_q *, vu0_q *, s32, void *, s32);
extern vu0_q func_004FF150__pal(vu0_q, vu0_q);
extern vu0_q func_L01_005A3878(void *, vu0_q, f32);
extern s32 func_00472E40(s32);
extern vu0_q func_004784B8(f32);
extern u8 *func_00492678(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_00698B90(vu0_q, f32);
extern void func_0046C6B0(void *);
extern s32 func_00453D20(s16 *);

static __inline__ void add_to(vu0_q *point, vu0_q step) {
    *point = vu0_add_xyz(*point, step);
}

static __inline__ void add_step(vu0_q *point, const vu0_q *step) {
    *point = vu0_add_xyz(*point, *step);
}

static __inline__ f32 length_at(const vu0_q *v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(*v, *v), vu0_ones()), saved));
}

/* Moves a piece of debris: turns it, flies it with collision and weight, trails smoke for some kinds, shrinks
   it near the end and removes it when its time is up or it leaves the world. */
void func_L01_003DC528(u8 *moby)
{
    Debris *debris = *(Debris **)(moby + 0xAC);
    vu0_q from, puff, spark;
    f32 range;
    s32 fade;
    s32 i;

    *(f32 *)(moby + 0xF0) = func_00454328(*(f32 *)(moby + 0xF0), debris->pitch);
    *(f32 *)(moby + 0xF4) = func_00454328(*(f32 *)(moby + 0xF4), debris->yaw);
    if (debris->collide) {
        from = *(vu0_q *)(moby + 0x10);
        add_step((vu0_q *)(moby + 0x10), &debris->velocity);
        if (func_004416B0(&from, (vu0_q *)(moby + 0x10), 0x1000, moby, 0)) {
            f32 speed;

            debris->velocity = func_004FF150__pal(debris->velocity, D_00239880);
            speed = length_at(&debris->velocity);
            debris->velocity = vu0_resize_at(&debris->velocity, speed * 0.76f);
        }
    } else {
        add_to((vu0_q *)(moby + 0x10), debris->velocity);
    }
    debris->velocity = func_L01_005A3878(moby, debris->velocity,
                                         (f32)debris->weight * 0.0078125f * 0.00040000002f);
    if (debris->kind == 1) {
        if (func_00472E40(2)) {
            range = 1.0f;
            puff = func_004784B8(range);
            puff = vu0_resize_at(&puff, 0.020000001f);
            func_00492678((vu0_q *)(moby + 0x10), &puff, debris->colors[func_00472E40(4)], 0, 0x25, debris->a,
                          debris->b, debris->texture);
        }
    }
    if (debris->kind == 4 || debris->kind == 2) {
        for (i = 0; i < 3; i++) {
            range = 1.0f;
            spark = func_004784B8(range);
            spark = vu0_resize_at(&spark, 0.020000001f);
            func_00492678((vu0_q *)(moby + 0x10), &spark, debris->colors[func_00472E40(4)], 0, 0x25, debris->a,
                          debris->b, debris->texture);
        }
    }
    if (func_L00_00698B90(*(vu0_q *)(moby + 0x10), 0.0f)) {
        func_0046C6B0(moby);
        return;
    }
    fade = debris->duration / 4;
    if (debris->timer < fade) {
        *(f32 *)(moby + 0x70) = (f32)debris->scale * 0.0078125f * (f32)debris->timer / (f32)fade;
    }
    if (func_00453D20(&debris->timer)) {
        func_0046C6B0(moby);
    }
}
