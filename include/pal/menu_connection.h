#ifndef PAL_MENU_CONNECTION_H
#define PAL_MENU_CONNECTION_H

#include "pal/menu_session.h"

typedef struct PalConnectionRequest PalConnectionRequest;
struct PalConnectionRequest {
    u8 pad00[0x24];
    PalConnectionRequest *next;
};

typedef struct PalMenuConnection PalMenuConnection;
typedef struct {
    u8 pad00[0x10];
    s32 (*f10)(PalMenuConnection *connection);
    u8 pad14[0x0C];
    s32 (*f20)(PalMenuConnection *connection, void *buffer, s32 length);
} PalMenuConnectionMethods;

struct PalMenuConnection {
    u8 pad00[8];
    PalMenuConnectionMethods *methods;
    PalConnectionRequest *f0C;
    PalConnectionRequest *f10;
    PalConnectionRequest *f14;
    s32 f18;
    u8 pad1C[0x10];
    u32 f2C;
    s32 f30;
    u8 pad34[0x7C];
    PalMenuSession *fB0;
    u8 padB4[0x28];
    void *fDC;
};

s32 func_L00_005011E0(PalMenuConnection *connection);

#endif
