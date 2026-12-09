/* cflags: -mvu0-use-vf0-vf2 */
/* BYTES 21/112 (17 words differ). The state and VU0 update use different EE registers for the object, linked records and constant.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L05_004DD810 nonmatching/shared/func_L05_004DD810.c --diff
 */
#include "vu0.h"

typedef struct {
    u8 pad00[0x270];
    vu0_q position;
    vu0_q rotation;
    u8 pad290[0x58];
    f32 start;
    f32 duration;
} Target;

typedef struct {
    u8 pad00[0x90];
    f32 start;
    s32 duration;
    u8 pad98[0xB0];
    s32 state;
    u8 pad14C[0x114];
    s32 f260;
    u8 pad264[0xC];
    s16 f270;
    u8 pad272[6];
    Target *target;
} State;

typedef struct Obj {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    State *state;
    u8 padB0[0x40];
    vu0_q rotation;
} Obj;

extern void func_00473A88(Obj *, u8, s32);

void func_L05_004DD810(Obj *object)
{
    State *state = object->state;
    Target *target = state->target;
    vu0_q position;
    vu0_q one;

    __asm__("qmtc2 %1, %0" : "=j"(one) : "r"(0x3F800000));
    state->f260 = 0;
    state->f270 = 0;
    target->start = state->start;
    target->duration = (f32)state->duration;
    state->state = 10;

    position = target->position;
    object->position = position;
    __asm__("vsubx.z %0, %0, %1x" : "+j"(position) : "j"(one));
    object->position = position;
    object->rotation = target->rotation;
    func_00473A88(object, 1, -1);
}
