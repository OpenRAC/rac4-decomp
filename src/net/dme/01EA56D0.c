#include "common.h"

// Call the virtual method at +0x3C of the object in D_00167F40_[0], when set.
extern s32 D_00167F40_[];

/* Calls the method at 0x3C of the peer transport object, when there is one. */
void func_01EA56D0(void) {
    u8 *transport = (u8 *)D_00167F40_[0];

    if (transport != NULL) {
        (*(void (**)(void))(transport + 0x3C))();
    }
}
