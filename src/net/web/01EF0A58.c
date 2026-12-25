/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/resident_data.h"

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

/* Reads the clock through the given timer source (or the default one when none is given),
   remembers the value and returns it; 0 if there is no source. */
s32 func_01EF0A58(Type1 *clock)
{
    s32 context = func_01EEE12C();
    if (clock != NULL) {
        timer_last_time = clock->f10->f38(clock);
    } else if (context != 0) {
        Type1 *p = func_01EEE45C();
        timer_last_time = p->f10->f38(p);
    } else {
        timer_last_time = 0;
    }
    return timer_last_time;
}
