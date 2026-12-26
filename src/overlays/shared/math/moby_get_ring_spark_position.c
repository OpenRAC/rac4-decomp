/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct {
    u8 pad[0x10];
    vu0_q position;
} LocalTransform;

typedef struct {
    u8 pad[0xac];
    LocalTransform *anchor;
} LocalOwner;

extern vu0_q spark_glow_ring_offsets[];

/* Writes the position stored in the moby's private data plus the offset table entry index. */
void moby_get_ring_spark_position(LocalOwner *moby,vu0_q *out,s32 index)
{
    // Translate the local object's anchor by the selected scene offset.
    *out=vu0_add_xyz(moby->anchor->position,spark_glow_ring_offsets[index]);
}
