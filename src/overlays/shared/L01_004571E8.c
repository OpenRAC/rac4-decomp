/* cflags: @ee29 -O2 -G16 */
#include "common.h"

extern void func_L01_0045D648(void);
extern void func_L01_0045D658(void);
void (*D_00221790)(void) = func_L01_0045D658;
void (*D_00221798[4])(void) = { 0, func_L01_0045D648, 0, 0 };
extern u8 D_003A6C40[];

/* Returns the table for callback kind 13, 14 or 15 and writes its size in bytes through size;
   returns 0 for any other kind. */
void *func_L01_004571E8(void *arg0, s32 kind, s32 *size) {
    switch (kind) {
    case 14: *size = 28; return D_003A6C40;
    case 13: *size = 4; return &D_00221790;
    case 15: *size = 16; return D_00221798;
    default: return 0;
    }
}
