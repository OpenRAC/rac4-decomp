#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void voice_buffers_reset(void);
extern s32 sceGsSyncVCallback(void (*callback)(void));
extern void voice_vblank_handler(void);

typedef struct {
    s32 f0;
    s32 f4;
    s32 period;
    s32 fc;
    s32 enabled;
} VoiceTimer;

extern VoiceTimer audio_stream_timer;

s32 voice_timer_running = 0;

/* Stores the argument into a global table (with a flag), then notifies two subsystems. */
void voice_timer_start(s32 arg0) {
    voice_buffers_reset();
    if (arg0 != 0) {
        audio_stream_timer.period = arg0;
        audio_stream_timer.enabled = 1;
    }
    sceGsSyncVCallback(voice_vblank_handler);
    voice_timer_running = 1;
}
