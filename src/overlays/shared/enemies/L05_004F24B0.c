#include "common.h"

extern s32 func_004F2518(void);
extern void func_L00_005B0038(void *, void *, s32);
extern s32 func_L00_005FC990(void *);
extern s64 func_L05_004F32E0(u8 *object);
extern void func_L05_004F3320();
extern s32 D_22289C;

/* Run 004F2518, then unless 004F32E0 says so, set state 2 on the object at arg0+0xAC, call 005FC990 and queue 004F3320. */
void func_L05_004F24B0(u8 *arg0) {
    u8 *s1 = *(u8 **)(arg0 + 0xAC);

    func_004F2518();
    if (func_L05_004F32E0(arg0) == 0) {
        s1[0x85] = 2;
        func_L00_005FC990(arg0);
        func_L00_005B0038(&D_22289C, func_L05_004F3320, (s32)arg0);
    }
}
