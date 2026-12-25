/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 sceClose(s32 fd);

/* Closes the descriptor if the stream owns it and was initialized, then clears the init and
   offset fields. Returns 0 for a null stream. */
s32 fd_free(u8 *bio) {
    if (bio == 0) {
        return 0;
    }
    if (*(s32 *)(bio + 0x10) != 0) {
        if (*(s32 *)(bio + 0xC) != 0) {
            sceClose(*(s32 *)(bio + 0x1C));
        }
        *(s32 *)(bio + 0xC) = 0;
        *(s32 *)(bio + 0x14) = 0;
    }
    return 1;
}
