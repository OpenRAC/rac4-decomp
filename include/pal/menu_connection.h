#ifndef PAL_MENU_CONNECTION_H
#define PAL_MENU_CONNECTION_H

#include "pal/menu_session.h"

typedef struct PalMenuRequest PalMenuRequest;

typedef struct {
    u8 pad00[0x10];
    PalMenuRequest *f10;
    PalMenuRequest *f14;
    u8 pad18[0x14];
    u32 f2C;
    s32 f30;
    u8 pad34[0x7C];
    PalMenuSession *fB0;
    u8 padB4[0x28];
    void *fDC;
} PalMenuConnection;

s32 func_L00_005011E0(PalMenuConnection *connection);

#endif
