/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    char _p4[0x4];
    s32 f8;
    s32 fC;
};

s32 func_01EF0A58(s32);

/* Restarts a timer from the current time. */
void func_01EF0C54(Type1 *timer) {
    s32 now;

    now = func_01EF0A58(timer->fC);
    timer->f8 = now;
    timer->f0 = now;
}
