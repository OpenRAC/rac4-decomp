/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0013A0F8 (NTSC-U func_0013A0F8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct { u8 pad[0xC]; s32 error_callback; u8 pad2[0x858]; s32 mpeg; } MpegDecoder;
extern s32 mpeg_dispatch_callback(s32, s32 *);
extern s32 mpeg_default_error(s32);
/* Reports error text b: calls the registered error callback with it when p has one, else the
   default printer. */
s32 mpeg_error(MpegDecoder *player, s32 message) {
    s32 callbacks = player->mpeg;
    if (callbacks != 0 && player != 0 && player->error_callback != 0) {
        s32 event[2];
        event[1] = message;
        event[0] = 0;
        return mpeg_dispatch_callback(callbacks, event);
    }
    return mpeg_default_error(message);
}
