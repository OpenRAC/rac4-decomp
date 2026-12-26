/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_time_callbacks.h"
#include "names/pal/levels.h"

extern TimeValue *ssl_time_read(TimeValue *out);
extern TimeValue *ssl_time_offset(TimeValue *out, const TimeValue *value, s32 seconds, s32 nanoseconds);
extern s32 ssl_time_compare(const TimeValue *first, const TimeValue *second);
extern s32 ssl_time_decode(const char *text, s32 length, s32 mode, TimeValue *out);
extern s32 ssl_time_encode(TimeValue *value, s32 mode, u8 *out, s32 size);

s32 ssl_register_time_methods(void)
{
    ssl_set_clock_callback(ssl_time_read);
    ssl_set_time_adder(ssl_time_offset);
    ssl_set_time_comparer(ssl_time_compare);
    ssl_set_time_parser(ssl_time_decode);
    ssl_set_time_formatter(ssl_time_encode);
    return 1;
}
