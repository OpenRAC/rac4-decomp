#ifndef PAL_MENU_CONNECTION_H
#define PAL_MENU_CONNECTION_H

#include "menu_entry_array.h"
#include "pal/menu_session.h"

typedef struct PalConnectionRequest PalConnectionRequest;
struct PalConnectionRequest {
    u8 pad00[0x24];
    PalConnectionRequest *next;
};

typedef struct PalMenuConnection PalMenuConnection;
typedef struct PalMenuConnectionState PalMenuConnectionState;
typedef struct PalMenuPacketContext PalMenuPacketContext;
typedef struct MenuResources MenuResources;

typedef struct {
    u32 words[8];
} PalMenuPacketData;
typedef struct {
    s32 type;
    s32 (*f04)(PalMenuConnection *connection);
    void (*f08)(PalMenuConnection *connection);
    void (*f0C)(PalMenuConnection *connection);
    s32 (*f10)(PalMenuConnection *connection);
    s32 (*f14)(void *object);
    u8 pad18[8];
    s32 (*f20)(PalMenuConnection *connection, void *buffer, s32 length);
    u8 pad24[0x18];
    s32 (*f3C)(void *record, u8 *destination);
    u8 pad40[0x0C];
    void *(*f4C)(s32 type);
    s64 (*f50)(void);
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
    u8 pad20[4];
    u32 f24;
    u8 pad28[4];
    u32 f2C;
    s32 f30;
    u8 pad34[0x14];
    u8 *f48;
    u32 f4C;
    u8 pad50[4];
    PalMenuConnectionState *state;
    u8 pad58[0x2C];
    MenuResources *f84;
    u32 f88;
    u32 f8C;
    PalMenuPacketData f90;
    PalMenuSession *fB0;
    void *fB4;
    s32 fB8;
    void *fBC;
    u8 padC0[0x1C];
    PalMenuPacketContext *fDC;
    u8 padE0[8];
    u64 fE8;
    MenuEntryArray *fF0;
    u8 padF4[8];
    u32 fFC;
    u64 f100;
    u8 pad108[8];
    s32 f110;
    s32 f114;
    u8 pad118[0x10];
    void *f128;
    u8 pad12C[4];
};

s32 func_L00_005011E0(PalMenuConnection *connection);

PalMenuConnectionMethods *func_L00_00502550(void);
PalMenuConnectionMethods *func_L00_005088B8(void);

#endif
