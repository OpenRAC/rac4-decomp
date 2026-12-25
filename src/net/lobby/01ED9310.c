/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 f0; char _p4[0x14]; s32 f18; } Type1;
extern u8 D_001B7930[];
/* Returns whether the slot is in use and its kind is below 2. The range test can never reject a
   pointer, as it needs both bounds to fail. */
s32 func_01ED9310(Type1 *slot) {
    if (slot == NULL) {
        return 0;
    }
    if ((u8 *)slot < D_001B7930 && (u8 *)slot > D_001B7930 + 0x600) {
        return 0;
    }
    if (slot->f18 == 0) {
        return 0;
    }
    return slot->f0 < 2U;
}
