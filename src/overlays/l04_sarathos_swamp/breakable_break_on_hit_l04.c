/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_04.h"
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
extern u128 vector_limit_length(u128, f32);
extern void moby_break_into_pieces(u8 *, s32, u128, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, f32, f32, s32, s32, s32, s32, s32);
extern void breakable_leave_remains(u8 *);
extern void moby_delete(void *);


/* Reacts to a hit on the object's slot: debris burst thrown along the hit, a sound, then removes it. */
void breakable_break_on_hit_l04(u8 *moby) {
    u8 *hit;

    if (moby[0x2C] == 0xFF || (&damage_queue[0] + moby[0x2C])->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        f32 t;
        f32 spread;
        vu0_q direction;

        t = (f32)hit[0x29] * 15.0f;
        spread = t * 0.25f;
        t = rand_range(t - spread, t + spread);
        direction = vector_limit_length(vu0_resize_copy(*(vu0_q *)(hit + 0x10), t * 0.016666668f), 0.283333361f);
        moby_break_into_pieces(moby, 0xF, direction, 5.0f, 9.0f, 5.0f, 9.0f, 0xFF, 30.0f, -1.0f, 0xB4, 0, 0, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
        breakable_leave_remains(moby);
        sound_play_moby(0, 0, moby);
        moby_delete(moby);
    }
}
