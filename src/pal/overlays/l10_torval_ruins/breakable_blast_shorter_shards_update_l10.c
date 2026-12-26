/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xC];
    u8 hit_slot;
    u8 pad2D[0x43];
    f32 scale;
    u8 pad74[0x4C];
    vu0_q fC0;
} Moby;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} Record;

extern Record D_002424C0[];
extern f32 D_L10_0022280C;

extern u8 *moby_damage_get(Moby *, s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void moby_get_bangle_mask(Moby *, s32 *, s32 *);
extern void moby_spawn_particles_pal(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern void explosion_spawn_with_shards(Moby *, vu0_q, vu0_q, s32, s32, s32, vu0_q, s32, f32, f32, f32, f32, f32);
extern void breakable_drop_bolts(Moby *);
extern void sound_play_moby_pal(s32, s32, Moby *);
extern void moby_delete_pal(Moby *);

/* Once the moby is hit, throws its parts off along its third axis, makes a blast of its size while that is
 * switched on, and removes it. */
void breakable_blast_shorter_shards_update_l10(Moby *moby) {
    u8 *hit;

    if (moby->hit_slot == 0xFF || (&D_002424C0[0] + moby->hit_slot)->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        f32 speed = rand_range_pal(3.75f, 6.25f);
        vu0_q way;
        s32 a;
        s32 b;

        way = vu0_resize_at(&moby->fC0, speed * 0.020000001f);
        moby_get_bangle_mask(moby, &a, &b);
        moby_spawn_particles_pal(moby, a, way, 1, 0x23, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
        if (D_L10_0022280C < 0.9f) {
            explosion_spawn_with_shards(moby, moby->position, way, 0, 0, 1, way, 8, 0.10000001f, moby->scale * 7.0f, moby->scale * 20.0f,
                              moby->scale * 20.0f, moby->scale * 35.0f);
        }
        breakable_drop_bolts(moby);
        sound_play_moby_pal(0, 0, moby);
        moby_delete_pal(moby);
    }
}
