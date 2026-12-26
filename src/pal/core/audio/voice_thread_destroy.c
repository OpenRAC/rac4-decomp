#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 thread;
    s32 left;
    s32 rate;
    s32 alarm;
    s32 active;
} Timer;

extern Timer audio_stream_timer;
/* volatile: the vertical blank and alarm interrupt handlers */
extern volatile s32 D_00173C3C[];

extern void disable_interrupts(void);
extern void enable_interrupts(void);
extern s32 func_001269F0(s32);
extern s32 delete_thread(s32);

s32 voice_thread_created = 0;

/* Waits until the word is zero. */
static __inline__ void wait(volatile s32 *busy) /* volatile: the vertical blank and alarm interrupt handlers */
{
    disable_interrupts();
    enable_interrupts();
    for (; *busy != 0;) {
    }
}

/* Waits for the alarm to run out, then stops and deletes the worker thread. */
void voice_thread_destroy(void)
{
    if (voice_thread_created != 0) {
        wait(D_00173C3C);
        func_001269F0(audio_stream_timer.thread);
        delete_thread(audio_stream_timer.thread);
        voice_thread_created = 0;
        audio_stream_timer.thread = -1;
    }
}
