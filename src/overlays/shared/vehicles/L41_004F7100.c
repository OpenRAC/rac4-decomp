#include "common.h"

extern u8 *func_L00_006F0C48(void);

/* Returns the word at +4 of the current vehicle record, or 0 when there is none. */
s32 func_L41_004F7100(void) {
    u8 *vehicle;

    vehicle = func_L00_006F0C48();
    if (vehicle != NULL) {
        return *(s32 *)(vehicle + 4);
    }
    return 0;
}
