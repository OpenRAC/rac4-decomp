#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 pad_rumble_slot_table[];

// Clear the fields in eight groups of eight entries.
void rumble_clear_all(void) {
    s32 outer = 0;
    do {
        u8 *ptr = pad_rumble_slot_table + (outer << 7);
        s32 inner = 7;
        do {
            ptr[0] = 0;
            inner--;
            ptr[1] = 0;
            *(u16 *)(ptr + 0xA) = 0;
            *(u16 *)(ptr + 0xC) = 0;
            ptr[0xE] = 0;
            ptr += 0x10;
        } while (inner >= 0);
        outer++;
    } while (outer < 8);
}
