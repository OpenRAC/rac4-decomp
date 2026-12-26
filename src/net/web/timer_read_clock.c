/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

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

/* Reads the clock through the given timer source (or the default one when none is given),
   remembers the value and returns it; 0 if there is no source. */
s32 timer_read_clock(TimerSource *clock)
{
    s32 context = web_get_manager();
    if (clock != NULL) {
        timer_last_time = clock->vtable->read_clock(clock);
    } else if (context != 0) {
        TimerSource *p = web_get_host();
        timer_last_time = p->vtable->read_clock(p);
    } else {
        timer_last_time = 0;
    }
    return timer_last_time;
}
