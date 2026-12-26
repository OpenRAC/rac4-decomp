#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct MessageState {
    char p[0x1C];
    unsigned int voice_handle;
} MessageState;
extern MessageState message_state[];
extern int D_002214D0;
extern s32 voice_stream_stop(void *, int, float);
/* Stop the active resource and reset its handle. */
void message_stop_voice(void)
{
    if (message_state[0].voice_handle != 0xFFFFFFFFu) {
        voice_stream_stop(&D_002214D0, message_state[0].voice_handle, 0.0f);
        message_state[0].voice_handle = 0xFFFFFFFFu;
    }
}
