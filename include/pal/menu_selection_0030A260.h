#ifndef PAL_MENU_SELECTION_0030A260_H
#define PAL_MENU_SELECTION_0030A260_H

#include "common.h"

typedef struct {
    s32 phase;
    s32 selected;
    s32 first;
    s32 second;
} PalResidentOptionState;

typedef void (*PalResidentOptionAction)(s32 direction);

typedef struct {
    u8 enabled;
    u8 pad01[3];
    s32 first;
    s32 second;
    s32 third;
    PalResidentOptionAction action;
} PalResidentOption;

extern PalResidentOption D_L00_004CA688[];
extern PalResidentOptionState D_L00_00310060[];
extern s32 D_L00_00221890;

static inline PalResidentOptionState *pal_resident_option_state(s32 context) {
    return (PalResidentOptionState *)((u32)D_L00_00310060 + (u32)context * sizeof(PalResidentOptionState));
}

#endif
