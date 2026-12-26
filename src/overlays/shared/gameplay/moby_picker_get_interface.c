#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void moby_picker_start(void);
extern void func_L01_004E51F0(void);
void *moby_picker_interface[2] = {(void *)moby_picker_start, (void *)func_L01_004E51F0};

/* For interface id 11, stores 16 in the size output and returns the picker's function table;
   returns 0 otherwise. */
s32 moby_picker_get_interface(s32 unused, s32 interface_id, u32 *size_out) {
    if (interface_id == 11) {
        *size_out = 16;
        return (u32)moby_picker_interface;
    }
    return 0;
}
