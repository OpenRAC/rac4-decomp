#include "common.h"

typedef struct MobyPositionView {
    u8 pad00[0x10];
    f32 position[4];
} MobyPositionView;

f32 func_L04_004A0D98(const MobyPositionView *moby)
{
    f32 offset;
    f32 z;

    do {
        offset = 0.5f;
    } while (0);
    z = moby->position[2];
    do {
        return z - offset;
    } while (0);
}
