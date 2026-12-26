/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern void decode_bcd_time_fields(unsigned char *clock);
extern void encode_bcd_time_fields(unsigned char *clock);
extern void scf_add_hour(unsigned char *clock);
extern void scf_sub_hour(unsigned char *clock);

/* from rac2-decomp's func_00131A08 */
void scf_adjust_clock_minutes(unsigned char *clock, int offset) {
    int minutes;
    decode_bcd_time_fields(clock);
    minutes = clock[2] + offset;
    if (minutes >= 0) {
        while (minutes >= 60) {
            scf_add_hour(clock);
            minutes -= 60;
        }
    } else {
        do {
            minutes += 60;
            scf_sub_hour(clock);
        } while (minutes < 0);
    }
    clock[2] = minutes;
    encode_bcd_time_fields(clock);
}
