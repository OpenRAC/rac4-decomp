#ifndef RAC4_PAL_MENU_RECORD_MASK_H
#define RAC4_PAL_MENU_RECORD_MASK_H

#include "common.h"

typedef enum MenuRecordBank {
    MENU_RECORD_BANK_FIRST,
    MENU_RECORD_BANK_SECOND
} MenuRecordBank;

extern u8 D_L00_0049E540[];
extern u8 D_L00_004A8238[];

static inline u8 menu_record_mask_byte(MenuRecordBank bank, s32 index)
{
    if (bank == MENU_RECORD_BANK_SECOND) {
        return D_L00_004A8238[index];
    }
    return D_L00_0049E540[index];
}

#endif
