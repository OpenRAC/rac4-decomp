/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/game.h"

// Returns +0x10 when nonzero, otherwise the value at +0x0C.
s32 image_unpacker_get_buffer(void *object)
{
    s32 value = *(s32 *)((u8 *)object + 0x10);

    if (value == 0) {
        return *(s32 *)((u8 *)object + 0x0C);
    }
    return value;
}
