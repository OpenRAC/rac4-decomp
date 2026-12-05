/* Not matching yet: EXACT (tools/try_func.py func_00159D00 --diff). Not part of the build. */
#include "common.h"

extern void func_00127600(int n);
extern void func_00131A08(s32, s32);
extern s32 func_00139940(s32 a0);
extern s32 func_0013A0F0(void);
extern s32 func_0013A7A0(s32 mode, s32 *cmd, s32 *result);
extern void func_0013AFF8(void);
extern s32 func_0013B088(void *a);
extern s32 func_0013B460(void);
extern s32 func_0013B810(s32 port, s32 slot);
extern s32 func_01E9A0F0(void);
extern void func_01E9A590(s32);

void func_00159D00(void) {
    s32 i;

    func_01E9A590(0);
    func_01E9A0F0();
    func_00131A08(0, 0);
    func_00139940(0);
    func_00127600(2);
    for (i = 0; i < 8; i++) {
        func_0013B810(i >= 4, i % 4);
    }
    func_0013B088(0);
    func_0013B088(1);
    func_0013B460();
    func_0013AFF8();
    func_0013A7A0(0, 0, 0);
    func_0013A0F0();
    *(volatile s64 *)0x12000000 = 4;
    *(volatile s64 *)0x120000E0 = 0;
}
