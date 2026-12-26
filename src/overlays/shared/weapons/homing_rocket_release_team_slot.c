#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 team_rockets[][6];
/* If the linked block has an index, copy it to +0x68 and clear its table entry. */
void homing_rocket_release_team_slot(u8 *object) {
    u8 *linked = *(u8 **)(object + 0xAC);
    if (*(s32 *)(linked + 0xB4) != -1) {
        object[0x68] = *(s32 *)(linked + 0xB4);
        team_rockets[*(s32 *)(linked + 0xB8)][*(s32 *)(linked + 0xB4)] = 0;
    }
}
