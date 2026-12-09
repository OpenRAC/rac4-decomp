#include "common.h"

extern void *func_004964F0(void);
extern s32 func_00502940(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 func_00504F68(u32 id, s32 enabled);
extern s32 func_00505DD0(u32 id, s32 amount);
extern s32 func_00506B70(u32 key);

/* Initialize UI widget group for slot arg1 and attach it to parent arg0. */
void func_0049E048(u32 arg0, s32 arg1)
{
    s32 i;

    func_00506B70((arg1 << 6) + 0x120001);
    for (i = 0; i < 1; i++) {
        func_00502940((s32)func_004964F0(), 0, 2, 1, 0, (arg1 << 6) + (i << 5) + 0x120002);
        func_00505DD0((arg1 << 6) + 0x120001, (arg1 << 6) + (i << 5) + 0x120002);
        func_00504F68((arg1 << 6) + (i << 5) + 0x120002, 0);
        func_00504F68((arg1 << 6) + (i << 5) + 0x120004, 0);
    }
    func_00505DD0(arg0, (arg1 << 6) + 0x120001);
}
