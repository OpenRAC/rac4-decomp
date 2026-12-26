#include "common.h"
#include "names/level_08.h"
#include "names/levels.h"

extern void func_L08_004D1890(void);
extern void func_L08_004D18D8(void);
void *selector17_interface_methods[2] = {(void *)func_L08_004D1890, (void *)func_L08_004D18D8};

/* For selector 17, stores 12 in *out_size and returns the address of a table of two callbacks;
   returns 0 for any other selector. */
s32 objective_status_interface_get_l08(s32 unused, s32 selector, u32 *out_size) {
    if (selector == 17) {
        *out_size = 12;
        return (u32)selector17_interface_methods;
    }
    return 0;
}
