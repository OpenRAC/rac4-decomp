#ifndef PAL_MULTIPLAYER_CONFIRMATION_H
#define PAL_MULTIPLAYER_CONFIRMATION_H

#include "common.h"

typedef struct PalConfirmationPanel PalConfirmationPanel;

typedef struct {
    u8 pad00[0x144];
    s32 (*status)(PalConfirmationPanel *);
} PalConfirmationMethods;

struct PalConfirmationPanel {
    u8 pad00[0x58];
    const PalConfirmationMethods *methods;
    u8 pad5C[0x4C];
    u8 visible;
};

typedef struct {
    u8 pad00[0x108];
    PalConfirmationPanel *panel;
    u8 pad10C[0xC];
    s32 pending_state;
} PalConfirmationContext;

s32 func_L00_00713698(s32 send_request);

#endif
