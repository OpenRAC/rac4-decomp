/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0013A0F8 (NTSC-U func_0013A0F8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct { u8 pad[0xC]; s32 xC; u8 pad2[0x858]; s32 x868; } Type1;
extern s32 func_00142290(s32, s32 *);
extern s32 func_001464C0(s32);
/* Reports error text b: calls the registered error callback with it when p has one, else the
   default printer. */
s32 mpeg_error(Type1 *player, s32 message) {
    s32 callbacks = player->x868;
    if (callbacks != 0 && player != 0 && player->xC != 0) {
        s32 event[2];
        event[1] = message;
        event[0] = 0;
        return func_00142290(callbacks, event);
    }
    return func_001464C0(message);
}
