/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[8];
    f32 baseZ;
} BobState;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    BobState *pvars;
    u8 padB0[0x48];
    f32 bob_angle;
} BobObject;

extern f32 angle_add(f32 angle, f32 step);
extern f32 math_cos(f32 angle);

/* Bobs the checkpoint up and down around 3 units above its base height, half a unit each way. */
void checkpoint_bob(BobObject *moby) {
    BobState *pvars = moby->pvars;
    vu0_q position;
    f32 z;

    moby->bob_angle = angle_add(moby->bob_angle, 0.1047197655f);
    z = pvars->baseZ + 3.0f + math_cos(moby->bob_angle) * 0.5f;
    position = moby->position;
    moby->position = vu0_set_zf(position, z);
}
