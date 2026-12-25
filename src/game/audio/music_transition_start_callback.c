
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


/* Callback for the start of a transition piece: stores the handle and moves the channel from
   starting to playing, or clears the channel if there is no handle. */
void music_transition_start_callback(s32 handle, s64 user)
{
    EventState *channel = (EventState *)(s32)user;

    if (channel != NULL) {
        channel->handle = handle;
        if (handle != 0) {
            if (channel->state == 1) {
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
