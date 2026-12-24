/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"

extern s32 func_0012D420(void);
extern s32 func_0012D470(void);

/* Waits for the start of the next vertical blank. */
void func_00127030(void)
{
    s32 on;

    on = func_0012D420();
    *(volatile u32 *)0x1000F000 = 4;
    CpuSync();
    if (on) {
        func_0012D470();
    }
    while (!(*(volatile u32 *)0x1000F000 & 4)) {
    }
    on = func_0012D420();
    *(volatile u32 *)0x1000F000 = 4;
    CpuSync();
    if (on) {
        func_0012D470();
    }
}
