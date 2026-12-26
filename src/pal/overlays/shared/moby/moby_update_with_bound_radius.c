#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void moby_update_bounds(u8 *object);

/* Keep the saved object value unless the caller supplies a positive input. */
void moby_update_with_bound_radius(u8 *object, f32 value)
{
    if (value > 0.0f) {
        value = (value * 1024.0f) * 1.5f;
    } else {
        value = *(f32 *)(object + 0xC);
    }
    moby_update_bounds(object);
    *(f32 *)(object + 0xC) = value;
}
