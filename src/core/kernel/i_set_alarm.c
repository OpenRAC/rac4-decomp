/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00125E48 (NTSC-U func_00125E48, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct Type1 {
    struct Type1 *f0;
    volatile s32 id;
    s32 x8;
    s32 xC;
} Type1;

extern Type1 *alarm_free_list;
extern s32 func_0012E3F0(void);
extern void func_0012E6D0(s32, s32, void *, Type1 *);
extern void func_0012E5A0(s32);
extern void func_0012E918(void);

static inline Type1 *var1(void) {
    Type1 *n = alarm_free_list;
    if (n != 0) {
        alarm_free_list = n->f0;
    }
    return n;
}

static inline void var2(Type1 *n) {
    n->f0 = alarm_free_list;
    alarm_free_list = n;
}

/* Interrupt-context version of the alarm setup: takes an alarm record and a timer counter and
   starts it. Returns an alarm handle or an error code. */
s32 i_set_alarm(s32 time, s32 callback, s32 argument) {
    Type1 *alarm;
    s32 id;

    if (callback == 0) {
        return 0x80000016;
    }
    alarm = var1();
    if (alarm == 0) {
        return 0x80008005;
    }
    id = func_0012E3F0();
    if (id < 0) {
        var2(alarm);
        alarm->id = 0;
        return id;
    }
    alarm->x8 = callback;
    alarm->xC = argument;
    alarm->id = id;
    func_0012E6D0(id, time, func_0012E918, alarm);
    func_0012E5A0(id);
    return ((s32)alarm << 4) | (id & 0xFE) | 1;
}
