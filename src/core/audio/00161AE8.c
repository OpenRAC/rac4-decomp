#include "common.h"
#include "names/core.h"

typedef struct {
    s32 thread;
    volatile s32 left; /* volatile: the alarm handler (func_001618B0) counts it down */
    s32 rate;
    s32 alarm;
    s32 active;
} Timer;

extern Timer D_00173BB8;
extern s32 sceGsSyncVCallback(s32 (*callback)(void));
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern s32 func_001599A8(void);

s32 D_0021E060 = 0xffffffff;
s32 D_0021E070 = 0;

/* Stops the stream timer: installs the idle vertical blank handler, waits until the alarm handler of a running timer
 * has nothing left to count, clears the timer and marks everything as not running. */
void func_00161AE8(void) {
    if (D_0021E070 != 0) {
        s32 *active = &D_00173BB8.active;

        sceGsSyncVCallback(func_001599A8);
        disable_interrupts();
        enable_interrupts();
        if (*active != 0) {
            volatile s32 *left = &D_00173BB8.left; /* volatile: the alarm handler counts it down */

            disable_interrupts();
            enable_interrupts();
            if (*left != 0) {
                do {
                } while (*left != 0);
            }
            D_00173BB8.rate = 0;
            D_00173BB8.left = 0;
            D_00173BB8.alarm = 0;
            D_00173BB8.active = 0;
        }
        D_0021E070 = 0;
        D_0021E060 = -1;
    }
}
