/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "pal/menu_time_callbacks.h"
#include "names/levels.h"

extern TimeValue *ssl_time_read(TimeValue *);
extern TimeValue *ssl_time_offset(TimeValue *, const TimeValue *, s32, s32);
extern s32 ssl_time_compare(const TimeValue *, const TimeValue *);
extern s32 ssl_time_decode(const char *, s32, s32, TimeValue *);
extern s32 ssl_time_encode(TimeValue *, s32, u8 *, s32);
extern void ssl_set_clock_callback(MenuTimeRead);
extern void ssl_set_time_formatter(MenuTimeFormat);

/* Register the menu's time callbacks. */
s32 ssl_register_time_methods(void) {
    ssl_set_clock_callback(ssl_time_read);
    ssl_set_time_adder(ssl_time_offset);
    ssl_set_time_comparer(ssl_time_compare);
    ssl_set_time_parser(ssl_time_decode);
    ssl_set_time_formatter(ssl_time_encode);
    return 1;
}
