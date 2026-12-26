#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern s32 rocket_slots[][6];
/* If the linked block has an index, copy it to +0x68 and clear its table entry. */
void homing_rocket_slot_free(u8 *object) {
    u8 *linked = *(u8 **)(object + 0xAC);
    if (*(s32 *)(linked + 164) != -1) {
        object[0x68] = *(s32 *)(linked + 164);
        rocket_slots[*(s32 *)(linked + 168)][*(s32 *)(linked + 164)] = 0;
    }
}
