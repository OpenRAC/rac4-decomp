#include "common.h"
#include "names/level_00.h"

extern void *func_00698D80();
extern void func_00697A00(s32, s32);
extern s32 gui_manager_level[];

/* Passes the argument and the current GUI table to func_00697A00 when a table is loaded, and
   returns 1 when it did. */
s32 func_L00_0069DF18(s32 value) {
    void *var_v0;
    void *temp_v1;
    s32 var_a0;
    s32 var_s1;

    var_s1 = 0;
    temp_v1 = gui_manager_level;
    if (*(void **)((u8 *)temp_v1 + 4) != NULL) {
        var_v0 = temp_v1;
    } else {
        var_v0 = func_00698D80();
    }
    temp_v1 = *(void **)((u8 *)var_v0 + 4);
    var_a0 = 0;
    if (temp_v1 != NULL) {
        var_a0 = *(s32 *)((u8 *)temp_v1 + (*(s32 *)((u8 *)temp_v1 + 0x14) << 2));
    }
    if (var_a0 != 0) {
        var_s1 = 1;
        func_00697A00(var_a0, value);
    }
    return var_s1;
}
