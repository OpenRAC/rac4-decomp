/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 fs_devctl();
extern void scf_convert_to_local_time();
extern s32 net_clock_ms(void *arg0);
extern s32 str_cdrom0[];
extern s32 net_date_time_cache[];

/* Reads the console's real-time clock, converts its BCD fields into the cached date and time and
   notes the network clock time of the reading. Returns 0 or 0x640. */
s32 net_rtc_read(void) {
    u8 buf[8];

    if (fs_devctl(str_cdrom0, 0x430C, 0, 0, buf, 8) < 0) {
        return 0x640;
    }
    scf_convert_to_local_time(buf);
    net_date_time_cache[0] = 0;
    net_date_time_cache[1] = (buf[1] >> 4) * 10 + (buf[1] & 0xF);
    net_date_time_cache[2] = (buf[2] >> 4) * 10 + (buf[2] & 0xF);
    net_date_time_cache[3] = (buf[3] >> 4) * 10 + (buf[3] & 0xF);
    net_date_time_cache[4] = (buf[5] >> 4) * 10 + (buf[5] & 0xF);
    net_date_time_cache[5] = (buf[6] >> 4) * 10 + (buf[6] & 0xF);
    net_date_time_cache[6] = (buf[7] >> 4) * 10 + (buf[7] & 0xF);
    return net_clock_ms(net_date_time_cache + 8) == 0 ? 0 : 0x640;
}

typedef struct {
    u32 ms, sec, min, hour, day, month, year, unused, tick;
} Time;

extern u8 net_date_time_cached;
extern s32 net_clock_ms(void *);

/* Stores in out the current date and time: the cached clock reading advanced by the milliseconds
   elapsed since it, reading the clock again when the day rolls over. Returns 0, 2 for NULL, or
   0x640. */
s32 net_date_time_now(Time *out) {
    Time date_time;
    u32 now_ms;
    if (!out)
        return 2;
    if (!net_date_time_cached) {
        if (net_rtc_read())
            return 0x640;
        net_date_time_cached = 1;
    }
    date_time = *(Time *)net_date_time_cache;
    if (net_clock_ms(&now_ms))
        return 0x640;
    date_time.ms += now_ms - ((Time *)net_date_time_cache)->tick;
    date_time.sec += date_time.ms / 1000;
    date_time.ms %= 1000;
    date_time.min += date_time.sec / 60;
    date_time.sec %= 60;
    date_time.hour += date_time.min / 60;
    date_time.min %= 60;
    if (date_time.hour >= 24) {
        if (net_rtc_read())
            return 0x640;
        date_time = *(Time *)net_date_time_cache;
    }
    out->year = date_time.year;
    out->month = date_time.month;
    out->day = date_time.day;
    out->hour = date_time.hour;
    out->min = date_time.min;
    out->sec = date_time.sec;
    out->ms = date_time.ms;
    out->tick = date_time.tick;
    return 0;
}
