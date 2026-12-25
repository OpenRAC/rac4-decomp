/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_time_callbacks.h"
#include "names/pal/levels.h"

extern TimeValue *func_L00_00520FB8(TimeValue *out);
extern TimeValue *func_L00_00521018(TimeValue *out, const TimeValue *value, s32 seconds, s32 nanoseconds);
extern s32 ssl_time_compare(const TimeValue *first, const TimeValue *second);
extern s32 func_L00_00521178(const char *text, s32 length, s32 mode, TimeValue *out);
extern s32 ssl_time_encode(TimeValue *value, s32 mode, u8 *out, s32 size);

s32 func_L00_00508AA8(void)
{
    ssl_set_clock_callback(func_L00_00520FB8);
    func_L00_00520FB0(func_L00_00521018);
    func_L00_00521000(ssl_time_compare);
    ssl_set_time_parser(func_L00_00521178);
    ssl_set_time_formatter(ssl_time_encode);
    return 1;
}
