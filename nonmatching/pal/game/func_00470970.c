/* cflags: -O1 -G0 */
/* PAL SCES_532.85 near miss.
 * BYTES 6/32 (4 words differ). The accumulator uses a1 where retail uses v0. All 16 PAL placements are
 * byte-identical and have no relocations.
 * The caller-proven void signature improves the archived 7/32 candidate and the earlier void draft at 11/32.
 * The shifts, first OR ordering and return-delay store now agree.
 * Run python3 tools/check_func.py --version pal func_00470970
 * nonmatching/pal/game/func_00470970.c --diff.
 */
#include "common.h"

typedef struct Type1 {
    u8 pad[0x38];
    u64 f38;
} Type1;

/* Pack the color and control fields into one object slot. */
void func_00470970(void *object, u32 color, u64 first, u64 second, u64 third)
{
    Type1 *entry = object;
    u64 upper = ((u64)color << 32);
    u64 middle = (second << 8);
    u64 high = (third << 16);
    u64 low = upper | first;

    entry->f38 = (low | middle) | high;
}
