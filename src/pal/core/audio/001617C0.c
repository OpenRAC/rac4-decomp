/* cflags: -fno-gcse -fno-cse-skip-blocks */
#include "common.h"
#include "cpu.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Alarm;

extern s32 i_set_alarm(s32, void (*)(void), void *);
extern void func_001618C0(void);
extern s64 D_0021DA80;
extern s64 D_0021DA88;
extern s32 D_0021E0F4;
extern Alarm D_00173C38;

s64 D_0021DA90 = 0;
s32 voice_playback_queued_us = 0;
s32 D_0021E0DC = 0;
s32 D_0021E0F0 = 6;
s32 D_0021E118 = 0;

/* Vertical blank handler: advances the time counters and the frame count, then re-arms the pending alarm. */
s32 func_001617C0(void)
{
    Alarm *alarm;

    D_0021DA88++;
    D_0021DA90 = D_0021DA80 + *(volatile u32 *)0x10000800;
    if ((D_0021E0DC & 7) == 0) {
        D_0021E0F0 = 6;
        D_0021E0F4 = 8;
        D_0021E118 = 1;
    }
    D_0021E0DC++;
    voice_playback_queued_us -= 0x4E20;
    if (voice_playback_queued_us < 0) {
        voice_playback_queued_us = 0;
    }
    alarm = &D_00173C38;
    if (alarm->f10 != 0) {
        alarm->f4 = alarm->f8 - 1;
        alarm->fC = i_set_alarm(0, func_001618C0, alarm);
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
