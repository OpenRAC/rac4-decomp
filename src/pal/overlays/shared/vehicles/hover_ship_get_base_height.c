#include "common.h"
#include "names/pal/levels.h"

typedef struct MobyPositionView {
    u8 pad00[0x10];
    f32 position[4];
} MobyPositionView;

/* Returns the moby's height (z of its position) minus 2.0. */
f32 hover_ship_get_base_height(const MobyPositionView *moby)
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
