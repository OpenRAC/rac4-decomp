#include "common.h"

typedef struct {
    s32 f0;
    s32 *slots;
} Table;

/* Fills one of the eight slots when it is still empty; returns 1 when it did. */
s32 func_L00_00698E60(Table *table, u32 index, s32 value) {
    if (index < 8) {
        s32 *slot = &table->slots[index];
        if (*slot == 0) {
            *slot = value;
            return 1;
        }
    }
    return 0;
}
