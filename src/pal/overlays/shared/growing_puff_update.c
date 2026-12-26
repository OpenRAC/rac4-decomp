/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} MobyClass;

typedef struct {
    f32 start_scale;
    f32 peak_scale;
    f32 base_height;
    s32 start_frame;
    u8 is_rising;
} GrowingPuffVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[3];
    u8 alpha;
    MobyClass *class_data;
    u8 pad28[0x70 - 0x28];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    GrowingPuffVars *pvars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
    vu0_q fF0;
} Moby;

extern void moby_delete_pal(void *);
extern s32 lerp_int(s32, s32, f32);
extern f32 lerp_float_pal(f32, f32, f32);
extern void matrix_get_euler_angles_pal(void *, void *);
extern vu0_q gravity_get_direction(vu0_q, s32);
extern void matrix_turn_half_away(void *, vu0_q, void *);

extern s32 game_frame_count;
extern s32 D_0021EEA8;

/* Grow a puff over about a second: its size and height follow its age, it fades in at the start and out at the end, and then it is deleted. */
void growing_puff_update(Moby *moby)
{
    f32 basis[12];
    GrowingPuffVars *vars = moby->pvars;
    f32 time = game_frame_count - vars->start_frame;
    f32 length = (((s32)moby >> 8) % 20 * 5 + 2) / 6 + 50;
    f32 age = time / length;
    f32 fade;

    if (vars->is_rising) {
        f32 size = moby->class_data->scale * 20.0f;
        f32 drop = age * 9.0f;
        f32 z;

        moby->scale = size * age;
        z = vars->base_height + (age * 7.0f - drop * age) - age * 4.0f;
        moby->position = vu0_set_z(moby->position, vu0_float_x(z));
    } else if (age < 0.33333299f) {
        moby->scale = moby->class_data->scale * lerp_float_pal(vars->start_scale, vars->peak_scale, age * 3.0f);
    } else {
        f32 rest = (age - 0.33333299f) * 1.5f;
        f32 z;

        moby->scale = moby->class_data->scale * lerp_float_pal(vars->peak_scale, vars->peak_scale + vars->peak_scale, rest);
        z = vars->base_height + lerp_float_pal(0.0f, moby->scale / moby->class_data->scale * -0.75f, rest);
        moby->position = vu0_set_z(moby->position, vu0_float_x(z));
    }
    if (age < 0.1f) {
        fade = 10.0f;
        fade *= age;
        fade = fade < 0.0f ? 0.0f : fade;
        moby->alpha = lerp_int(0, 0x80, fade);
    } else if (age > 0.9f) {
        fade = 1.0f;
        fade -= age;
        fade *= 10.0f;
        fade = fade < 0.0f ? 0.0f : fade;
        moby->alpha = lerp_int(0, 0x80, fade);
    } else {
        moby->alpha = 0x80;
    }
    if (D_0021EEA8) {
        matrix_turn_half_away(moby->basis, gravity_get_direction(moby->position, 0), basis);
        matrix_get_euler_angles_pal(moby->basis, &moby->fF0);
    }
    if (age >= 1.0f)
        moby_delete_pal(moby);
}
