/* Call the resident helper with fixed 1, 0 and forwarded argument. */
#include "common.h"

s32 func_00626D50(s32, s32, s32);

/* Calls func_00626D50(1, 0, moby); the scoped rifle does this on weapon message 4. */
void func_L01_00413928(s32 moby) {
    func_00626D50(1, 0, moby);
}
