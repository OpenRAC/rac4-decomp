/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_07.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x2C];
    u8 hit_slot;
    u8 pad2D[0x43];
    f32 scale;
} Moby;

typedef struct {
    u8 pad0[0x10];
    vu0_q velocity;
    u8 pad20[4];
    s32 flags;
    u8 pad28;
    u8 damage;
} Hit;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} HitSlot;

extern HitSlot damage_queue[];
extern Hit *moby_damage_get(Moby *, s32, s32);
extern f32 rand_range_pal(f32, f32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern void moby_get_bangle_mask(Moby *, s32 *, s32 *);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void moby_spawn_particles_pal(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern void breakable_drop_bolts(Moby *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void moby_delete_pal(Moby *);

/* Breaks the object when it is hit: debris thrown along the hit, of a kind that depends on the hit's flags, and removes it. */
void breakable_thrown_debris_update_l07(Moby *moby) {
    Hit *hit;
    s32 first;
    s32 second;

    if (moby->hit_slot == 0xFF || (&damage_queue[0] + moby->hit_slot)->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        f32 t;
        f32 spread;
        vu0_q direction;

        t = (f32)hit->damage * 8.0f;
        spread = t * 0.25f;
        t = rand_range_pal(t - spread, t + spread);
        direction = vector_limit_length(vu0_resize_copy(hit->velocity, t * 0.020000001f), 0.28000003f);
        moby_get_bangle_mask(moby, &first, &second);
        if (hit->flags & 0x88000) {
            moby_spawn_particles_pal(moby, first, direction, 1, 0x1E, moby->scale * 4.0f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f,
                          0xB4, 0, 0);
        } else {
            moby_break_into_pieces(moby, first, direction, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
        }
        breakable_drop_bolts(moby);
        sound_play_moby_pal(0, 0, moby);
        moby_delete_pal(moby);
    }
}
