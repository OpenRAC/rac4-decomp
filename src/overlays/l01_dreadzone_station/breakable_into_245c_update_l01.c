/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x9];
    u8 f29;
} Hit;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} HitSlot;

struct Moby {
    u8 pad0[0x2C];
    u8 hit_slot;
};

extern HitSlot hit_records[];
extern Hit *moby_damage_get(Moby *, s32, s32);
extern f32 rand_range(f32, f32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern void moby_get_bangle_mask(Moby *, s32 *, s32 *);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32,
                          s32, s32, s32, s32);
extern void breakable_drop_bolts(Moby *);
extern void moby_spawn_copy(Moby *, s32, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void moby_delete(Moby *);

/* When the moby has been hit, throws it back with a random speed along the hit direction, spawns the
 * effect and the sound and removes it. */
void breakable_into_245c_update_l01(Moby *moby) {
    Hit *hit;

    if (moby->hit_slot == 0xFF || (&hit_records[0] + moby->hit_slot)->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        f32 force = hit->f29 * 8.0f;
        f32 spread = force * 0.25f;
        f32 speed = rand_range(force - spread, force + spread);
        vu0_q push = vector_limit_length(vu0_resize_copy(hit->position, speed * (1.0f / 60.0f)), 0.28333336114883423f);
        s32 bone;
        s32 other;

        moby_get_bangle_mask(moby, &bone, &other);
        moby_break_into_pieces(moby, bone, push, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f,
                      0, 3, 0, 0);
        breakable_drop_bolts(moby);
        moby_spawn_copy(moby, 0x245C, 0);
        sound_play_moby(0, 0, moby);
        moby_delete(moby);
    }
}
