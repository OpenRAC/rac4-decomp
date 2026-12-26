#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"

extern s32 disc_read_is_busy(void);
extern void disc_read_wait(s32);
extern void disc_read_start_pal(s32, s32, s32, s32, s32, s32, s32);
extern void file_decompress_from_disc_buffer(s32, s32);

/* Advances an image loader: starts a queued read, finishes a canceled one, and unpacks the
   buffer once a read completes. */
s32 image_loader_update(s32 loader, s32 arg1)
{
    s32 result;
    s32 next;
    s32 state = *(s32 *)loader;

    if ((state ^ 0x10) == 0) {
        result = disc_read_is_busy();
        if (result != 0) {
            goto end;
        }
        disc_read_wait(1);
        next = *(s32 *)(loader + 0x1C);
        next = (next << 3) + *(s32 *)(loader + 0x14);
        disc_read_start_pal(0, *(s32 *)(loader + 0xC),
                      *(s32 *)next + *(s32 *)(loader + 0x18),
                      *(s32 *)(next + 4), 0, 0, 0);
        state = 4;
        *(s32 *)loader = state;
        goto done;
    }
    if ((state ^ 8) == 0) {
        result = disc_read_is_busy();
        if (result != 0) {
            goto end;
        }
        next = 1;
        goto store;
    }
    if ((state ^ 4) != 0) {
        goto end;
    }
    result = disc_read_is_busy();
    if (result != 0) {
        goto end;
    }
    arg1 = *(s32 *)(loader + 0x10);
    if (arg1 == 0) {
        next = 2;
        goto store;
    }
    file_decompress_from_disc_buffer(*(s32 *)(loader + 0xC), arg1);
    next = 2;
store:
    *(s32 *)loader = next;
done:
end:
    return 1;
}
