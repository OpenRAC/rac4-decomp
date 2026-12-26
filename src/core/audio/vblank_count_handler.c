#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u64 elapsed_timer_ticks;
extern u64 vblank_interrupt_count;
extern u64 last_vblank_timer_ticks;

/* Vertical blank callback: counts the call and notes the time, the base plus the count of timer
   1. */
s32 vblank_count_handler(void) {
    vblank_interrupt_count++;
    last_vblank_timer_ticks = elapsed_timer_ticks + *(volatile u32 *)0x10000800;
    CpuSync();
    CpuEnableInt();
    return 0;
}
