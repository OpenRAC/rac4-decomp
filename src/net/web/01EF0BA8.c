/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

typedef struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Type1;

s32 func_01EF0A58(s32);
s32 func_01EF0C54(Type1 *);
s32 timer_is_paused(Type1 *);

/* Resumes a paused timer, shifting its start by the time spent paused; a running timer is
   restarted instead. */
void func_01EF0BA8(Type1 *timer) {
    s32 now = func_01EF0A58(timer->fC);
    s32 paused_time;
    if (timer_is_paused(timer) != 0) {
        paused_time = now - timer->f4;
        timer->f0 += paused_time;
        timer->f8 += paused_time;
        timer->f4 = 0;
        return;
    }
    func_01EF0C54(timer);
}
