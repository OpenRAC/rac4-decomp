#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct RangeNode {
    u8 pad00[0x1AC];
    struct RangeNode *next;
    u8 pad1B0[0x1BC - 0x1B0];
    f32 depth;
    f32 position;
    f32 halfWidth;
} RangeNode;

extern s32 spawn_wave_is_finished(u8 *node);

/* Check later nodes with overlapping ranges. Strict comparisons let
 * unordered values fall through to the next test. */
s32 spawn_wave_overlaps_are_finished(void *object)
{
    RangeNode *root = object;
    RangeNode *node;

    if (root == NULL)
        return 0;

    for (node = root->next; node != NULL; node = node->next) {
        f32 widths;
        f32 distance;

        if (fabs_asm(node->depth - root->depth) < 0.5f)
            continue;

        widths = node->halfWidth + root->halfWidth;
        distance = fabs_asm(node->position - root->position);
        if (widths < distance)
            continue;
        if (spawn_wave_is_finished((u8 *)node) == 0)
            return 0;
    }
    return 1;
}
