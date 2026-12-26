/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    s32 sound;
    s32 min;
    s32 max;
    s32 timer;
    s32 handle;
} Vars;

extern vu0_q camera_position_l00_menu[];
extern char *sound_from_handle(s16);
extern s32 timer_tick_pal(s32 *);
extern s32 sound_def_play_level(s32, s32, void *, s32);
extern vu0_q vector_random_in_box(f32);
extern s32 rand_below_pal(s32);

static __inline__ s32 in_box(vu0_q p, vu0_q extent) {
    s32 inside = 0;
    if (fabs_asm(vec_x(p)) <= fabs_asm(vec_x(extent)) + 1.0f && fabs_asm(vec_y(p)) <= fabs_asm(vec_y(extent)) + 1.0f &&
        fabs_asm(vec_z(p)) <= fabs_asm(vec_z(extent)) + 1.0f) {
        inside = 1;
    }
    return inside;
}

/* Update of a box that plays one-shot sounds: while the camera is inside and the sound is not already
   playing, each time the timer runs out it plays it at a random point of the box. extent is read before it
   is set, as on the disc: only its w is left. */
void sound_box_random_update(u8 *zone) {
    vu0_q local, extent;
    f32 radius;
    s32 acc;
    vu0_q xy;
    Vars *vars;

    local = vu0_sub_xyz(camera_position_l00_menu[0], *(vu0_q *)(zone + 0x40));
    local = vu0_set_w(local, vu0_w_bits(0));
    radius = *(f32 *)(zone + 0xC);
    xy = vu0_quad_floats(radius, radius);
    extent = vu0_set_xyz(extent, vu0_join(xy, vu0_pair_mixed(radius, 0)));
    local = vu0_turn_acc(local, (vu0_q *)(zone + 0x50), acc);
    extent = vu0_turn_acc(extent, (vu0_q *)(zone + 0x50), acc);
    vars = *(Vars **)(zone + 8);
    if ((u8)in_box(local, extent)) {
        s32 is_busy = 0;
        char *sound = sound_from_handle(vars->handle);
        if (sound && zone == *(u8 **)(sound + 0x40)) is_busy = *(u8 *)(sound + 0x10) != 0;
        if (is_busy) return;
        if (timer_tick_pal(&vars->timer)) {
            vars->handle = sound_def_play_level(vars->sound, 0, zone, 0x400);
            if (vars->handle != -1) {
                vu0_q point = vu0_add_xyz(vu0_turn(vector_random_in_box(1.0f), (vu0_q *)(zone + 0x10)), *(vu0_q *)(zone + 0x40));
                char *playing = sound_from_handle(vars->handle);
                if (playing) *(vu0_q *)(playing + 0x20) = point;
            }
            if (vars->max > 0) vars->timer = (s32)((vars->min + rand_below_pal(vars->max - vars->min)) * 50.0f);
        } else {
            vars->handle = -1;
        }
    }
}
