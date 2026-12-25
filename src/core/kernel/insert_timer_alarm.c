/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_001254B8 (NTSC-U func_001254B8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct Type1 {
    struct Type1 *f0;
    struct Type1 *f4;
    u8 pad8[8];
    unsigned long f10;
    unsigned long f18;
    unsigned long f20;
} Type1;

/* State prefix includes the list head at offset 0x18. */
typedef struct { u8 pad0[0x18]; Type1 *head; } ListState_12DFB8;
extern ListState_12DFB8 timer_system_state;

/* Inserts a counter into the active list, kept sorted by expiry time (f20 + f10 - f18). */
void *insert_timer_alarm(Type1 *counter)
{
    Type1 *next;
    Type1 *prev;
    unsigned long expiry;
    void *ret;

    prev = 0;
    expiry = counter->f20 + counter->f10 - counter->f18;
    next = timer_system_state.head;
    for (;;) {
        if (next == 0) {
            break;
        }
        if (expiry < next->f20 + next->f10 - next->f18) {
            break;
        }
        prev = next;
        next = prev->f0;
    }
    counter->f4 = prev;
    counter->f0 = next;
    if (next != 0) {
        next->f4 = counter;
    }
    ret = &timer_system_state;
    if (prev != 0) {
        prev->f0 = counter;
    } else {
        timer_system_state.head = counter;
    }
    return ret;
}
