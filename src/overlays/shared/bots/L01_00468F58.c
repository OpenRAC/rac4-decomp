#include "common.h"
void func_L01_00468FB0(void *, s16);             /* extern */
s16 func_L01_004690D8();                            /* extern */

/* Clears the byte at vars+0x504, chooses an attack if none is pending, and starts it. */
void func_L01_00468F58(void *moby) {
    void *vars;

    vars = (*(void **)((u8 *)(moby) + 0xAC));
    (*(s8 *)((u8 *)(vars) + 0x504)) = 0;
    if ((*(s16 *)((u8 *)(vars) + 0x4FE)) == -1) {
        (*(s16 *)((u8 *)(vars) + 0x4FE)) = func_L01_004690D8();
    }
    func_L01_00468FB0(moby, (*(s16 *)((u8 *)(vars) + 0x4FE)));
}
