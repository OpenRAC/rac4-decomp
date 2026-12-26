#include "common.h"
#include "names/pal/core.h"

/* Return caller-provided storage unchanged. */
void *placement_new(u32 size, void *block)
{
    return block;
}
