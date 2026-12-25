/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00125D18 (NTSC-U func_00125D18, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct Type1 {
    struct Type1 *f0;
    volatile int id;
    void *f8;
    void *arg;
} Type1;
extern Type1 *alarm_free_list;
extern int alloc_counter(void);
extern s32 set_counter_handler(int id, int arg0, void *cb, void *arg);
extern void start_counter(int id);
extern void func_0012E918();
int disable_interrupts(void);
int enable_interrupts(void);

/* Sets a one-shot alarm: takes an alarm record and a timer counter, installs the callback and
   argument and starts the counter. Returns an alarm handle or an error code. */
int func_0012E978(int time, void *callback, void *argument)
{
    Type1 *alarm;
    Type1 *head;
    int interrupts_were_on;
    int id;

    if (callback == 0) {
        return 0x80000016;
    }
    interrupts_were_on = disable_interrupts();
    head = alarm_free_list;
    if (head) {
        alarm_free_list = head->f0;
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
        alarm->f0 = alarm_free_list;
        alarm_free_list = alarm;
        alarm->id = 0;
        if (interrupts_were_on) {
            enable_interrupts();
        }
        return id;
    }
    alarm->f8 = callback;
    alarm->arg = argument;
    alarm->id = id;
    set_counter_handler(id, time, func_0012E918, alarm);
    start_counter(id);
    if (interrupts_were_on) {
        enable_interrupts();
    }
    return ((u32)alarm << 4) | (id & 0xFE) | 1;
}
