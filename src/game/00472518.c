#include "common.h"

extern s32 func_00453EF0(s32, s32, void *);
extern s32 D_221478;

/* Return the entry at index `index` of the table (offset 0x80 per entry) passed through func_00453EF0, or 0 when index is -1. */
s32 func_00472518(s32 a, s32 index, void *result) {
    if (index == -1) {
        return 0;
    }
    return func_00453EF0(D_221478 + (index << 7), a, result);
}
