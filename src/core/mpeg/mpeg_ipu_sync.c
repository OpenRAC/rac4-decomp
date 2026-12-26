/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"


/* Waits until the video decoder is idle (mode 0), or tells whether it is busy (mode 1). */
s32 mpeg_ipu_sync(s32 mode) {
    s32 result = 0;
    switch (mode) {
    case 0:
        while (*(volatile s32 *)0x10002010 < 0) {
        }
        result = 0;
        break;
    case 1:
        result = *(volatile u32 *)0x10002010 >> 31;
        break;
    }
    return result;
}
