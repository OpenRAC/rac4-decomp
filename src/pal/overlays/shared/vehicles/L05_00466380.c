#include "common.h"

typedef struct MobyPositionView {
    u8 pad00[0x10];
    f32 position[4];
} MobyPositionView;

/* Returns the moby's height (z of its position) minus 2.0. */
f32 func_L05_00466380(const MobyPositionView *moby)
{
    f32 offset;
    f32 z;

    do {
        offset = 2.0f;
    } while (0);
    z = moby->position[2];
    do {
        return z - offset;
    } while (0);
}
