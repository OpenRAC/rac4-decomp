#include "common.h"
#include "names/level_02.h"
#include "names/levels.h"

extern void target_objective_get_progress(void);
extern void func_L02_004CF700(void);
static void *target_object_interface[2] = {(void *)target_objective_get_progress, (void *)func_L02_004CF700};

/* Interface lookup: for id 20 returns a table of two functions and stores its size in bytes;
   returns 0 for other ids. */
s32 target_object_get_interface(s32 unused, s32 interface_id, u32 *size) {
    if (interface_id == 20) {
        *size = 8;
        return (u32)target_object_interface;
    }
    return 0;
}
