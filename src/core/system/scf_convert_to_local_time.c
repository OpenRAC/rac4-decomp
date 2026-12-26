/* cflags: @ee29 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp PAL's func_00192418. */
#include "common.h"
#include "names/core.h"

extern void scf_adjust_clock_minutes(void *, s32);

/* Shifts a clock record from Japan time to the console's local time, using the configured time
   zone and daylight saving flag. */
void scf_convert_to_local_time(void *clock) {
    s32 time_zone = scf_get_time_zone();
    s32 summer_time = scf_get_summer_time();
    scf_adjust_clock_minutes(clock, time_zone - 0x21C + summer_time * 0x3C);
}
