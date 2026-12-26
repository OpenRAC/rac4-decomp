/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_10.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xB];
    u8 hit_index;
    u8 pad2D[0x43];
    f32 scale;
    u8 pad74[0x38];
    s16 *vars;
    u8 padB0[0x30];
    vu0_q basis_z;
} Moby;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} Record;

typedef struct {
    u8 pad0[0x2C];
    f32 damage;
} Hit;

typedef struct {
    f32 x, y, z;
} Point;

extern Record damage_queue[];
extern f32 D_0022278C;
extern s32 zero_vector[2];
extern Point short_fuse_barrel_puff_offsets[4];
extern Hit *moby_damage_get(Moby *, s32, s32);
extern s32 rand_int(s32, s32);
extern s32 timer_tick_short(s16 *);
extern void moby_set_state(Moby *, s32, s32);
extern void moby_get_bangle_mask(Moby *, s32 *, s32 *);
extern vu0_q moby_local_to_world(void *, vu0_q, f32, f32, f32);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void moby_spawn_particles(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern void breakable_drop_bolts(Moby *);
extern void sound_stop_by_index(s32, Moby *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void moby_delete(Moby *);
extern void explosive_barrel_emit_end_sparks_l10(Moby *);

/* Runs a barrel that is set off by a hit: it waits, burns down while hits shorten its time, and then blows up.
 * position is read before it is set, as on the disc: the lq $a1 in front of `moby_local_to_world`. */

void explosive_barrel_update_short_fuse_l10(Moby *moby) {
    s16 *fuse = moby->vars;
    Hit *hit;

    switch (moby->state) {
    case 0:
        *fuse = rand_int(70, 90);
        moby->hit_index = 0xFF;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby->hit_index == 0xFF || (&damage_queue[0] + moby->hit_index)->moby != moby) {
            hit = 0;
        } else {
            hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
        }
        if (hit != 0) {
            sound_play_moby(0, 4, moby);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        timer_tick_short(fuse);
        if (*fuse <= 0 || D_0022278C > 0.9f) {
            moby_set_state(moby, 3, -1);
        }
        if (moby->hit_index == 0xFF || (&damage_queue[0] + moby->hit_index)->moby != moby) {
            hit = 0;
        } else {
            hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
        }
        if (hit != 0) {
            *fuse -= (s32)(hit->damage * 2.0f);
            moby->hit_index = 0xFF;
        }
        explosive_barrel_emit_end_sparks_l10(moby);
        break;
    case 3: {
        vu0_q position[1];
        vu0_q vector;
        vu0_q direction;
        s32 source;
        s32 shift;

        moby_get_bangle_mask(moby, &source, &shift);
        vector = moby_local_to_world(moby, position[0], moby->scale * short_fuse_barrel_puff_offsets[1].x, moby->scale * short_fuse_barrel_puff_offsets[1].y,
                                    moby->scale * short_fuse_barrel_puff_offsets[1].z);
        position[0] = vector;
        vector = *(vu0_q *)zero_vector;
        explosion_spawn(position[0], 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, moby->scale * 5.5f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0,
                      0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0,
                      0, 0, vector);
        direction = vu0_resize_at(&moby->basis_z, 6.0f * 0.016666668f);
        moby_spawn_particles(moby, source, direction, 1, 0x23, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
        breakable_drop_bolts(moby);
        sound_stop_by_index(0, moby);
        sound_play_moby(1, 0, moby);
        moby_delete(moby);
        break;
    }
    }
}
