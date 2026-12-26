#include "common.h"
#include "names/game.h"

typedef int s128 __attribute__((mode(TI)));

extern s32 moby_shapes_find_point(void *, void *);

/* Takes the position by value and looks for the shape of the source that holds it. */
s32 moby_shapes_find_point_by_value(s128 position, void *search) {
    s128 position_copy = position;
    return moby_shapes_find_point(&position_copy, search);
}
