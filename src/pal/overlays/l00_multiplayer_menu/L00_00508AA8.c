/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_time_callbacks.h"

extern TimeValue *func_L00_00520FB8(TimeValue *out);
extern TimeValue *func_L00_00521018(TimeValue *out, const TimeValue *value, s32 seconds, s32 nanoseconds);
extern s32 func_L00_005210C8(const TimeValue *first, const TimeValue *second);
extern s32 func_L00_00521178(const char *text, s32 length, s32 mode, TimeValue *out);
extern s32 func_L00_005211D8(TimeValue *value, s32 mode, u8 *out, s32 size);

s32 func_L00_00508AA8(void)
{
    func_L00_00520FA8(func_L00_00520FB8);
    func_L00_00520FB0(func_L00_00521018);
    func_L00_00521000(func_L00_005210C8);
    func_L00_00521050(func_L00_00521178);
    func_L00_005215A0(func_L00_005211D8);
    return 1;
}
