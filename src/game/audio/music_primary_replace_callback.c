
#include "common.h"
#include "names/game.h"

typedef struct {
    s32 handle;
    u8 pad04[6];
    s16 state;
    u8 pad0C[4];
    s16 notify;
} EventState;

extern s16 D_00206974[];


/* Callback for replacing the music stream: keeps a negative result, and moves a channel in state
   9 to 4, or clears its state when the result is 0. */
void music_primary_replace_callback(s32 result, s64 user)
{
    EventState *channel = (EventState *)(s32)user;

    if (channel != NULL) {
        if (result < 0) {
            channel->handle = result;
        }
        if (result != 0) {
            if (channel->state == 9) {
                channel->state = 4;
                if (channel->notify != 0) {
                    D_00206974[0] = 1;
                }
            }
        } else {
            channel->state = 0;
        }
    }
}
