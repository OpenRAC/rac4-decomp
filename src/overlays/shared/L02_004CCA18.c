/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"

typedef struct {
    u8 pad00[8];
    f32 baseZ;
} BobState;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    BobState *state;
    u8 padB0[0x48];
    f32 angle;
} BobObject;

extern f32 func_00453B10(f32 angle, f32 step);
extern f32 func_00453928(f32 angle);

void func_L02_004CCA18(BobObject *obj) {
    BobState *state = obj->state;
    vu0_q position;
    f32 z;

    obj->angle = func_00453B10(obj->angle, 0.1047197655f);
    z = state->baseZ + 3.0f + func_00453928(obj->angle) * 0.5f;
    position = obj->position;
    obj->position = vu0_set_zf(position, z);
}
