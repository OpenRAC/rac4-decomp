/* cflags: -G0 */
/* C adapted from rac3-decomp func_003A2EE8 (NTSC-U func_003A2DA8, commit 403f30a9) */
#include "common.h"
#include "names/game.h"

typedef struct { u8 pad[0x10]; s16 f10; u8 pad2[6]; s32 x18; } Type1;
typedef struct { u8 pad[0x2C]; s16 f2C; s16 pad2; s32 x30; s32 x34; } Type2;
extern Type2 D_00206948[];
/* Callback that stores the remaining stream time; when the channel is ready and a crossfade is
   waiting, starts it with a quarter of that time as its second value. */
void music_remaining_time_callback(s32 time_left, long user) {
    Type1 *channel = (Type1 *)(s32)user;
    if (channel) {
        channel->x18 = time_left;
        if (channel->f10) {
            Type2 *stream = D_00206948;
            if (stream->f2C == 1 && time_left != 0) {
                stream->f2C = 2;
                stream->x30 = channel->x18;
                stream->x34 = channel->x18 / 4;
            }
        }
    }
}
