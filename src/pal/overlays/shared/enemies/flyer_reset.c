/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Type2 {
    u8 pad0[0x334];
    s32 f334;
    u8 pad338[0x4];
    s32 f33C;
    u8 pad340[0x190];
    f32 f4D0;
    u8 pad4D4[0xC];
    vu0_q f4E0;
} Type2;

typedef struct Type1 {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Type2 *fAC;
} Type1;

extern void moby_set_anim_frame(u8 *arg0, s32 arg1, f32 fparg0);
extern void moby_unit_enable(u8 *obj);
extern f32 rand_range(f32 low, f32 high);
extern void moby_set_state(void *object, u8 state, s32 type);

// Saves the object's position in its fAC block, raises the position's z by 1 and sets mode 3.
void flyer_reset(Type1 *obj)
{
    Type2 *sub = obj->fAC;
    vu0_q lift;
    vu0_q pos;

    sub->f4E0 = obj->f10;
    moby_set_anim_frame((u8 *)obj, 0, 0.0f);
    moby_unit_enable((u8 *)obj);
    sub->f334 = 0;
    sub->f33C = 3;
    __asm__("qmtc2 %1, %0" : "=j"(lift) : "r"(0x3F800000)); /* 1.0f */
    __asm__("vaddx.z %0, %1, %2x" : "=j"(pos) : "0"(obj->f10), "j"(lift));
    obj->f10 = pos;
    sub->f4D0 = rand_range(1.0f, 3.0f);
    moby_set_state(obj, 1, -1);
}
