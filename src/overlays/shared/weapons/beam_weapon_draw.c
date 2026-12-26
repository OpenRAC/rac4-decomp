/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x40];
    vu0_q place;
} Vars;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
} Moby;

extern s32 game_frame_count;
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void beam_weapon_draw_ribbons(Moby *);
extern void beam_bolt_draw(Moby *, vu0_q, f32, f32);

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt_in_slot(vu0_sum_acc(vu0_square(vu0_sub_xyz(a, b)), vu0_ones(), acc), saved));
}

/* Draws the beam between the object and its place, with a picture that moves over seven frames. */
void beam_weapon_draw(Moby *moby) {
    if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD) {
        Vars *vars = moby->vars;
        vu0_q end;
        f32 phase, length;
        f32 whole = 7.0f;

        moby_joint_world_position(moby, 0, &end);
        phase = (f32)(game_frame_count % 7) / whole;
        length = distance(vars->place, end) / 40.0f;
        beam_weapon_draw_ribbons(moby);
        beam_bolt_draw(moby, end, phase, length);
    }
}
