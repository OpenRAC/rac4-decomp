#ifndef RAC4_PAL_MENU_STATE_H
#define RAC4_PAL_MENU_STATE_H

#include "pal/menu_connection.h"

typedef struct {
    u8 pad00[4];
    s32 f4;
    u8 pad08[0x28];
    char *f30;
    void *f34;
    u8 pad38[0xC];
    u32 f44;
    s32 f48;
    u32 f4C;
    u8 pad50[4];
    s32 f54;
    u8 pad58[4];
    u8 *f5C;
    u8 pad60[0xD0];
} MenuStateBlock;

typedef struct {
    s32 f0;
    u8 pad04[0x44];
    char *f48;
    s32 f4C;
    MenuStateBlock *f50;
    u8 pad54[0x1C];
    PalMenuBufferHandle *f70;
    u8 pad74[8];
    PalMenuBufferHandle *f7C;
} MenuState;

#endif
