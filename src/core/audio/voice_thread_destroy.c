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
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern s32 terminate_thread(s32);
extern s32 delete_thread(s32);

s32 voice_thread_created = 0;

/* Waits until the alarm handler has nothing left to count, then stops and deletes the timer's thread. */
void voice_thread_destroy(void) {
    if (voice_thread_created != 0) {
        volatile s32 *left = &audio_stream_timer.left; /* volatile: the alarm handler counts it down */

        disable_interrupts();
        enable_interrupts();
        if (*left != 0) {
            do {
            } while (*left != 0);
        }
        terminate_thread(audio_stream_timer.thread);
        delete_thread(audio_stream_timer.thread);
        voice_thread_created = 0;
        audio_stream_timer.thread = -1;
    }
}
