#include "common.h"
void *func_L00_006F0C48();                          /* extern */

/* Returns the value stored for the key passed through to the lookup, or 0 when it has none. */
s32 func_L01_005864A0(void) {
    void *entry;

    entry = func_L00_006F0C48();
    if (entry != NULL) {
        return (*(s32 *)((u8 *)(entry) + 4));
    }
    return 0;
}
