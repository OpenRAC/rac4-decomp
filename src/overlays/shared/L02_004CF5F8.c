#include "common.h"

extern void func_L02_004CF710(void);
extern void func_L02_004CF700(void);
static void *D_00222240[2] = {(void *)func_L02_004CF710, (void *)func_L02_004CF700};

/* Interface lookup: for id 20 returns a table of two functions and stores its size in bytes;
   returns 0 for other ids. */
s32 func_L02_004CF5F8(s32 unused, s32 interface_id, u32 *size) {
    if (interface_id == 20) {
        *size = 8;
        return (u32)D_00222240;
    }
    return 0;
}
