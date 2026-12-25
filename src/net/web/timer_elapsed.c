/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    s32 f4;
    char _p8[0x4];
    s32 fC;
};

s32 func_01EF0A58(s32);
s32 func_01EF0C54(void *);
s32 timer_is_paused();

/* Returns the time elapsed since the timer started, frozen while paused. A negative result also
   restarts the timer. */
s32 timer_elapsed(Type1 *timer) {
    s32 elapsed;
    s32 now;

    if (timer_is_paused() != 0) {
        now = timer->f4;
    } else {
        now = func_01EF0A58(timer->fC);
    }
    elapsed = now - timer->f0;
    if (elapsed < 0) {
        func_01EF0C54(timer);
    }
    return elapsed;
}
