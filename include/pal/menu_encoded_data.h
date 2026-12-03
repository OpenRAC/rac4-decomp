#ifndef PAL_MENU_ENCODED_DATA_H
#define PAL_MENU_ENCODED_DATA_H

#include "common.h"

typedef struct {
    u32 length;
    s32 tag;
    u8 *data;
} PalMenuEncodedData;

void func_L00_005367F8(PalMenuEncodedData *object);

#endif
