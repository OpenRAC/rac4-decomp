/* cflags: @ee296 -O2 -G0 -fno-align-jumps */
#include "common.h"

typedef struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Type1;

void func_01EF0BA8(Type1 *arg0);

/* Initializes a timer that starts out paused, and resumes it when start_now is non-zero. */
Type1 *func_01EF0ADC(Type1 *timer, s32 start_now) {
    timer->fC = 0;
    timer->f4 = 1;
    timer->f8 = 1;
    timer->f0 = 1;
    if (start_now != 0) {
        func_01EF0BA8(timer);
    }

}
