/* cflags: @ee296 -O2 -G0 */
/* The caller only matches when the clock reader is compiled in the same file. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"
typedef struct {
    u32 ms, sec, min, hour, day, month, year, unused, tick;
} Time;
extern u8 net_date_time_cached;
extern Time net_date_time_cache;
extern s32 net_clock_ms(void *);
extern s32 fs_devctl(const char *, s32, void *, s32, void *, s32);
extern void func_00155A98__pal(void *);
extern char str_cdrom0[];

/* Reads the console's real-time clock, converts its BCD fields into the cached date and time and
   notes the network clock time of the reading. Returns 0 or 0x640. */
s32 net_rtc_read(void) {
    u8 buf[8];

    if (fs_devctl(str_cdrom0, 0x430C, 0, 0, buf, 8) < 0) {
        return 0x640;
    }
    func_00155A98__pal(buf);
    net_date_time_cache.ms = 0;
    net_date_time_cache.sec = (buf[1] >> 4) * 10 + (buf[1] & 0xF);
    net_date_time_cache.min = (buf[2] >> 4) * 10 + (buf[2] & 0xF);
    net_date_time_cache.hour = (buf[3] >> 4) * 10 + (buf[3] & 0xF);
    net_date_time_cache.day = (buf[5] >> 4) * 10 + (buf[5] & 0xF);
    net_date_time_cache.month = (buf[6] >> 4) * 10 + (buf[6] & 0xF);
    net_date_time_cache.year = (buf[7] >> 4) * 10 + (buf[7] & 0xF);
    return net_clock_ms(&net_date_time_cache.tick) == 0 ? 0 : 0x640;
}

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
    date_time = net_date_time_cache;
    if (net_clock_ms(&now_ms))
        return 0x640;
    date_time.ms += now_ms - net_date_time_cache.tick;
    date_time.sec += date_time.ms / 1000;
    date_time.ms %= 1000;
    date_time.min += date_time.sec / 60;
    date_time.sec %= 60;
    date_time.hour += date_time.min / 60;
    date_time.min %= 60;
    if (date_time.hour >= 24) {
        if (net_rtc_read())
            return 0x640;
        date_time = net_date_time_cache;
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
