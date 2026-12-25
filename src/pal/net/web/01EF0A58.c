/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/resident_data.h"

typedef struct Type1 Type1;
typedef struct {
    char pad0[0x38];
    s64 (*f38)(Type1 *);
} Type2;
struct Type1 {
    char pad0[0x10];
    Type2 *f10;
};

extern s32 func_01EEE12C(void);
extern Type1 *func_01EEE45C(void);
extern s32 timer_last_time;

/* Calls method f38 of the given object, or of the current one when none is given, and keeps the result. */
s32 func_01EF0A58__pal(Type1 *clock) {
    s32 t = func_01EEE12C();

    if (clock != 0) {
        timer_last_time = clock->f10->f38(clock);
    } else if (t != 0) {
        Type1 *p = func_01EEE45C();
        timer_last_time = p->f10->f38(p);
    } else {
        timer_last_time = 0;
    }
    return timer_last_time;
}
