/* cflags: -Wuninitialized -Wa,-G0 */
/* PAL donor: src/pal/overlays/l08_mining_facility/L08_004CE5F0.c at b10d2809c9a99e1b8f1dce9f04a0ba9e1b8d0721. */
#include "common.h"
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
extern Entity *D_002940C0[];
Entity *D_L08_00222694 __attribute__((weak)) = NULL;

/* Copy the linked actor position and initialize the local animation duration. */
void func_L08_004CC9F8(Entity *entity) {
    State *state = entity->state;
    s32 index;
    Entity *other;
    path_compute_segment_lengths(state->index, 0);
    entity->position = D_002940C0[state->index]->position;
    state->duration = (s32)(path_get_length_by_id(state->index, 0.0f, 0.0f, 1, 100000.0f) * 2.4f);
    index = state->parent;
    if (index != -1) {
        other = (Entity *)((u8 *)D_L08_00222694 + ((u32)index << 8));
    } else {
        other = NULL;
    }
    state->other = other;
}
