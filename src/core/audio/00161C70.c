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
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern s32 func_001269F0(s32);
extern s32 func_001269B0(s32);

s32 D_0021E074 = 0;

/* Waits until the alarm handler has nothing left to count, then stops and deletes the timer's thread. */
void func_00161C70(void) {
    if (D_0021E074 != 0) {
        volatile s32 *left = &D_00173BB8.left; /* volatile: the alarm handler counts it down */

        disable_interrupts();
        enable_interrupts();
        if (*left != 0) {
            do {
            } while (*left != 0);
        }
        func_001269F0(D_00173BB8.thread);
        func_001269B0(D_00173BB8.thread);
        D_0021E074 = 0;
        D_00173BB8.thread = -1;
    }
}
