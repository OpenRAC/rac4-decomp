/* cflags: @divpad -mvu0-use-vf0-vf5 */

#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_10.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xC];
    u8 hit_index;
    u8 pad2D[0x43];
    f32 scale;
    u8 pad74[0x4C];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 pad00[0x10];
    vu0_q velocity;
    u8 pad20[9];
    u8 damage;
} Hit;

typedef struct {
    u8 pad00[0x3C];
    Moby *moby;
} HitSlot;

extern HitSlot damage_queue[];
extern s32 D_002227A0[2];

extern void moby_delete_pal(Moby *);
extern void moby_get_bangle_mask(Moby *, s32 *, s32 *);
extern f32 rand_range_pal(f32, f32);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern vu0_q vector_limit_length(vu0_q, f32);
extern void breakable_drop_bolts(Moby *);
extern void effect_spawn_spark_burst(void *, vu0_q, vu0_q, f32, f32, s32, s32, s32, s32, f32, s32);
extern vu0_q moby_local_to_world(Moby *, vu0_q, f32, f32, f32);

/* A vector with length one. */
static __inline__ vu0_q unit_first(vu0_q v, vu0_q *saved, vu0_q *cleared) {
    vu0_q r;
    vu0_q *p = &r;

    r = v;
    vu0_normalize_apart(p, saved, cleared);
    return r;
}

/* The quaternion of a turn around an axis. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle, vu0_q *saved, vu0_q *cleared) {
    vu0_q unit = unit_first(axis, saved, cleared);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    *quat = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), vu0_clear(), lanes);
}

/* A vector turned around an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q in, vu0_q axis, f32 angle, vu0_q *saved, vu0_q *cleared) {
    vu0_q quat;

    axis_quat(&quat, axis, angle, saved, cleared);
    *out = vu0_spin_back(in, vu0_scale(quat, vu0_root2_x()));
}

/* The opposite of a matrix's third row, leaned over its second one. */
static __inline__ void lean(vu0_q *up, const vu0_q *m, vu0_q *saved, vu0_q *cleared) {
    *up = vu0_neg_xyz(m[2]);
    turn_about(up, *up, m[1], 5.0257483f, saved, cleared);
}

/* Once the object is hit, throws its parts off along the hit, sprays sparks from three of its places and removes it.
 * at[0] is read before it is set, as on the disc: it is an argument of the call that sets it. */
void sparking_breakable_update_l10(Moby *moby) {
    Hit *hit;

    if (moby->hit_index == 0xFF || (&damage_queue[0] + moby->hit_index)->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        f32 speed = hit->damage * 9.0f;
        vu0_q throw_velocity;
        vu0_q saved[2];
        vu0_q at[1];
        s32 color, shift;
        vu0_q spark_velocity;

        speed = rand_range_pal(speed * 0.75f, speed * 1.25f);
        throw_velocity = vector_limit_length(vu0_resize_copy_in(hit->velocity, speed * 0.020000001f, saved), 0.34000003f);
        moby_get_bangle_mask(moby, &color, &shift);
        at[0] = moby_local_to_world(moby, at[0], 0.0f, 0.0f, moby->scale * 20.0f);
        lean(&spark_velocity, moby->basis, saved, &saved[1]);
        spark_velocity = vu0_resize_copy_in(spark_velocity, 0.10000001f, saved);
        effect_spawn_spark_burst(D_002227A0, at[0], spark_velocity, 0.2f, 0.2f, 0x28, 0xA, 0x3C, 0xFF1010, 0.0f, 0);
        at[0] = moby_local_to_world(moby, at[0], moby->scale * 1.5f, 0.0f, moby->scale * 22.0f);
        effect_spawn_spark_burst(D_002227A0, at[0], spark_velocity, 0.2f, 0.2f, 0x28, 0xA, 0x3C, 0xFF1010, 0.0f, 0);
        at[0] = moby_local_to_world(moby, at[0], moby->scale * -1.75f, 0.0f, moby->scale * 18.0f);
        effect_spawn_spark_burst(D_002227A0, at[0], spark_velocity, 0.2f, 0.2f, 0x28, 0xA, 0x3C, 0xFF1010, 0.0f, 0);
        moby_break_into_pieces(moby, color, throw_velocity, 0.0f, 0.0f, 0.0f, 0.0f, 0xFF, 0xB4, 0, 0, 20.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
        breakable_drop_bolts(moby);
        sound_play_moby_pal(0, 0, moby);
        moby_delete_pal(moby);
    }
}
