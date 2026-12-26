/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q velocity;
    f32 gravity;
    u8 pad14[4];
    f32 spin_x;
    f32 spin_y;
} DebrisPieceVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    DebrisPieceVars *pvars;
    u8 padB0[0x40];
    f32 roll;
    f32 fF4;
} Type2;

extern vu0_q coll_normal;
extern f32 angle_add_pal(f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern vu0_q vector_reflect_off_plane(vu0_q, vu0_q);
extern vu0_q moby_gravity_move_point(void *, vu0_q, f32);

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* Moves a tumbling piece one step: it turns, bounces off what it meets with four fifths of its
   speed, and falls. */
void debris_piece_move(Type2 *moby) {
    DebrisPieceVars *pvars = moby->pvars;
    struct {
        vu0_q q;
    } previous;

    moby->roll = angle_add_pal(moby->roll, pvars->spin_x);
    moby->fF4 = angle_add_pal(moby->fF4, pvars->spin_y);
    previous.q = moby->position;
    moby->position = vu0_add_xyz(moby->position, pvars->velocity);
    if (coll_test_line(&previous, &moby->position, 2, moby, 0)) {
        sound_play_moby_pal(0, 0, moby);
        pvars->velocity = vector_reflect_off_plane(pvars->velocity, coll_normal);
        pvars->velocity = vu0_resize_at(&pvars->velocity, length_of(pvars->velocity) * 0.76f);
    }
    pvars->velocity = moby_gravity_move_point(moby, pvars->velocity, pvars->gravity * 0.00040000002f);
}
