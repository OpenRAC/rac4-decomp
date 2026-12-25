#include "common.h"
s32 func_L06_004C7378();                        /* extern */
s32 func_L06_004C7958(void *);                  /* extern */
s32 func_L06_004C7AD0(void *);                      /* extern */
s32 func_L06_004C7D28(void *);                  /* extern */

/* Runs the setup in state 0, then the per-frame hit handling, and finishes the target when it
   reports done. */
void func_L06_004C7320(void *moby) {
    if ((*(u8 *)((u8 *)(moby) + 0x20)) == 0) {
        func_L06_004C7378();
    }
    func_L06_004C7958(moby);
    if (func_L06_004C7AD0(moby) != 0) {
        func_L06_004C7D28(moby);
    }
}
