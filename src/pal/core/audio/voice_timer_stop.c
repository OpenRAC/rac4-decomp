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

/* volatile: the vertical blank and alarm interrupt handlers */
extern volatile Timer audio_stream_timer;

extern s32 sceGsSyncVCallback(void (*)(void));
extern void vblank_count_handler(void);
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);

s32 D_0021E0F8 = 0;
s32 D_0021E0E8 = -1;

/* Waits until the word is zero. */
static __inline__ void wait(volatile s32 *busy) /* volatile: the vertical blank and alarm interrupt handlers */
{
    disable_interrupts();
    enable_interrupts();
    for (; *busy != 0;) {
    }
}

/* Reads the word with the caches in step. */
static __inline__ s32 peek(volatile s32 *word) /* volatile: the vertical blank and alarm interrupt handlers */
{
    disable_interrupts();
    enable_interrupts();
    return *word;
}

/* Restores the vertical blank handler, waits for the alarm to run out and clears it. */
void voice_timer_stop(void)
{
    if (D_0021E0F8 != 0) {
        sceGsSyncVCallback(vblank_count_handler);
        if (peek(&audio_stream_timer.active) != 0) {
            wait(&audio_stream_timer.left);
            audio_stream_timer.active = 0;
            audio_stream_timer.rate = 0;
            audio_stream_timer.left = 0;
            audio_stream_timer.alarm = 0;
        }
        D_0021E0F8 = 0;
        D_0021E0E8 = -1;
    }
}
