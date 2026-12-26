#include "common.h"
#include "names/level_15.h"
#include "names/levels.h"

extern s32 spark_pool_used_bits[];

/* Frees a slot of the 256-entry particle pool by clearing its used bit. */
void spark_pool_free(s32 slot_index) {
    s32 *temp_a1;

    temp_a1 = (void *)(((slot_index >> 5) * 4) + (u8 *)spark_pool_used_bits);
    *temp_a1 &= ~(1 << (slot_index & 0x1F));
}
