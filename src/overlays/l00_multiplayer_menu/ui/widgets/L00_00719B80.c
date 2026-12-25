/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"

extern void func_L00_00719880(void *arg0, s32 arg1, s32 arg2);
extern void func_L00_0071AB38(void *);
extern void func_L00_0071AB68(void *, s32);
extern void func_L00_0071ABD8(void *, s32);
extern void func_L00_0071ACC0(void *, s32);
extern s32 func_L00_0071AB60(void *);

s32 func_L00_00719B80(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, u8 arg8) STACK_ARGS;

/* Sets up the text entry screen at +0x100 (maximum length clamped to 199, keyboard type and two
   flags), runs menu page 0x27 modally with the given poll and returns the screen's result, or 0
   when there is no screen. */
s32 func_L00_00719B80(void *menu, s32 arg1, s32 destination, s32 arg3, s32 max_length, s32 keyboard_type, s32 check_connection, s32 poll, u8 flag_278) {
    u8 *entry = *(u8 **)((u8 *)menu + 0x100);
    s32 last_index;
    u8 saved_flag;

    if (entry != 0) {
        func_L00_0071AB38(entry);
        func_L00_0071AB68(entry, destination);
        func_L00_0071ABD8(entry, keyboard_type);
        last_index = max_length - 1;
        *(s32 *)(entry + 0x358) = last_index < 200 ? last_index : 199;
        func_L00_0071ACC0(entry, check_connection);
        saved_flag = *(entry + 0x278);
        *(entry + 0x278) = flag_278;
        func_L00_00719880(menu, 0x27, poll);
        *(entry + 0x278) = saved_flag;
        return func_L00_0071AB60(entry);
    }
    return 0;
}
