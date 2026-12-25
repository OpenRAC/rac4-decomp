/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

extern const char D_L00_004ACBA0[], D_L00_004ACBA8[], D_L00_004ACBB0[], D_L00_004ACBB8[];

// Returns the label for the current state.
const char *func_L00_00500F58(const s32 *state) {
    s32 status = *state;

    if (status == 0x301) {
        return D_L00_004ACBA0;
    }
    if (status == 0x300) {
        return D_L00_004ACBA8;
    }
    if (status == 2) {
        return D_L00_004ACBB0;
    }
    return D_L00_004ACBB8;
}
