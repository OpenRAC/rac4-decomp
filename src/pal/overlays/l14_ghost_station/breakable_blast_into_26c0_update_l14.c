/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_14.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xC];
    u8 hit_slot;
    u8 pad2D[0x43];
    f32 scale;
    u8 pad74[0x5C];
    vu0_q fD0;
} Moby;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} Record;

extern Record hit_records[];
extern f32 D_L14_0022270C;

extern u8 *moby_damage_get(Moby *, s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void moby_get_bangle_mask(Moby *, s32 *, s32 *);
extern void moby_spawn_particles_pal(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern vu0_q moby_local_to_world(Moby *, vu0_q, f32, f32, f32);
extern void moby_spawn_copy(Moby *, s32, s32);
extern void explosion_spawn_with_shards(Moby *, vu0_q, vu0_q, s32, s32, s32, vu0_q, s32, f32, f32, f32, f32, f32);
extern void breakable_drop_bolts(Moby *);
extern void sound_play_moby_pal(s32, s32, Moby *);
extern void moby_delete_pal(Moby *);

/* Once the moby is hit, throws its parts off along its third axis, makes a blast of its size while that is switched on, and
 * removes it. position[0] is read before it is set, as on the disc: it is an argument of the call that sets it. */
void breakable_blast_into_26c0_update_l14(Moby *moby) {
    u8 *hit;

    if (moby->hit_slot == 0xFF || (&hit_records[0] + moby->hit_slot)->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        f32 speed = rand_range_pal(3.75f, 6.25f);
        vu0_q saved[2];
        vu0_q position[1];
        vu0_q way;
        s32 a;
        s32 b;

        way = vu0_resize_copy_in(moby->fD0, speed * 0.020000001f, saved);
        moby_get_bangle_mask(moby, &a, &b);
        moby_spawn_particles_pal(moby, a, way, 1, 0x23, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
        if (D_L14_0022270C < 0.9f) {
            position[0] = moby_local_to_world(moby, position[0], moby->scale * 0.0f, moby->scale * 8.0f, moby->scale * 0.0f);
            explosion_spawn_with_shards(moby, position[0], way, 0, 0, 1, way, 8, 0.10000001f, moby->scale * 7.0f, moby->scale * 25.0f,
                              moby->scale * 20.0f, moby->scale * 35.0f);
        }
        breakable_drop_bolts(moby);
        moby_spawn_copy(moby, 0x26C0, 0);
        sound_play_moby_pal(0, 0, moby);
        moby_delete_pal(moby);
    }
}
