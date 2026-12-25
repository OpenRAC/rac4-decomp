#include "common.h"
extern char D_003C56C0[];
/* Returns the word of the 20-entry table at D_003C56C0 for the index modulo 20. */
s32 func_L01_006C1130(s32 level) {
    return (*(s32 *)((u8 *)(((s32)D_003C56C0 + ((level % 20) * 4))) + 0));
}
