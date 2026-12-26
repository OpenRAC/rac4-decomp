/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050E948. */
#include "common.h"
#include "names/pal/game.h"

extern void mem_set_checked(void *, s32, s32);
extern s32 date_record_normalise_to_utc(void *);

typedef struct {
    u16 year;
    u16 month;
    u16 day;
    u16 hour;
    u16 minute;
    u16 second;
    u32 microseconds;
    s16 zone_minutes;
} DateRecord;

/* Normalizes a date record to UTC and writes it as "YYYYMMDDhhmmss[.ffffff]Z", dropping trailing
   zeros of the fraction, and stores the length. Returns 0 or the normalizing error. */
s32 generalized_time_format(u8 *text, s32 *text_length, DateRecord *date)
{
    s32 error;
    s32 length;

    mem_set_checked(text, 0, 26);
    error = date_record_normalise_to_utc(date);
    if (error != 0) return error;

    text[0] = date->year / 1000 + '0';
    text[1] = date->year % 1000 / 100 + '0';
    text[2] = date->year % 100 / 10 + '0';
    text[3] = date->year % 10 + '0';
    text[4] = date->month / 10 + '0';
    text[5] = date->month % 10 + '0';
    text[6] = date->day / 10 + '0';
    text[7] = date->day % 10 + '0';
    text[8] = date->hour / 10 + '0';
    text[9] = date->hour % 10 + '0';
    text[10] = date->minute / 10 + '0';
    text[11] = date->minute % 10 + '0';
    text[12] = date->second / 10 + '0';
    text[13] = date->second % 10 + '0';
    length = 14;
    if (date->microseconds != 0) {
        text[14] = '.';
        text[15] = date->microseconds / 100000 + '0';
        text[16] = date->microseconds % 100000 / 10000 + '0';
        text[17] = date->microseconds % 10000 / 1000 + '0';
        text[18] = date->microseconds % 1000 / 100 + '0';
        text[19] = date->microseconds % 100 / 10 + '0';
        text[20] = date->microseconds % 10 + '0';
        length = 21;
        while (text[length - 1] == '0') {
            length--;
        }
    }
    text[length++] = 'Z';
    *text_length = length;
    return 0;
}
