/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef struct {
    u8 pad0[0xC0];
    vu0_q rows[3];
} Target;

typedef struct {
    u8 pad0[8];
    Target *target;
    u8 padC[4];
    f32 progress;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    s32 f0;
    u32 f4;
    u32 f8;
    f32 fC;
    f32 f10;
} Params;

extern Params target_shell_params;
extern s32 draw_camera[1];
extern s32 game_frame_count[1];
extern vu0_q moby_cover_sphere_get(void *);
extern f32 lerp_float(f32, f32, f32);
extern s32 color_mix(s32, s32, f32);
extern void round_shell_draw(void *, vu0_q *, void *, s32, f32);

static __inline__ vu0_q add_w(vu0_q v, vu0_q x) {
    __asm__("vaddx.w %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ void scaled_frame(vu0_q *out, const vu0_q *rows, f32 scale) {
    vu0_q factor;

    out[0] = rows[0];
    out[1] = rows[1];
    out[2] = rows[2];
    vu0_store_unit(&out[3]);
    factor = vu0_float_x(scale);
    out[0] = vu0_scale_xyz(out[0], factor);
    out[1] = vu0_scale_xyz(out[1], factor);
    out[2] = vu0_scale_xyz(out[2], factor);
}

/* Draws a shell around the target with its axes, shrinking toward it as the progress value goes
   from 0 to 1. */
void target_shell_draw(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q matrix[4];
    vu0_q pos;
    f32 t;

    if (vars == 0 || vars->target == 0) {
        return;
    }
    pos = moby_cover_sphere_get(vars->target);
    t = vars->progress;
    pos = add_w(pos, vu0_float_x((1.0f - t) * 1.5f));
    target_shell_params.fC = lerp_float(0.0f, 0.1f, t);
    target_shell_params.f10 = lerp_float(0.0f, 0.4f, t);
    target_shell_params.f4 = color_mix(0xFFD0A0, 0x20FFD0A0, t);
    target_shell_params.f8 = color_mix(0xFFD0A0, 0xA0FFD0A0, t);
    scaled_frame(matrix, vars->target->rows, vec_w(pos));
    matrix[3] = pos;
    round_shell_draw(draw_camera, matrix, &target_shell_params, 0, (f32)(((s32)moby + game_frame_count[0]) % 60) / 60.0f);
}
