#include "common.h"

typedef struct {
    u8 bytes[16];
} Entry;

extern Entry D_003D8B60[];

/* Returns entry index of the table of 16-byte records at D_003D8B60, or NULL when the index is
   17 or more. */
void * func_0047D250(u32 index)
{
    if (index < 17) {
        return &D_003D8B60[index];
    }
    return NULL;
}
