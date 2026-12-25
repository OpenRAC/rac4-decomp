#include "common.h"

typedef struct {
    u8 padding[0x1C];
    u8 *target;
} Entry;

extern Entry *D_00222990;

/* Clears the byte at +0xB2 of the state of a scene slot. */
void func_L01_00524548(s32 slot_index)
{
    D_00222990[slot_index].target[0xB2] = 0;
}
