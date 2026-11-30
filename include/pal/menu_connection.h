#ifndef PAL_MENU_CONNECTION_H
#define PAL_MENU_CONNECTION_H

#include "pal/menu_session.h"

typedef struct PalConnectionRequest PalConnectionRequest;
struct PalConnectionRequest {
    u8 pad00[0x24];
    PalConnectionRequest *next;
};

typedef struct PalMenuConnection PalMenuConnection;
typedef struct PalMenuConnectionState PalMenuConnectionState;
typedef struct {
    u8 pad00[8];
    void (*f08)(PalMenuConnection *connection);
    u8 pad0C[4];
    s32 (*f10)(PalMenuConnection *connection);
    s32 (*f14)(void *object);
    u8 pad18[8];
    s32 (*f20)(PalMenuConnection *connection, void *buffer, s32 length);
    u8 pad24[0x18];
    s32 (*f3C)(void *record, u8 *destination);
    u8 pad40[0x0C];
    void *(*f4C)(s32 type);
    s32 (*f50)(void);
    u8 *f54;
    u8 pad58[4];
} PalMenuConnectionMethods;

struct PalMenuConnection {
    s32 type;
    u8 pad04[4];
    PalMenuConnectionMethods *methods;
    PalConnectionRequest *f0C;
    PalConnectionRequest *f10;
    PalConnectionRequest *f14;
    s32 f18;
    s32 f1C;
    u8 pad20[0x0C];
    u32 f2C;
    s32 f30;
    u8 pad34[0x20];
    PalMenuConnectionState *state;
    u8 pad58[0x58];
    PalMenuSession *fB0;
    u8 padB4[0x28];
    void *fDC;
};

s32 func_L00_005011E0(PalMenuConnection *connection);

PalMenuConnectionMethods *func_L00_00502550(void);
PalMenuConnectionMethods *func_L00_005088B8(void);

#endif
