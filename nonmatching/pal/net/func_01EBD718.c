/* cflags: -O2 -G0 */
/* PAL SCES_532.85 near miss.
 * SIZE ours 56 / disc 52. Returns the pointer past the two-byte header or the optional counted words. An
 * extra move copies the result from v1 to v0.
 * The flag at +0 selects buffer+2 or buffer+4+2*count, with unsigned halfword count at +2. The candidate
 * retains the stack halfword store, frame and branch distance. No relocations.
 * Run python3 tools/check_func.py --version pal func_01EBD718__pal
 * nonmatching/pal/net/func_01EBD718.c --diff.
 */
#include "common.h"

typedef struct {
    u16 flags;
    u16 count;
} Type1;

u8 *func_01EBD718__pal(Type1 *packet)
{
    u8 *ptr = (u8 *)packet;
    u8 *result = ptr + 2;

    if (packet->flags & 0x4000) {
        struct { u16 count; u16 unused; } header;

        header.count = packet->count;

        result = ptr + 4 + header.count * 2;
    }
    return result;
}
