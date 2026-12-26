/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad000[0x1A0];
    s32 f1A0;
    s32 f1A4;
} Pad;

typedef struct {
    u8 pad0000[0x2F00];
    Pad *pad;
} Player;

typedef struct {
    u8 pad000[0x2B8];
    Player *f2B8;
} Seat;

typedef struct {
    u8 pad000[0x248];
    s32 f248;
    s32 f24C;
    u8 pad250[0x268 - 0x250];
    Seat *f268;
    u8 pad26C[4];
    vu0_q f270;
    u8 pad280[0x380 - 0x280];
    vu0_q f380;
} Vars;

typedef struct {
    u8 pad00[0x54];
    u8 anim_id;
    u8 anim_flags;
    u8 pad56[0xAC - 0x56];
    Vars *vars;
} Moby;

extern void moby_set_anim(void *, s32, s32, f32);
extern void moby_set_anim_frame(void *, s32, f32);
extern s32 timer_tick(s32 *);
extern void moby_joint_world_matrix(void *, s32, vu0_q *);
extern void rumble_start_id(s32, void *);
extern s32 shot_net_note_fired(void *, s32, u8, s32, vu0_q *, s32);

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b, vu0_q ones) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), ones);
    return vu0_read_x(saved[0]);
}

#define RESIZE(v, length, held, ones, out)                                                               \
    {                                                                                                    \
        vu0_q saved[2];                                                                                  \
        vu0_q sum;                                                                                       \
        s32 q, bits;                                                                                     \
                                                                                                         \
        vu0_resize_begin(&v, length, vu0_sum_lo_xyz(vu0_mul(out, out), ones), held, out, sum, q);        \
        saved[0] = sum;                                                                                  \
        bits = vu0_low_word(sum);                                                                        \
        if (bits) {                                                                                      \
            vu0_resize_product(out, held, q)                                                             \
        } else {                                                                                         \
            out = vu0_clear_xyz(out);                                                                    \
        }                                                                                                \
    }

/* Turns the two barrels of a gun to the stick, and fires the next one: from its joint to the target, or straight ahead when
 * the target is behind it. */
void vehicle_update_barrels(Moby *moby) {
    Vars *vars = moby->vars;
    Player *player = vars->f268->f2B8;

    if ((player->pad->f1A4 & 0xA8) && vars->f24C == 0) {
        moby_set_anim(moby, vars->f248, 6, 2.0f);
    } else if (player->pad->f1A0 & 0xA8) {
        if (vars->f24C == 6 && moby->anim_id != (vars->f248 ^ 1)) {
            moby_set_anim(moby, vars->f248 ^ 1, 4, 4.0f);
        }
    } else if (moby->anim_flags & 2) {
        moby_set_anim_frame(moby, 2, 0.0f);
    }
    if (timer_tick(&vars->f24C) && (player->pad->f1A0 & 0xA8)) {
        vu0_q m[4];
        vu0_q aim, way, first, second;
        f32 speed = 1.2500001f;
        f32 along;

        moby_joint_world_matrix(moby, vars->f248 + 2, m);
        way = vu0_sub_xyz(vars->f380, m[3]);
        aim = way;
        first = vu0_ones();
        along = dot(way, m[0], first);
        second = first;
        if (along > 0.0f) {
            RESIZE(way, speed, first, second, way)
            aim = way;
        } else {
            RESIZE(vars->f270, speed, second, first, way)
            aim = way;
        }
        rumble_start_id(0x1B, player->pad);
        shot_net_note_fired(player, 0xB, vars->f248, 0, &aim, 1);
        vars->f24C = 8;
        vars->f248 ^= 1;
    }
}
