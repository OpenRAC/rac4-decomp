#include "common.h"

typedef struct {
    s32 value;
    u8 pad04[0xC];
} OptionValue;

typedef struct {
    u8 pad00[0x18];
    OptionValue values[9];
    u8 enabled;
    u8 padA9[0xB];
    u8 flag;
} Options;

typedef struct {
    s32 values[9][8];
    u8 enabled[8];
    u8 flags[8];
    s32 indices[4];
} SlotOptions;

extern Options D_00171DB8;
extern SlotOptions D_001DFB30;

/* Copies nine setting words and two setting bytes into each of the eight slots of D_001DFB30,
   then sets its four trailing words to -1. */
void func_0045D380(void)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        D_001DFB30.values[0][i] = D_00171DB8.values[0].value;
        D_001DFB30.values[1][i] = D_00171DB8.values[1].value;
        D_001DFB30.values[2][i] = D_00171DB8.values[2].value;
        D_001DFB30.values[3][i] = D_00171DB8.values[3].value;
        D_001DFB30.values[4][i] = D_00171DB8.values[4].value;
        D_001DFB30.values[5][i] = D_00171DB8.values[5].value;
        D_001DFB30.values[6][i] = D_00171DB8.values[6].value;
        D_001DFB30.values[7][i] = D_00171DB8.values[7].value;
        D_001DFB30.values[8][i] = D_00171DB8.values[8].value;
        D_001DFB30.enabled[i] = D_00171DB8.enabled;
        D_001DFB30.flags[i] = D_00171DB8.flag;
    }
    D_001DFB30.indices[0] = -1;
    D_001DFB30.indices[1] = -1;
    D_001DFB30.indices[2] = -1;
    D_001DFB30.indices[3] = -1;
}
