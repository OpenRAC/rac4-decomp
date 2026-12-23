/* cflags: @ee296 -O2 -G0 -Wa,-G0 */
#include "common.h"

typedef struct {
    u32 seconds;
    u32 cycles;
    u32 microseconds;
    u32 previous;
} DmeClockState;
extern DmeClockState D_001B23E8;
extern u8 D_00168BA1;
extern u32 func_01EABAE8(void);
extern s32 func_01EABA88(void);

/* Accumulate the counter delta at 294912000 cycles per second. Convert
 * remaining cycles to microseconds. Return zero, or 1600 when the timer cannot start. */
s32 func_01EABAF8(void) {
    u32 now;
    u32 delta;

    if (!D_00168BA1) {
        if (func_01EABA88()) {
            return 1600;
        }
    }
    now = func_01EABAE8();
    delta = now - D_001B23E8.previous;
    D_001B23E8.previous = now;
    if (delta) {
        D_001B23E8.cycles += delta;
        while (D_001B23E8.cycles > 294912000) {
            D_001B23E8.seconds++;
            D_001B23E8.cycles -= 294912000;
        }
        D_001B23E8.microseconds = D_001B23E8.cycles * (1000000.0f / 294912000.0f);
    }
    return 0;
}
