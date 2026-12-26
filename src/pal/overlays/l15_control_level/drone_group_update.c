/* cflags: -mvu0-use-vf0-vf10 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Vars Vars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x49];
    u16 state_frames;
    u8 pad6C[0x40];
    Vars *pvars;
    u8 padB0[0x48];
    f32 yaw;
    s32 padFC;
} Moby;

struct Vars {
    u8 pad0[0x58];
    u8 damage;
    u8 pad59[0x97];
    Moby *center_moby;
    u8 padF4[0x10];
    f32 f104;
    u8 pad108[0x18];
    f32 f120;
};

typedef struct {
    vu0_q f0;
    Moby *f10;
    f32 f14;
    u8 f18;
    u8 f19;
    s16 f1A;
    f32 f1C;
    s32 f20[4];
} Damage;

s32 drone_group_update_frame = 0;
extern s32 game_frame_count;
extern s32 moby_group_max;
extern Moby *moby_array;
extern u16 *moby_group_lists[];
extern s32 zero_vector[2];
extern s32 D_00222518;

extern s32 rand_below_pal(s32);
extern s32 sound_play_class_at(s32, s32, Moby *, s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern void moby_damage_queue_hit_pal(Moby *, Moby *, s32, f32, vu0_q, vu0_q);
extern void damage_record_init_pal(Damage *, Moby *, s32, vu0_q, f32);
extern f32 angle_add_pal(f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, Damage *);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern void drone_group_ring_draw(Moby *);

typedef struct {
    vu0_q q;
} Point;

/* The first list entry of a group. */
static __inline__ u16 *first(s32 group) {
    return moby_group_lists[group];
}

/* Walks the mobys of a group from its first entry: the list ends behind the entry with the top bit. The loops that name
 * the first entry through first() keep a jump to their test at the bottom: jump.c copies a test in front of the loop
 * only when it is at most 20 instructions long, and the inline's copies take it past that. */
#define FOR_GROUP(entry, group, start)                                                                    \
    for (entry = start;                                                                                   \
         (group & 0xFF) != 0xFF && group <= D_002227E0 && entry != NULL &&                                \
         ((s16)entry[-1] >= 0 || entry == start);                                                         \
         entry++)

/* The moby of a list entry. */
static __inline__ Moby *moby_at(s32 index) {
    return moby_array + index;
}

/* The level vector of a length at an angle. */
static __inline__ vu0_q at_angle(f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;

    vu0_q lanes = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0));
}

/* Sets x, y and z of v to such a vector. */
static __inline__ void set_level(vu0_q *v, f32 angle, f32 length) {
    *v = vu0_set_xyz(*v, at_angle(angle, length));
}

/* Once a frame, looks after the group a moby leads: when fewer than three of its mobys are left they are all told to
 * end; a group that waits is sent out to one side; and those that strike hit what is 12 in front of them.
 * end is read before it is set, as on the disc (lqc2 of 0x40($sp)): only its w is left from the read. */
void drone_group_update(Moby *self, s32 group) {
    Vars *vars = self->pvars;
    u16 *entry;
    u16 *scan;
    u16 *left;
    Moby *moby;
    s32 idle;
    s32 busy;
    s32 count;
    s32 lowest;

    if (drone_group_update_frame == game_frame_count) {
        return;
    }
    drone_group_update_frame = game_frame_count;
    idle = 1;
    busy = 0;
    count = 0;
    lowest = 1000;
    FOR_GROUP(scan, group, moby_group_lists[group]) {
        moby = moby_at(*scan & 0x7FFF);
        if (moby == NULL) {
            break;
        }
        if (moby->state != 7) {
            count++;
            if (moby->state_frames < lowest) {
                lowest = moby->state_frames;
            }
        }
        if (moby->state == 2) {
            idle = 0;
            /* FAKEMATCH: no code. loop.c moves a block that leaves the loop out behind it, and the disc has this one in
             * place; the loop notes in the block stop that. do { } while (0) round the store gives idle $t2, not $t4. */
            do {
            } while (0);
            break;
        }
        if (moby->state == 4) {
            busy = 1;
        }
    }
    if (!idle) {
        return;
    }
    if (count < 3) {
        FOR_GROUP(left, group, first(group)) {
            moby = moby_at(*left & 0x7FFF);
            if (moby == NULL) {
                break;
            }
            if (moby->state != 7) {
                moby_damage_queue_hit_pal(self, NULL, 0x800, 1000.0f, moby->position, *(vu0_q *)zero_vector);
            }
        }
        return;
    }
    if (!busy && lowest > 25) {
        f32 turn = -0.7853982f;
        f32 back;

        if (rand_below_pal(2) != 0) {
            turn = 0.7853982f;
        }
        back = -turn;
        sound_play_class_at(1, 0, vars->center_moby, 0, 0x26A8);
        FOR_GROUP(entry, group, first(group)) {
            moby = moby_at(*entry & 0x7FFF);
            if (moby == NULL) {
                break;
            }
            if (moby->state == 3) {
                Vars *state = moby->pvars;

                func_00474368(moby, 4, -1);
                state->f104 = turn;
                state->f120 = back;
            }
        }
    }
    FOR_GROUP(entry, group, moby_group_lists[group]) {
        moby = moby_at(*entry & 0x7FFF);
        if (moby == NULL) {
            break;
        }
        if (moby->state == 4) {
            Damage damage;
            Point end;
            Point start;
            Vars *state = moby->pvars;

            damage_record_init_pal(&damage, self, 0x801, *(vu0_q *)zero_vector, state->damage);
            start.q = moby->position;
            set_level(&end.q, angle_add_pal(moby->yaw, state->f104), 12.0f);
            end.q = vu0_add_xyz(end.q, moby->position);
            coll_test_line(&start.q, &end.q, 0, moby, &damage);
        }
    }
    callback_list_append_pal(&D_00222518, drone_group_ring_draw, self);
}
