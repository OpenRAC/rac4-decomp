/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "cpu.h"

extern s64 D_0016FBF8[];
extern s32 D_0016FC00[];
extern s32 func_00126880(s32 cause, s32 (*handler)(s32), s32 next);
extern s32 func_00127668(s32 cause);
s32 func_001550C0(s32 cause);

/* Starts timer 0 from zero with its overflow interrupt on, and keeps the handler's number. */
void func_00155070(void) {
    D_0016FC00[0] = func_00126880(9, func_001550C0, 0);
    *(volatile u32 *)0x10000000 = 0;
    *(volatile u32 *)0x10000010 = 0x282;
    func_00127668(9);
}

/* The interrupt handler of timer 0: counts the overflow and clears its flag. */
s32 func_001550C0(s32 cause) {
    D_0016FBF8[0]++;
    *(volatile u32 *)0x10000010 = *(volatile u32 *)0x10000010;
    CpuSync();
    CpuEnableInt();
    return 0;
}
