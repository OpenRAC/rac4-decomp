/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"

typedef struct {
    u8 p0[0x2C];
    u8 hit;
    u8 generation[0x70 - 0x2D];
    f32 scale;
    u8 p74[0xC0 - 0x74];
    vu0_q fC0;
} Moby;

typedef struct {
    u8 p0[0x3C];
    Moby *moby;
} Record;

typedef struct {
    u8 p0[0x10];
    vu0_q dir;
    u8 p20[9];
    u8 power;
} DamageRecord;

extern f32 D_0022260C[2];
extern Record damage_queue[];
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void moby_delete(Moby *);
extern void moby_get_bangle_mask(Moby *, s32 *, s32 *);
extern f32 rand_range(f32, f32);
extern DamageRecord *moby_damage_get(Moby *, s32, s32);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern vu0_q vector_limit_length(vu0_q, f32);
extern void breakable_drop_bolts(Moby *);
extern void effect_spawn_particle_burst(vu0_q, vu0_q, s32, s32, s32, f32, f32, f32);
extern vu0_q moby_local_to_world(Moby *, vu0_q, f32, f32, f32);
extern void shard_burst_spawn(Moby *, vu0_q, f32, s32, s32, vu0_q, f32, f32, f32, s32, void *, s32);

/* The hit an object took last, if the record is still its own. */
static __inline__ DamageRecord *last_hit(Moby *moby) {
    if (moby->hit == 0xFF || (&damage_queue[0] + moby->hit)->moby != moby) {
        return 0;
    }
    return moby_damage_get(moby, 0xFFFFFFF, 0);
}

/* A random value within a part of another. */
static __inline__ f32 about(f32 value, f32 part) {
    part = value * part;
    return rand_range(value - part, value + part);
}

/* Breaks an object that was hit: throws its pieces the way of the blow, with smoke and splinters where there is time for them.
 * pos is read before it is set, as on the disc: the lq $a1 in front of `moby_local_to_world`. */

void breakable_update_with_splinters(Moby *moby) {
    DamageRecord *hit = last_hit(moby);

    if (hit != 0) {
        vu0_q saved[2];
        vu0_q blow = vector_limit_length(vu0_resize_copy_in(hit->dir, about(hit->power * 10.0f, 0.25f) * 0.016666668f, saved), 0.28333336f);
        vu0_q pos[1];
        vu0_q vector;
        vu0_q dir, drift;
        s32 kind, count;

        moby_get_bangle_mask(moby, &kind, &count);
        if (D_0022260C[0] < 0.9f) {
            dir = moby->fC0;
            dir = vu0_scale_xyz(dir, vu0_const_x(0x3DAAAAAB));
            vector = moby_local_to_world(moby, pos[0], moby->scale * 7.0f, 0.0f, moby->scale * 16.0f);
            pos[0] = vector;
            /* FAKEMATCH: vector is set again only so that cse1 takes pos[0] below from $v0, where the call left it, and not from vector: the disc
             * schedules the arguments that way. */
            vector = dir;
            shard_burst_spawn(moby, pos[0], moby->scale * 2.5f, 24, 1, vector, 2.0f, 0.5f, 1.5f, 0x50404040, 0, 180);
            dir = vu0_add_z(dir, vu0_const_x(0x3E19999A));
            dir = vu0_scale_xyz(dir, vu0_const_x(0x3E800000));
            effect_spawn_particle_burst(pos[0], dir, 10, 0x80808080, 0, 0.0066666673f, 1.0f, 1.03f);
            drift = moby->fC0;
            drift = vu0_scale_xyz(drift, vu0_const_x(0x3CCCCCCE));
            pos[0] = moby_local_to_world(moby, pos[0], moby->scale * 5.5f, 0.0f, moby->scale * 16.0f);
            explosion_spawn(pos[0], 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, moby->scale * 3.0f, 0.0f, 0.0f, 2.0f, 0, 1, 1, 0, 0, 0,
                          0x80800, 0, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080,
                          0x808080, 0, 0, 0, drift);
        }
        moby_break_into_pieces(moby, kind, blow, 3.0f, 5.0f, 3.0f, 5.0f, 0xFF, 180, 0, 0, 25.0f, -1.0f, 1.0f, 1.0f, 35, 0, 3, 0, 0);
        breakable_drop_bolts(moby);
        sound_play_moby(0, 0, moby);
        moby_delete(moby);
    }
}
