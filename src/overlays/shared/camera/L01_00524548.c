#include "common.h"
#include "names/level_01.h"

typedef struct {
    u8 padding[0x1C];
    u8 *target;
} Entry;

extern Entry *level_camera_records;

/* Clears the byte at +0xB2 of the state of a scene slot. */
void func_L01_00524548(s32 slot_index)
{
    level_camera_records[slot_index].target[0xB2] = 0;
}
