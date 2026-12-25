/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0xC];
    volatile s32 generation; /* volatile: the timer interrupt handler */
    volatile s32 allocated; /* volatile: the timer interrupt handler */
    s32 freeList;
} TimerState_125878;
typedef struct {
    volatile s32 next; /* volatile: the timer interrupt handler */
    u8 pad04[0x4];
    volatile s32 tag; /* volatile: the timer interrupt handler */
    s32 flags;
    u8 pad10[0x8];
    s32 elapsedLow;
    s32 elapsedHigh;
    s32 intervalLow;
    s32 intervalHigh;
    volatile s32 handler; /* volatile: the timer interrupt handler */
} TimerEntry_125878;
extern TimerState_125878 timer_system_state;

/* timer_allocate_locked: Take a timer from the free list with interrupts already excluded.
 * Return an encoded ID or 0x80008005 when no slots remain. */
s32 func_0012E3F0(void) {
    TimerEntry_125878 *timer;
    s32 count; s32 nextFree; s32 generation; s32 addressBits; s32 newCount;
    timer = (TimerEntry_125878 *)timer_system_state.freeList;
    if (timer == 0) {
        return 0x80008005;
    }
    count = timer_system_state.allocated;
    addressBits = (s32)timer << 4;
    nextFree = timer->next;
    newCount = count + 1;
    do {
        timer->handler = 0;
        timer_system_state.allocated = newCount;
        timer->flags = 0;
        timer_system_state.freeList = nextFree;
        generation = timer_system_state.generation;
        *(unsigned long *)&timer->elapsedLow = 0;
        timer_system_state.generation = generation + 1;
        /* Use an odd ten bit generation tag so an old handle need not match a reused slot. */
        timer->tag = (((timer_system_state.generation) << 1) & 0x3FE) | 1;
        return addressBits | timer->tag;
    } while (0);
}
