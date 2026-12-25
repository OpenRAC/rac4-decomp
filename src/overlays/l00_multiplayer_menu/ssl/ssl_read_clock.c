/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
s32 func_138290(void *);
s32 bcd_to_decimal(u8 *);
s32 calendar_day_of_year(s32, s32, s32);
s32 calendar_epoch_seconds(s32 *);
/* Reads the console clock, converts the BCD calendar to seconds from 1970 and returns it, or -1
   if the clock cannot be read. */
s32 ssl_read_clock(void) {
    u8 clock[0x30];
    s32 ok;
    ok = func_138290(clock);
    if (ok == 0 || clock[0] != 0) return -1;
    *(s32 *)(clock + 0x24) = bcd_to_decimal(clock + 7) + 0x64;
    *(s32 *)(clock + 0x20) = bcd_to_decimal(clock + 6) - 1;
    *(s32 *)(clock + 0x1C) = bcd_to_decimal(clock + 5);
    *(s32 *)(clock + 0x18) = bcd_to_decimal(clock + 3);
    *(s32 *)(clock + 0x14) = bcd_to_decimal(clock + 2);
    *(s32 *)(clock + 0x10) = bcd_to_decimal(clock + 1);
    *(s32 *)(clock + 0x28) = calendar_day_of_year(*(s32 *)(clock + 0x24) + 0x76C, *(s32 *)(clock + 0x20), *(s32 *)(clock + 0x1C));
    return calendar_epoch_seconds((s32 *)(clock + 0x10));
}
