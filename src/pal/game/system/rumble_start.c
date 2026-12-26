#include "common.h"
#include "pal/record_003D6498.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

s32 rumble_start(PalRecord003D6498 *src, u8 *state)
{
    s32 index = 0;
    s32 count;
    s32 i;
    s32 j;

    if (state) {
        if (state[0x558] == 0xFF)
            return 0;
        index = state[0x54C] * 4 + state[0x558];
    }

    for (count = 0; count < 8 && src[count].f0 != 0xFF; count++) {
    }

    for (i = 0, j = 0; j < 8 && i < count; j++) {
        if (rumble_slots[index][j].f0 == 0)
            i++;
    }
    if (i != count)
        return -1;

    for (i = 0; i < count; i++) {
        for (j = 0; j < 8 && rumble_slots[index][j].f0 != 0; j++) {
        }
        if (j < 8) {
            rumble_slots[index][j].f0 = src[i].f0;
            rumble_slots[index][j].f1 = src[i].f1;
            rumble_slots[index][j].f2 = src[i].f2;
            rumble_slots[index][j].f3 = src[i].f3;
            rumble_slots[index][j].f4 = src[i].f4;
            rumble_slots[index][j].f6 = src[i].f6;
            rumble_slots[index][j].f8 = src[i].f8;
            rumble_slots[index][j].fA = src[i].fA;
            rumble_slots[index][j].fC = src[i].fC;
            rumble_slots[index][j].fE = src[i].fE - src[i].fF;
            rumble_slots[index][j].fF = src[i].fF;
            if ((s16)rumble_slots[index][j].fA + (s16)rumble_slots[index][j].fC == 0)
                rumble_slots[index][j].fA++;
        }
    }
    return j;
}
