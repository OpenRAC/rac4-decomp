/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 on;
    s32 sound;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern s32 game_frame_count[1];
extern s32 D_L00_00222350[2];
extern s32 draw_camera[2];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern f32 math_sin(f32);
extern void draw_disc_rim_band(void *, const vu0_q *, s32, s32, f32, f32, s32, f32, s32, s32);
extern s32 sound_voice_is_active(s32, void *);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern void sound_stop_by_index(s32, void *);

/* Copies three rows and gives the frame a place. */
static __inline__ void copy_frame(vu0_q *out, const vu0_q *in, vu0_q place) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = place;
}

static __inline__ void scale_row(vu0_q *row, vu0_q k) {
    *row = vu0_scale_xyz(*row, k);
}

/* Draws a pulsing beam along an object while it is on and keeps its sound going; stops the sound when it is off. */
void pulsing_beam_draw(Moby *moby) {
    Vars *vars = moby->vars;

    if (vars->on) {
        vu0_q rows[4];
        vu0_q width_scale;
        s32 color;

        copy_frame(rows, moby->basis, moby->position);
        width_scale = vu0_const_x(0x40066666);
        scale_row(&rows[0], width_scale);
        scale_row(&rows[1], width_scale);
        scale_row(&rows[2], vu0_const_x(0x42C80000));
        gs_set_blend_mode(D_L00_00222350, 1, 1, 1);
        color = (fabs_asm(math_sin(game_frame_count[0] % 300 * 0.017453292f)) * 0.5f + 0.4f) * 128.0f;
        draw_disc_rim_band(draw_camera, rows, (color << 24) | 0xFF8040, 0, -(game_frame_count[0] % 100) / 100.0f, 0.0f, 16, 10.0f, 1, 0);
        if (!sound_voice_is_active(0, moby)) {
            vars->sound = sound_play_moby_pal(0, 4, moby);
        }
    } else if (sound_voice_is_active(0, moby)) {
        sound_stop_by_index(0, moby);
    }
}
