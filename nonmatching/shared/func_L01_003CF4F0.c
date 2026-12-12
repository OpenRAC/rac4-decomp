/* Exact under try_func's masks (BYTES 0/144), held out of src/: it passes func_L00_005DB6B8 as a callback,
   whose level 01 copy is at 0x003CF580 (config/us/functions.tsv), but tools/audit_relocs.py cannot yet pair a
   shared function's address taken in another level (HI16/LO16) with that copy, so the relocation is unverified.
   Not part of the build. */
#include "common.h"

extern void func_L00_005B0038(void *, void *, s32);
extern s32 func_L01_00573D00(void);
extern s32 func_L01_00573DA0(void);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern void func_L00_005DB6B8(void);
extern s32 D_0021E948;
extern s32 D_222A9C;

/* Object handler: state 0 waits for a check then pushes state 1, state 1 queues the object callback. */
void func_L01_003CF4F0(u8 *object)
{
    switch (object[0x20]) {
    case 0:
        if (D_0021E948 == 0) {
            if (func_L01_00573DA0() != 0) {
                func_L01_00591BD8(object, 1, -1);
            }
            break;
        }
    case 1:
        func_L01_00573D00();
        func_L00_005B0038(&D_222A9C, (void *)func_L00_005DB6B8, (s32)object);
        break;
    }
}
