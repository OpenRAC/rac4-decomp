#include "common.h"
#include "cpu.h"

extern u64 D_0021DA00;
extern u64 D_0021DA08;
extern u64 D_0021DA10;

/* Interrupt handler of timer 1: counts the interrupt and notes the time, the base plus the timer's count. */
s32 func_001599A8(void) {
    D_0021DA08++;
    D_0021DA10 = D_0021DA00 + *(volatile u32 *)0x10000800;
    CpuSync();
    CpuEnableInt();
    return 0;
}
