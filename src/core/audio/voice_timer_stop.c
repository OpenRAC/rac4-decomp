#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 thread;
    volatile s32 left; /* volatile: the alarm handler (`voice_alarm_handler`) counts it down */
    s32 rate;
    s32 alarm;
    s32 active;
} Timer;

extern Timer audio_stream_timer;
extern s32 sceGsSyncVCallback(s32 (*callback)(void));
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern s32 vblank_count_handler(void);

s32 D_0021E060 = 0xffffffff;
s32 voice_timer_running = 0;

/* Stops the stream timer: installs the idle vertical blank handler, waits until the alarm handler of a running timer
 * has nothing left to count, clears the timer and marks everything as not running. */
void voice_timer_stop(void) {
    if (voice_timer_running != 0) {
        s32 *active = &audio_stream_timer.active;

        sceGsSyncVCallback(vblank_count_handler);
        disable_interrupts();
        enable_interrupts();
        if (*active != 0) {
            volatile s32 *left = &audio_stream_timer.left; /* volatile: the alarm handler counts it down */

            disable_interrupts();
            enable_interrupts();
            if (*left != 0) {
                do {
                } while (*left != 0);
            }
            audio_stream_timer.rate = 0;
            audio_stream_timer.left = 0;
            audio_stream_timer.alarm = 0;
            audio_stream_timer.active = 0;
        }
        voice_timer_running = 0;
        D_0021E060 = -1;
    }
}
