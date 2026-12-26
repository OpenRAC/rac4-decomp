/* cflags: -O2 -G0 -fno-strict-aliasing @ee296 */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050EC58. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 days_in_month_by_number[];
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
    s16 pad;
} DateRecord;

extern s32 generalized_time_parse_fraction(void *, const u8 *, u32, u32 *, u32);

/* Parses a GeneralizedTime string (YYYYMMDDhh, then optional minutes, seconds, fraction and Z or
   +-hhmm zone) into a date record and normalizes it to UTC. Returns 0x804 for bad input. */
s32 generalized_time_parse(DateRecord *date, const u8 *text, u32 length)
{
    u32 pos;
    s32 state;
    s32 zone_seen;
    s32 error;

    zone_seen = 0;
    ((s32 (*)(void *, s32, s32))mem_set_checked)(date, 0, 0x14);
    error = 0;
    state = 1;
    if (!((u8)(text[0] - '0') < 10 && (u8)(text[1] - '0') < 10 && (u8)(text[2] - '0') < 10 && (u8)(text[3] - '0') < 10 &&
          (u8)(text[4] - '0') < 10 && (u8)(text[5] - '0') < 10 && (u8)(text[6] - '0') < 10 && (u8)(text[7] - '0') < 10 &&
          (u8)(text[8] - '0') < 10 && (u8)(text[9] - '0') < 10))
        return 0x804;
    date->year = (text[0] - '0') * 1000;
    date->year += (text[1] - '0') * 100;
    date->year += (text[2] - '0') * 10;
    date->year += text[3] - '0';
    date->month = (text[4] - '0') * 10;
    date->month += text[5] - '0';
    date->day = (text[6] - '0') * 10;
    date->day += text[7] - '0';
    date->hour = (text[8] - '0') * 10;
    date->hour += text[9] - '0';
    if (date->year >= 10000 || date->month == 0 || date->month > 12 || date->day == 0 ||
        date->day > ((date->year % 4 == 0 && date->month == 2) ? 29 : (u32)days_in_month_by_number[date->month]) ||
        date->hour >= 24)
        return 0x804;
    pos = 10;
    while (pos < length) {
        if (zone_seen) {
            error = 0x804;
            break;
        }
        switch (text[pos]) {
        case ',':
        case '.':
            pos++;
            error = generalized_time_parse_fraction(date, text, length, &pos, state);
            if (error)
                return 0x804;
            state = 3;
            break;
        case 'Z':
            pos++;
            zone_seen = 1;
            break;
        case '+':
        case '-':
            pos++;
            if ((u8)(text[pos] - '0') >= 10 || (u8)(text[pos + 1] - '0') >= 10 || (u8)(text[pos + 2] - '0') >= 10 ||
                (u8)(text[pos + 3] - '0') >= 10) {
                error = 0x804;
                break;
            }
            {
                u32 zone_hours = (text[pos] - '0') * 10 + (text[pos + 1] - '0');
                u32 zone_minutes = (text[pos + 2] - '0') * 10 + (text[pos + 3] - '0');
                if (zone_hours < 24 && zone_minutes < 60) {
                    s32 zone_offset;
                    date->zone_minutes = zone_minutes + zone_hours * 60;
                    zone_offset = date->zone_minutes;
                    if (text[pos - 1] == '-')
                        zone_offset = -zone_offset;
                    date->zone_minutes = zone_offset;
                    pos += 4;
                    zone_seen = 1;
                } else {
                    error = 0x804;
                }
            }
            break;
        default:
            if ((u8)(text[pos] - '0') >= 10 || (u8)(text[pos + 1] - '0') >= 10) {
                error = 0x804;
                break;
            }
            switch (state) {
            case 1:
                date->minute = (text[pos] - '0') * 10;
                date->minute += text[pos + 1] - '0';
                if (date->minute >= 60) {
                    error = 0x804;
                    break;
                }
                pos += 2;
                state = 2;
                break;
            case 2:
                date->second = (text[pos] - '0') * 10;
                date->second += text[pos + 1] - '0';
                if (date->second >= 60) {
                    error = 0x804;
                    break;
                }
                pos += 2;
                state = 3;
                break;
            default:
                error = 0x804;
                break;
            }
            break;
        }
        if (error)
            return error;
    }
    if (error)
        return error;
    return date_record_normalise_to_utc(date);
}
