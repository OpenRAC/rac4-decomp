#include "common.h"

extern u8 D_003C3250[];

/* Returns the address of the 36-byte record with the given index in the table at D_003C3250. */
s32 func_L01_006C1020(s32 index) {
    return (s32)(D_003C3250 + 36 * index);
}
