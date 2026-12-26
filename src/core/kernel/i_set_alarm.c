/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00125E48 (NTSC-U func_00125E48, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct AlarmRecord {
    struct AlarmRecord *next;
    volatile s32 id;
    s32 callback;
    s32 argument;
} AlarmRecord;

extern AlarmRecord *alarm_free_list;
extern s32 timer_allocate_locked(void);
extern void timer_set_handler_locked(s32, s32, void *, AlarmRecord *);
extern void timer_start_locked(s32);
extern void alarm_dispatch(void);

static inline AlarmRecord *var1(void) {
    AlarmRecord *n = alarm_free_list;
    if (n != 0) {
        alarm_free_list = n->next;
    }
    return n;
}

static inline void var2(AlarmRecord *n) {
    n->next = alarm_free_list;
    alarm_free_list = n;
}

/* Interrupt-context version of the alarm setup: takes an alarm record and a timer counter and
   starts it. Returns an alarm handle or an error code. */
s32 i_set_alarm(s32 time, s32 callback, s32 argument) {
    AlarmRecord *alarm;
    s32 id;

    if (callback == 0) {
        return 0x80000016;
    }
    alarm = var1();
    if (alarm == 0) {
        return 0x80008005;
    }
    id = timer_allocate_locked();
    if (id < 0) {
        var2(alarm);
        alarm->id = 0;
        return id;
    }
    alarm->callback = callback;
    alarm->argument = argument;
    alarm->id = id;
    timer_set_handler_locked(id, time, alarm_dispatch, alarm);
    timer_start_locked(id);
    return ((s32)alarm << 4) | (id & 0xFE) | 1;
}
