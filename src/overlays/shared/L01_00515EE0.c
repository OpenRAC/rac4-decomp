/* cflags: */
/* C from the PAL source src/pal/overlays/shared/L01_00518118.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

extern void func_L01_00516F90(void);
extern void func_L01_00516FB0(void);
extern void func_L01_00516FD0(void);
extern void func_L01_00516FE0(void);
extern void func_L01_00517020(void);
void *D_002227D0[2] = { func_L01_00516F90, func_L01_00516FB0 };
void *D_002227D8 = func_L01_00516FD0; /* third entry of the 0x13 table (*len = 0xC) */
void *D_002227E0[2] = { func_L01_00516FE0, func_L01_00517020 };
extern u8 D_003AC378[];

/* Returns the callback table for this id (0, 0x13 or 0x14) and stores its length in *len; 0 for any other id. */
u8 *func_L01_00515EE0(s32 unused, s32 id, s32 *len)
{
    switch (id) {
    case 0:
        *len = 0x14;
        return D_003AC378;
    case 0x13:
        *len = 0xC;
        return (u8 *)D_002227D0;
    case 0x14:
        *len = 8;
        return (u8 *)D_002227E0;
    }
    return 0;
}
