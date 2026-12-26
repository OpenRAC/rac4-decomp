/* cflags: -Wuninitialized -Wa,-G0 */
/* PAL donor: src/pal/overlays/l08_mining_facility/platform_chain_init_path_l08.c at b10d2809c9a99e1b8f1dce9f04a0ba9e1b8d0721. */
#include "common.h"
#include "names/level_08.h"
#include "names/levels.h"

typedef int Vec128 __attribute__((mode(TI)));

typedef struct Entity Entity;
typedef struct {
    u8 pad00[8];
    s32 parent;
    u8 pad0C[8];
    s32 index;
    u8 pad18[4];
    Entity *other;
    u8 pad20[4];
    s32 duration;
} State;

struct Entity {
    u8 pad00[0x10];
    Vec128 position;
    u8 pad20[0x8C];
    State *state;
};

extern s64 path_compute_segment_lengths(s32, s32);
extern f32 path_get_length_by_id(s32, f32, f32, s32, f32);
extern Entity *level_splines[];
Entity *moby_list_l08 __attribute__((weak)) = NULL;

/* Copy the linked actor position and initialize the local animation duration. */
void platform_chain_init_path_l08(Entity *entity) {
    State *state = entity->state;
    s32 index;
    Entity *other;
    path_compute_segment_lengths(state->index, 0);
    entity->position = level_splines[state->index]->position;
    state->duration = (s32)(path_get_length_by_id(state->index, 0.0f, 0.0f, 1, 100000.0f) * 2.4f);
    index = state->parent;
    if (index != -1) {
        other = (Entity *)((u8 *)moby_list_l08 + ((u32)index << 8));
    } else {
        other = NULL;
    }
    state->other = other;
}
