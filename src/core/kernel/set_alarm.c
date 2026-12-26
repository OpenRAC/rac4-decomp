/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00125D18 (NTSC-U func_00125D18, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct AlarmRecord {
    struct AlarmRecord *next;
    volatile int id;
    void *callback;
    void *arg;
} AlarmRecord;
extern AlarmRecord *alarm_free_list;
extern int alloc_counter(void);
extern s32 set_counter_handler(int id, int arg0, void *cb, void *arg);
extern void start_counter(int id);
extern void alarm_dispatch();
int disable_interrupts(void);
int enable_interrupts(void);

/* Sets a one-shot alarm: takes an alarm record and a timer counter, installs the callback and
   argument and starts the counter. Returns an alarm handle or an error code. */
int set_alarm(int time, void *callback, void *argument)
{
    AlarmRecord *alarm;
    AlarmRecord *head;
    int interrupts_were_on;
    int id;

    if (callback == 0) {
        return 0x80000016;
    }
    interrupts_were_on = disable_interrupts();
    head = alarm_free_list;
    if (head) {
        alarm_free_list = head->next;
    }
    alarm = head;
    if (alarm == 0) {
        if (interrupts_were_on) {
            enable_interrupts();
        }
        return 0x80008005;
    }
    id = alloc_counter();
    if (id < 0) {
        alarm->next = alarm_free_list;
        alarm_free_list = alarm;
        alarm->id = 0;
        if (interrupts_were_on) {
            enable_interrupts();
        }
        return id;
    }
    alarm->callback = callback;
    alarm->arg = argument;
    alarm->id = id;
    set_counter_handler(id, time, alarm_dispatch, alarm);
    start_counter(id);
    if (interrupts_were_on) {
        enable_interrupts();
    }
    return ((u32)alarm << 4) | (id & 0xFE) | 1;
}
