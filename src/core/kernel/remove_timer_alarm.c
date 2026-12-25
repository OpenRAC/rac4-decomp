/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00125540 (NTSC-U func_00125540, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct Type1 { struct Type1 *f0; struct Type1 *f4; } Type1;
extern Type1 *D_00165D40[];
/* Unlinks a counter from the active list and returns the one that followed it. */
Type1 *remove_timer_alarm(Type1 *counter) {
    Type1 *next = counter->f0;
    if (counter->f4 != 0) {
        counter->f4->f0 = next;
    } else {
        D_00165D40[0] = next;
    }
    if (next != 0) {
        next->f4 = counter->f4;
    }
    counter->f4 = 0;
    return next;
}
