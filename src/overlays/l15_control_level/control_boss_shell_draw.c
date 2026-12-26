/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x260];
    f32 progress;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q rows[3];
} Moby;

typedef struct {
    s32 f0;
    s32 color;
    s32 edge;
    f32 low;
    f32 high;
} ShellStyle;

extern s32 D_002224A8[1];
extern s32 game_frame_count[1];
extern ShellStyle control_boss_shell_params;
extern f32 lerp_float(f32, f32, f32);
extern s32 color_mix(s32, s32, f32);
extern void round_shell_draw(void *, vu0_q *, void *, s32, f32);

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

/* Draws a round shell around the object, slightly below it, that shrinks and changes color with
   the progress value in pvars. */
void control_boss_shell_draw(Moby *moby) {
    vu0_q matrix[4];
    vu0_q pos;
    Vars *vars = moby->vars;
    f32 progress;

    if (vars == 0) {
        return;
    }
    progress = vars->progress;
    pos = moby->pos;
    pos = vu0_add_z(pos, vu0_const_x(0xBF800000));
    pos = vu0_set_w(pos, vu0_w_bits(0x40E00000));
    pos = vu0_add_w(pos, vu0_float_x((1.0f - progress) * 7.0f));
    control_boss_shell_params.low = lerp_float(0.0f, 0.1f, progress);
    control_boss_shell_params.high = lerp_float(0.0f, 0.4f, progress);
    control_boss_shell_params.color = color_mix(0xFFD0A0, 0x20FFD0A0, progress);
    control_boss_shell_params.edge = color_mix(0xFFD0A0, 0xA0FFD0A0, progress);
    scaled_frame(matrix, moby->rows, vu0_lane_w_fp(pos));
    matrix[3] = pos;
    round_shell_draw(D_002224A8, matrix, &control_boss_shell_params, 0, (f32)(((s32)moby + game_frame_count[0]) % 60) / 60.0f);
}
