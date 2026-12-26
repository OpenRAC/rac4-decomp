/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_08.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    vu0_q velocity;
    u8 pad20[9];
    u8 damage;
    u8 pad2A[0x12];
    u8 *moby;
} Hit;

typedef struct {
    u8 pad0[0x3C];
    u8 *moby;
} HitSlot;

extern HitSlot hit_records[];
extern u8 *moby_damage_get(u8 *, s32, s32);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern f32 rand_range_pal(f32, f32);
extern u128 vector_limit_length(u128, f32);
extern void moby_get_bangle_mask(u8 *, s32 *, s32 *);
extern void moby_break_into_pieces(u8 *, s32, u128, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void breakable_drop_bolts(u8 *);
extern void moby_spawn_copy(u8 *, s32, s32);
extern void moby_delete_pal(void *);


/* Reacts to a hit on the object's slot: debris burst thrown along the hit, a sound, then removes it. */
void breakable_into_2412_update_l08(u8 *moby) {
    u8 *hit;
    s32 first;
    s32 second;

    if (moby[0x2C] == 0xFF || (&hit_records[0] + moby[0x2C])->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        f32 t;
        f32 spread;
        vu0_q direction;

        t = (f32)hit[0x29] * 8.0f;
        spread = t * 0.25f;
        t = rand_range_pal(t - spread, t + spread);
        direction = vector_limit_length(vu0_resize_copy(*(vu0_q *)(hit + 0x10), t * 0.020000001f), 0.34000003f);
        moby_get_bangle_mask(moby, &first, &second);
        moby_break_into_pieces(moby, first, direction, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, -1.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
        breakable_drop_bolts(moby);
        moby_spawn_copy(moby, 0x2412, 0);
        sound_play_moby_pal(0, 0, moby);
        moby_delete_pal(moby);
    }
}
