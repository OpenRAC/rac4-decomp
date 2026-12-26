#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"

typedef struct Obj Obj;
extern void moby_delete(Obj *);
extern f32 math_atan2_pal(f32, f32);
extern void moby_set_state(Obj *, u8, s32);
extern u8 *D_L15_00222794;
extern u8 *level_splines_l15[];

/* If both handles are live, initialize timing and set the heading from their positions. */
void func_L15_004A15B8(u8 *obj)
{
    u8 *state;
    s32 slot;
    s32 which;
    u8 *here;
    u8 *there;
    vu0_q a;
    vu0_q b;
    u8 *timing;
    u8 *flag;
    s32 i;
    u8 active;

    state = *(u8 **)(obj + 0xAC);
    if (*(s32 *)(state + 0x194) == -1 || *(s32 *)(state + 0x190) == -1) {
        moby_delete((Obj *)obj);
        return;
    }
    timing = state + 0x50;
    if (*(s32 *)(timing + 4) < 2) {
        *(s32 *)(timing + 4) = 20;
        *(f32 *)(state + 0x50) = (f32)*(s32 *)(state + 0x54);
    }
    /* Retail starts the countdown at zero, so the loop runs once. */
    active = 1;
    flag = state + 0x58;
    for (i = 0; i >= 0; i--, flag++) {
        if (*flag == 0)
            *flag = active;
    }
    which = *(s32 *)(state + 0x190);
    slot = *(s32 *)(state + 0x194);
    there = level_splines_l15[which];
    here = (u8 *)((u32)D_L15_00222794 + ((u32)slot << 8));
    a = *(vu0_q *)(here + 0x10);
    b = *(vu0_q *)(there + 0x10);
    *(f32 *)(state + 0x198) = math_atan2_pal(vec_x(b) - vec_x(a), vec_y(b) - vec_y(a));
    *(u32 *)(state + 0x1A8) = 0xFFFFFFFF;
    moby_set_state((Obj *)obj, 1, -1);
}
