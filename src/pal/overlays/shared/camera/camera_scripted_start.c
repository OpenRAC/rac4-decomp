#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q pos;
    vu0_q facing;
    u8 pad20[0x170];
    vu0_q reference;
    u8 pad1A0[0x2D0];
} Entry;

extern Entry cameras[];
extern u8 *D_00222A90;
extern s32 D_0021E8A4;

extern u8 *camera_find_by_class(s32, s32);
extern void camera_switch_to(u8 *, s32);
extern void vector_to_angles_between(void *, vu0_q *, vu0_q *);
extern u8 *local_hero_get_pal(s32);

static __inline__ vu0_q get_vec(const vu0_q *source) { return *source; }
static __inline__ void set_vec(vu0_q *target, vu0_q value) { *target = value; }

static __inline__ vu0_q *get_reference(Entry *entry) { return &entry->reference; }

/* Puts entry idx into state 5 and gives its object and state the new position and direction;
   mode 3 keeps the previous transform and starts a blend towards the reference vector. */
void camera_scripted_start(s32 idx, vu0_q pos, vu0_q *direction, s32 mode, s32 time, s32 value)
{
    u8 *obj = camera_find_by_class(idx, 5);
    u8 *link = *(u8 **)(D_00222A90 + *(s16 *)(obj + 0x84) * 32 + 0x1C);
    vu0_q prev = get_vec(&cameras[idx].pos);
    vu0_q facing = get_vec(&cameras[idx].facing);
    vu0_q dir = *direction;
    u8 *state;
    u8 *sub;

    camera_switch_to(obj, mode == 4);
    state = *(u8 **)(obj + 0x70);
    sub = state + 0xE0;
    *(vu0_q *)(obj + 0x30) = pos;
    obj[0x7D] = 1;
    set_vec(&cameras[idx].pos, pos);
    *(vu0_q *)(obj + 0x40) = dir;
    *(vu0_q *)(state + 0x80) = pos;
    *(vu0_q *)(state + 0x90) = dir;
    *(s32 *)(sub + 0x40) = value;
    obj[0x88] = mode;
    link[0x20] = 0;
    switch (mode) {
    case 3:
        *(s32 *)(sub + 0x48) = 0;
        *(f32 *)(sub + 0x44) = 1.0f;
        *(vu0_q *)(obj + 0x30) = prev;
        *(vu0_q *)(obj + 0x40) = facing;
        *(vu0_q *)(state + 0x110) = get_vec(&cameras[idx].reference);
        vector_to_angles_between(state + 0xFC, &prev, get_reference(&cameras[idx]));
        /* fall through */
    case 2:
        *(s32 *)(sub + 4) = time;
        *(s32 *)(state + 0xE0) = time;
    }

    if (D_0021E8A4 != 1) {
        *(s32 *)(local_hero_get_pal(*(s32 *)(obj + 0x94)) + 0x3F4) = 2;
    }
}
