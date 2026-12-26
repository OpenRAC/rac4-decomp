/* cflags: -fno-gcse -fno-cse-skip-blocks */
#include "common.h"
#include "cpu.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 f0;
    s32 ticks_left;
    s32 period;
    s32 alarm_id;
    s32 enabled;
} Alarm;

extern s32 i_set_alarm(s32, void (*)(void), void *);
extern void voice_alarm_handler(void);
extern s64 elapsed_timer_ticks;
extern s64 vblank_interrupt_count;
extern s32 D_0021E0F4;
extern Alarm audio_stream_timer;

s64 last_vblank_timer_ticks = 0;
s32 voice_playback_queued_us = 0;
s32 voice_vblank_count = 0;
s32 D_0021E0F0 = 6;
s32 D_0021E118 = 0;

/* Vertical blank handler: advances the time counters and the frame count, then re-arms the pending alarm. */
s32 voice_vblank_handler(void)
{
    Alarm *alarm;

    vblank_interrupt_count++;
    last_vblank_timer_ticks = elapsed_timer_ticks + *(volatile u32 *)0x10000800;
    if ((voice_vblank_count & 7) == 0) {
        D_0021E0F0 = 6;
        D_0021E0F4 = 8;
        D_0021E118 = 1;
    }
    voice_vblank_count++;
    voice_playback_queued_us -= 0x4E20;
    if (voice_playback_queued_us < 0) {
        voice_playback_queued_us = 0;
    }
    alarm = &audio_stream_timer;
    if (alarm->enabled != 0) {
        alarm->ticks_left = alarm->period - 1;
        alarm->alarm_id = i_set_alarm(0, voice_alarm_handler, alarm);
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
