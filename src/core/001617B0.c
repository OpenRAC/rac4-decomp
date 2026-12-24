/* cflags: -fno-gcse -fno-cse-skip-blocks */
#include "common.h"
#include "cpu.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Alarm;

extern s32 func_0012EAA8(s32, void (*)(void), void *);
extern void func_001618B0(void);
extern s64 D_0021DA00;
extern s64 D_0021DA08;
extern s32 D_0021E06C;
extern Alarm D_00173BB8;

s64 D_0021DA10 = 0;
s32 D_0021E050 = 0;
s32 D_0021E054 = 0;
s32 D_0021E068 = 6;
s32 D_0021E090 = 0;

/* Vertical blank handler: advances the time counters and the frame count, then re-arms the pending alarm. */
s32 func_001617B0(void)
{
    Alarm *alarm;

    D_0021DA08++;
    D_0021DA10 = D_0021DA00 + *(volatile u32 *)0x10000800;
    if ((D_0021E054 & 7) == 0) {
        D_0021E068 = 6;
        D_0021E06C = 8;
        D_0021E090 = 1;
    }
    D_0021E054++;
    D_0021E050 -= 0x413C;
    if (D_0021E050 < 0) {
        D_0021E050 = 0;
    }
    alarm = &D_00173BB8;
    if (alarm->f10 != 0) {
        alarm->f4 = alarm->f8 - 1;
        alarm->fC = func_0012EAA8(0, func_001618B0, alarm);
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
