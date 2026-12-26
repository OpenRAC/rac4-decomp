/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x2C];
    u8 slot;
    u8 pad2D[0x43];
    f32 scale;
    u8 pad74[0x6C];
    vu0_q up;
} Moby;

typedef struct {
    u8 pad0[0x10];
    vu0_q velocity;
    u8 pad20[9];
    u8 damage;
} Hit;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} HitSlot;

extern HitSlot moby_collision_records[];
extern f32 frame_time_fraction;
extern s32 D_00222290[2];
extern Hit *moby_damage_get(Moby *, s32, s32);
extern f32 rand_range(f32, f32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern void moby_get_bangle_mask(Moby *, s32 *, s32 *);
extern void moby_delete(Moby *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void moby_spawn_particles(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);

/* When the object is hit, bursts it: sparks and debris thrown along the hit. */
void moby_burst_when_hit(Moby *moby) {
    Hit *hit;
    s32 first;
    s32 second;

    if (moby->slot == 0xFF || (&moby_collision_records[0] + moby->slot)->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        vu0_q axis = moby->up;
        vu0_q base;
        vu0_q direction;
        f32 t;
        f32 spread;

        vector_limit_length(axis, 1.0f);
        t = (f32)hit->damage * 8.0f;
        base = vu0_scale_xyz(axis, vu0_float_x(moby->scale + moby->scale));
        spread = t * 0.25f;
        t = rand_range(t - spread, t + spread);
        direction = vu0_add_xyz(base, vu0_resize_copy(hit->velocity, t * 0.016666668f));
        direction = vector_limit_length(direction, 0.36666667f);
        moby_get_bangle_mask(moby, &first, &second);
        t = rand_range(2.0f, 4.0f);
        explosion_spawn(*(vu0_q *)((u8 *)moby + 0x10), 0, 0x19, 0x14, 0x14, 0x14, 0x2D, (s16)(s32)t,
                      moby->scale * 13.0f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7,
                      0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                      *(vu0_q *)D_00222290);
        if (frame_time_fraction < 0.9f) {
            moby_spawn_particles(moby, first, direction, 1, 0x23, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f,
                          0xB4, 0, 0);
        } else {
            moby_break_into_pieces(moby, first, direction, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23,
                          1.0f, 1.0f, 0, 3, 0, 0);
        }
        sound_play_moby(0, 0, moby);
        moby_delete(moby);
    }
}
