/* cflags: @divpad -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad00[0x46];
    u8 kind;
} Class;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[4];
    Class *class;
    u8 pad28[0xC];
    u16 mode;
    u8 pad36[0xE0 - 0x36];
    vu0_q up;
} Moby;

typedef struct {
    u8 pad00[0xF0];
    vu0_q eye;
    u8 pad100[0x2659 - 0x100];
    u8 climbing;
    u8 pad265A[0x2CF0 - 0x265A];
    vu0_q basis[3];
} Player;

extern Moby *target_mobys[];
extern f32 *moby_get_damage_vars(Moby *);
extern f32 auto_aim_score_target_first_person(Player *, Moby *, vu0_q *, f32, f32, f32, s32 *, vu0_q *);
extern f32 auto_aim_score_target(Player *, Moby *, f32, f32, f32, f32, s32 *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);

static __inline__ void copy_rows(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = vu0_axis_w();
}

typedef struct {
    vu0_q q;
} Vector;

/* Finds the best target of a kind (-1 for any) for the player: the lowest score, not rejected, and in sight when that is asked for. */
Moby *auto_aim_find_target(Player *player, f32 range, f32 angle, vu0_q *direction, s32 kind, s32 sight, f32 max_angle, f32 max_slope) {
    vu0_q inverse[4];
    Moby *best = 0;
    f32 lowest = 1.0e8f;
    Moby *moby;
    s32 i;

    if (player->climbing != 0) {
        copy_rows(inverse, player->basis);
        vu0_transpose(inverse, inverse);
    }
    for (i = 0; (moby = target_mobys[i]) != 0; i++) {
        s32 rejected;
        f32 score;

        if (kind != -1 && moby->class->kind != kind) {
            continue;
        }
        if (kind == 5) {
            f32 *health = moby_get_damage_vars(moby);

            if (health == 0 || *health == 0.0f) {
                continue;
            }
        }
        if (!(moby->mode & 0x1000)) {
            continue;
        }
        if (player->climbing != 0) {
            score = auto_aim_score_target_first_person(player, moby, direction, range, max_angle, max_slope, &rejected, inverse);
        } else {
            score = auto_aim_score_target(player, moby, angle, range, max_angle, max_slope, &rejected);
        }
        if (rejected == 0 && score < lowest) {
            if (sight != 0) {
                vu0_q unit;
                Vector from, to;

                from.q = player->eye;
                unit = moby->up;
                vu0_normalize(&unit);
                to.q = unit;
                to.q = vu0_add_xyz(to.q, moby->pos);
                if (coll_test_line(&from.q, &to.q, 2, 0, 0) != 0) {
                    continue;
                }
            }
            lowest = score;
            best = moby;
        }
    }
    return best;
}
