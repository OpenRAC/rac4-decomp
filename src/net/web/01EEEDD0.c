/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/resident_data.h"

s32 func_01EEEE20(s32);
s32 func_01EEFE94(s32);
extern s32 web_manager;

/* If the web manager exists, shuts `manager` down and frees it when `free_memory` is set. */
void func_01EEEDD0(s32 manager, s32 free_memory) {
    if (web_manager != 0) {
        func_01EEEE20(manager);
        if (free_memory != 0) {
            func_01EEFE94(manager);
        }
    }
}
