/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0013AA40 (NTSC-U func_0013AA40, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 scf_bin_to_bcd();
typedef struct {
    u8 x0;
    u8 second;
    u8 minute;
    u8 hour;
    u8 x4;
    u8 day;
    u8 month;
    u8 year;
} ClockRecord;
/* Converts the six binary date and time fields of a clock record to BCD in place. */
void encode_bcd_time_fields(ClockRecord *clock) {
    clock->year = scf_bin_to_bcd(clock->year);
    clock->month = scf_bin_to_bcd(clock->month);
    clock->day = scf_bin_to_bcd(clock->day);
    clock->hour = scf_bin_to_bcd(clock->hour);
    clock->minute = scf_bin_to_bcd(clock->minute);
    clock->second = scf_bin_to_bcd(clock->second);
}
