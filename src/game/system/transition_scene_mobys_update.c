/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vector;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    s8 state;
    u8 pad21[0x11];
    s16 range;
    u16 flags;
    u8 pad36[0xE];
    f32 blend;
    u8 pad48[0xE];
    u8 bounds_anim_id;
    u8 pad57[0xD];
    u8 f64;
    u8 pad65[0x43];
    void (*update)(struct Moby *);
    vu0_q *keys;
    u8 padB0[0xC];
    s16 classId;
} Moby;

typedef struct {
    u8 pad0[0x78];
    s32 frame;
    u8 pad7C[8];
    s16 count;
    u8 pad86[0x16A];
    Moby *moby[1];
} Scene;

extern Scene level_load_state;
extern void moby_update_pose(Moby *);
extern void moby_update_bounds(Moby *);
extern void transition_scene_glow_update(Moby *);

/* The point between two keys. */
static __inline__ vu0_q blend(const vu0_q *keys, f32 t) {
    return vu0_add_xyz(vu0_scale_xyz(keys[0], vu0_float_x(1.0f - t)), vu0_scale_xyz(keys[1], vu0_float_x(t)));
}

static __inline__ void add(vu0_q *place, vu0_q offset) {
    *place = vu0_add_xyz(*place, offset);
}

/* Moves every object of a scene to its place in the current frame, between two of its keys, and draws it. */
void transition_scene_mobys_update(void) {
    s32 i;

    for (i = 0; i < level_load_state.count; i++) {
        Moby *moby = level_load_state.moby[i];
        s32 key;

        moby->blend = (f32)level_load_state.frame * 0.5f;
        moby_update_pose(moby);
        key = level_load_state.frame >> 1;
        moby->position = blend(&moby->keys[key], moby->blend - (f32)key);
        if (moby->classId == 0x2567) {
            Vector offset;

            offset.q = 0;
            offset.f[0] = -4.0f;
            offset.f[1] = 4.0f;
            offset.f[2] = 8.0f;
            add(&moby->position, offset.q);
        }
        moby->f64 = 0xFF;
        moby->range = 0x1FF;
        if (moby->state >= 0 && moby->update != NULL && !(moby->flags & 2)) {
            moby->update(moby);
        }
        moby->bounds_anim_id = 0xFF;
        moby_update_bounds(moby);
        if (moby->classId == 10) {
            transition_scene_glow_update(moby);
        }
    }
}
