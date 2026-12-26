/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"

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

extern HitSlot damage_queue[];
extern u8 *moby_damage_get(u8 *, s32, s32);
extern s32 sound_play_moby(s32, s32, void *);
extern f32 rand_range(f32, f32);
extern void moby_get_bangle_mask(u8 *, s32 *, s32 *);
extern void moby_break_into_pieces(u8 *, s32, u128, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void breakable_drop_bolts(u8 *);
extern void moby_delete(void *);


/* Reacts to a hit on the object's slot: debris burst thrown along the hit, a sound, then removes it. */
void breakable_axis_burst_update_l15(u8 *moby) {
    u8 *hit;
    s32 first;
    s32 second;

    if (moby[0x2C] == 0xFF || (&damage_queue[0] + moby[0x2C])->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        vu0_q direction;
        f32 speed;

        speed = rand_range(0.1f, 0.3f) * 0.016666668f;
        direction = vu0_resize_copy(vu0_neg_xyz(*(vu0_q *)(moby + 0xE0)), speed);
        moby_get_bangle_mask(moby, &first, &second);
        moby_break_into_pieces(moby, first, direction, 2.0f, 6.0f, 0.0f, 0.0f, 0xFF, 0xB4, 0, 0, -1.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
        breakable_drop_bolts(moby);
        sound_play_moby(0, 0, moby);
        moby_delete(moby);
    }
}
