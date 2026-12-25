/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "pal/menu_time_callbacks.h"
#include "names/levels.h"

extern TimeValue *func_L00_00520AB8(TimeValue *);
extern TimeValue *func_L00_00520B18(TimeValue *, const TimeValue *, s32, s32);
extern s32 ssl_time_compare(const TimeValue *, const TimeValue *);
extern s32 func_L00_00520C78(const char *, s32, s32, TimeValue *);
extern s32 ssl_time_encode(TimeValue *, s32, u8 *, s32);
extern void ssl_set_clock_callback(MenuTimeRead);
extern void ssl_set_time_formatter(MenuTimeFormat);

/* Register the menu's time callbacks. */
s32 func_L00_005085A8(void) {
    ssl_set_clock_callback(func_L00_00520AB8);
    func_L00_00520FB0(func_L00_00520B18);
    func_L00_00521000(ssl_time_compare);
    ssl_set_time_parser(func_L00_00520C78);
    ssl_set_time_formatter(ssl_time_encode);
    return 1;
}
