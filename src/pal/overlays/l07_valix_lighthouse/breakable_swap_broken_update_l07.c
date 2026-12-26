/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_07.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Shape;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[3];
    Shape *class_data;
    u8 pad28[4];
    u8 hit_slot;
    u8 pad2D[4];
    u8 f31;
    u8 pad32[2];
    s16 mode_flags;
    u8 pad36[0x3A];
    f32 scale;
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

extern HitSlot damage_queue[];
extern f32 D_L07_0022250C;
extern Hit *moby_damage_get(Moby *, s32, s32);
extern f32 rand_range_pal(f32, f32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern void moby_get_bangle_mask(Moby *, s32 *, s32 *);
extern void moby_update_bounds(Moby *);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void moby_spawn_particles_pal(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern void breakable_drop_bolts(Moby *);
extern void moby_change_class_keep_scale_l07(Moby *, s32);

/* Breaks the object once when it is hit: debris thrown along the hit, a sound, and the broken shape at the same size. */
void breakable_swap_broken_update_l07(Moby *moby) {
    Hit *hit;
    s32 first;
    s32 second;

    if (moby->state != 0) {
        return;
    }
    if (moby->hit_slot == 0xFF || (&damage_queue[0] + moby->hit_slot)->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        f32 t;
        f32 spread;
        f32 ratio;
        vu0_q direction;

        t = (f32)hit->damage * 5.0f;
        spread = t * 0.25f;
        t = rand_range_pal(t - spread, t + spread);
        direction = vector_limit_length(vu0_resize_copy(hit->velocity, t * 0.020000001f), 0.24000001f);
        moby_get_bangle_mask(moby, &first, &second);
        if (D_L07_0022250C < 0.9f) {
            moby_spawn_particles_pal(moby, first, direction, 1, 0x1E, moby->scale * 5.0f, 2.0f, 4.0f, 2.0f, 4.0f, 0xFF, -1.0f, -1.0f,
                          0xB4, 0, 0);
        } else {
            moby_break_into_pieces(moby, first, direction, 2.0f, 4.0f, 2.0f, 4.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
        }
        breakable_drop_bolts(moby);
        ratio = moby->scale / moby->class_data->f24;
        moby_change_class_keep_scale_l07(moby, 0x24E4);
        moby->f31 = 1;
        moby->mode_flags = 0;
        moby->scale *= ratio;
        moby_update_bounds(moby);
        moby->state = 1;
    }
}
