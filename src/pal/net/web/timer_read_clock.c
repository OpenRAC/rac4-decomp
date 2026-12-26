/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct TimerSource TimerSource;
typedef struct {
    char pad0[0x38];
    s64 (*read_clock)(TimerSource *);
} TimerSourceVtable;
struct TimerSource {
    char pad0[0x10];
    TimerSourceVtable *vtable;
};

extern s32 web_get_manager(void);
extern TimerSource *web_get_host(void);
extern s32 timer_last_time;

/* Calls method f38 of the given object, or of the current one when none is given, and keeps the result. */
s32 timer_read_clock(TimerSource *clock) {
    s32 t = web_get_manager();

    if (clock != 0) {
        timer_last_time = clock->vtable->read_clock(clock);
    } else if (t != 0) {
        TimerSource *p = web_get_host();
        timer_last_time = p->vtable->read_clock(p);
    } else {
        timer_last_time = 0;
    }
    return timer_last_time;
}
