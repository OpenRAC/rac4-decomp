/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"

typedef struct { f32 x, y; } Pair;

void voice_unrotate_residual(Pair *a, Pair *b, s32 i, Pair *out)
{
    f32 scale;
    b += i;
    scale = b->x * b->x;
    scale += b->y * b->y;
    scale = 1.0f / scale;
    out->x = scale * (a->x * b->x - a->y * b->y);
    out->y = scale * (a->y * b->x + a->x * b->y);
}
