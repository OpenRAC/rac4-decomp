/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 size;
    u8 pad9;
    s16 timer;
    u8 padC[4];
    vu0_q position;
} Particle;

typedef struct {
    vu0_q velocity;
    s32 fade;
    s32 plain;
} Extra;

extern vu0_q D_L00_0022CAC0[2];
extern vu0_q D_00229CE0[2];
extern s32 D_L00_00222690[2];
extern s32 D_L00_002226A4;
extern s32 D_0021DE40;
extern s32 func_00453D20(s16 *);
extern void func_004915B0(void *);
extern void func_004EEDC8__pal(vu0_q *, vu0_q *, s32);
extern f32 func_00454158(f32);

/* Whether a snowflake is far below the camera or its time is over. */
static __inline__ s32 is_over(Particle *particle, Extra *extra) {
    s32 r = 0;

    if (vu0_lane_z(particle->position) - vu0_lane_z(D_L00_0022CAC0[0]) < -7.0f ||
        (extra->plain != 0 && func_00453D20(&particle->timer) != 0)) {
        r = 1;
    }
    return r;
}

/* Moves a snowflake: it fades in, drifts and sways, and fades out when its time is over or it is far below the camera. */
void func_L00_0061B860(Particle *particle) {
    Extra *extra = (Extra *)(particle + 1);
    s32 fade;

    if ((u8)is_over(particle, extra)) {
        fade = extra->fade - 1;
        extra->fade = fade;
        if (fade <= 0) {
            func_004915B0(particle);
            D_L00_002226A4--;
            return;
        }
        particle->color = (particle->color & 0xFFFFFF) + (fade << 24);
    } else if ((particle->color >> 24) < extra->fade) {
        particle->color += 0x1000000;
    }
    if (!((s32)particle & 0x80)) {
        particle->size += 2;
    } else {
        particle->size -= 2;
    }
    particle->position = vu0_add_xyz(particle->position, extra->velocity);
    particle->position = vu0_add_xyz(particle->position, *(vu0_q *)D_L00_00222690);
    func_004EEDC8__pal(&particle->position, &particle->position, 0);
    if (extra->plain == 0) {
        f32 sway = func_00454158((f32)(D_0021DE40 & (particle->timer - 1)) / (f32)particle->timer * 6.2831855f) * 0.020000001f;

        particle->position = vu0_add_xyz(vu0_scale_xyz(D_00229CE0[1], vu0_float_x(sway)), particle->position);
    }
}
