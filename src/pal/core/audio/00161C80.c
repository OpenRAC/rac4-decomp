#include "common.h"
#include "names/pal/core.h"

typedef struct {
    s32 thread;
    s32 left;
    s32 rate;
    s32 alarm;
    s32 active;
} Timer;

extern Timer D_00173C38;
/* volatile: the vertical blank and alarm interrupt handlers */
extern volatile s32 D_00173C3C[];

extern void disable_interrupts(void);
extern void enable_interrupts(void);
extern s32 func_001269F0(s32);
extern s32 func_001269B0(s32);

s32 D_0021E0FC = 0;

/* Waits until the word is zero. */
static __inline__ void wait(volatile s32 *busy) /* volatile: the vertical blank and alarm interrupt handlers */
{
    disable_interrupts();
    enable_interrupts();
    for (; *busy != 0;) {
    }
}

/* Waits for the alarm to run out, then stops and deletes the worker thread. */
void func_00161C80(void)
{
    if (D_0021E0FC != 0) {
        wait(D_00173C3C);
        func_001269F0(D_00173C38.thread);
        func_001269B0(D_00173C38.thread);
        D_0021E0FC = 0;
        D_00173C38.thread = -1;
    }
}
