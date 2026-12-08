/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "pal/menu_time_callbacks.h"

extern TimeValue *func_L00_00520AB8(TimeValue *);
extern TimeValue *func_L00_00520B18(TimeValue *, const TimeValue *, s32, s32);
extern s32 func_L00_00520BC8(const TimeValue *, const TimeValue *);
extern s32 func_L00_00520C78(const char *, s32, s32, TimeValue *);
extern s32 func_L00_00520CD8(TimeValue *, s32, u8 *, s32);
extern void func_L00_00520AA8(MenuTimeRead);
extern void func_L00_005210A0(MenuTimeFormat);

/* Register the menu's time callbacks. */
s32 func_L00_005085A8(void) {
    func_L00_00520AA8(func_L00_00520AB8);
    func_L00_00520FB0(func_L00_00520B18);
    func_L00_00521000(func_L00_00520BC8);
    func_L00_00521050(func_L00_00520C78);
    func_L00_005210A0(func_L00_00520CD8);
    return 1;
}
