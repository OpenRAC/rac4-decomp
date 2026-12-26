/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_08.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x2C - 0x21];
    u8 hit_slot;
} Moby;
typedef struct { u8 pad0[0x10]; vu0_q direction; u8 pad20[0x29 - 0x20]; u8 f29; } DamageHit;
typedef struct { u8 pad0[0x3C]; void *moby; } Record;

extern Record hit_records[];
extern u8 *moby_damage_get(u8 *, s32, s32);
extern f32 rand_range_pal(f32, f32);
extern u128 vector_limit_length(u128, f32);
extern void moby_get_bangle_mask(u8 *, s32 *, s32 *);
extern void moby_spawn_particles_pal(u8 *, s32, u128, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32);
extern void breakable_drop_bolts(u8 *);
extern void sound_play_moby_pal(s32, s32, u8 *);
extern void moby_delete_pal(u8 *);


/* Once the moby is hit, throws it away from the hit and removes it. */
void breakable_particle_burst_update_l08(u8 *moby) {
    u8 *hit;

    if (moby[0x2C] == 0xFF || (&hit_records[0] + moby[0x2C])->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        f32 k = (f32)hit[0x29] * 8.0f;
        f32 range = rand_range_pal(k - k * 0.25f, k + k * 0.25f);
        vu0_q dir;
        u128 vel;
        s32 a;
        s32 b;

        dir = vu0_resize_copy(*(vu0_q *)(hit + 0x10), range * 0.020000001f);
        vel = vector_limit_length((u128)dir, 0.34000003f);
        moby_get_bangle_mask(moby, &a, &b);
        moby_spawn_particles_pal(moby, a, vel, 1, 0x23, 0xFF, 0xB4, 0, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 0);
        breakable_drop_bolts(moby);
        sound_play_moby_pal(0, 0, moby);
        moby_delete_pal(moby);
    }
}
