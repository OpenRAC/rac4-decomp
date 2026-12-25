#include "common.h"

/* Stores the address of the wipe-and-free buffer routine at +8 of the record and returns 0. */
s32 func_L00_00531A40(void *method) {
    extern void D_00531A58(void);
    *(u32*)((u8*)method + 8) = (u32)&D_00531A58;
    return 0;
}
