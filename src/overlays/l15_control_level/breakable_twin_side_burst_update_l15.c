/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x2C];
    u8 hit_slot;
    u8 pad2D[0x43];
    f32 scale;
    u8 pad74[0x6C];
    vu0_q up_direction;
} Moby;

typedef struct {
    u8 pad0[0x3C];
    Moby *f3C;
} HitSlot;

extern HitSlot damage_queue[];
extern s32 D_002224A0[2];
extern f32 D_0022250C;

extern void *moby_damage_get(Moby *, s32, s32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern vu0_q moby_local_to_world(void *, vu0_q, f32, f32, f32);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void effect_spawn_spark_burst(void *, vu0_q, vu0_q, f32, f32, f32, s32, s32, s32, s32, s32);
extern void shard_burst_spawn(void *, vu0_q, f32, s32, s32, vu0_q, f32, f32, f32, s32, void *, s32);
extern s32 sound_play_moby(s32, s32, void *);
extern void moby_spawn_copy(Moby *, s32, s32);
extern void breakable_drop_bolts(Moby *);
extern void moby_delete(Moby *);

/* Returns the hit this object took, if any. */
static __inline__ void *hit_on(Moby *moby) {
    if (moby->hit_slot == 0xFF || (&damage_queue[0] + moby->hit_slot)->f3C != moby) {
        return NULL;
    }
    return moby_damage_get(moby, 0xFFFFFFF, 0);
}

/* When the object is hit: bursts and sparks at a point on each side of it, some debris, and the object is gone. */
void breakable_twin_side_burst_update_l15(Moby *moby) {
    if (hit_on(moby) != NULL) {
        vu0_q left[1], right[1];
        register f32 two __asm__("$f22") = 2.0f; /* FAKEMATCH: a pin; 2.0f and 4.0f live equally long, and the tie of global-alloc goes to the one that is loaded first. */
        vu0_q way = vector_limit_length(vu0_neg_xyz(moby->up_direction), 0.18333334f);

        left[0] = moby_local_to_world(moby, left[0], moby->scale * 14.0f, 0.0f, moby->scale * -4.5f);
        explosion_spawn(left[0], 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, moby->scale * 4.0f, 0.0f, 0.0f, two,
                      0, 0, 0, 0, 0, 0, 0x80800, 0, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080,
                      0x808080, 0x808080, 0x808080, 0, 0, 0, way);
        effect_spawn_spark_burst(D_002224A0, left[0], way, 0.7f, 0.16666667f, 0.0f, 30, 10, 100, 0x50A0A0, 0);
        right[0] = moby_local_to_world(moby, right[0], -moby->scale * 14.0f, 0.0f, moby->scale * -4.5f);
        explosion_spawn(right[0], 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, moby->scale * 4.0f, 0.0f, 0.0f, two,
                      0, 0, 0, 0, 0, 0, 0x80800, 0, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080,
                      0x808080, 0x808080, 0x808080, 0, 0, 0, way);
        effect_spawn_spark_burst(D_002224A0, right[0], way, 0.7f, 0.16666667f, 0.0f, 30, 10, 100, 0x50A0A0, 0);
        if (D_0022250C < 0.9f) {
            vu0_q push = vu0_scale_xyz(way, vu0_const_x(0x3E19999A));

            shard_burst_spawn(moby, left[0], moby->scale * 11.0f, 0x20, 1, push, 3.0f, moby->scale * 5.0f,
                              moby->scale * 10.0f, 0x50404040, NULL, 0xB4);
            shard_burst_spawn(moby, right[0], moby->scale * 11.0f, 0x20, 1, push, 3.0f, moby->scale * 5.0f,
                              moby->scale * 10.0f, 0x50404040, NULL, 0xB4);
        }
        sound_play_moby(0, 0, moby);
        moby_spawn_copy(moby, 0x2668, 0);
        breakable_drop_bolts(moby);
        moby_delete(moby);
    }
}
