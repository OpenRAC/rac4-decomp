#include "common.h"

/* Calls the object's method at 0x3C when flag is nonzero, else the one at 0x5C; does nothing when the object is null. */
extern s32 D_00167F40_[];

/* Calls the method at 0x3C of the peer transport object when the third argument is nonzero and
   the one at 0x5C otherwise; does nothing without an object. */
void func_01EA5688(s32 arg0, s32 arg1, s32 flag) {
    u8 *transport = (u8 *)D_00167F40_[0];

    if (transport != NULL) {
        if (flag == 0) {
            (*(void (**)(void))(transport + 0x5C))();
        } else {
            (*(void (**)(void))(transport + 0x3C))();
        }
    }
}
