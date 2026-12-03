#ifndef PAL_MENU_CONNECTION_H
#define PAL_MENU_CONNECTION_H

#include "menu_entry_array.h"
#include "pal/menu_session.h"

typedef struct PalConnectionRequest PalConnectionRequest;
typedef s64 (*PalRequestCallback)(PalConnectionRequest *, s32, u8 *, s32, void *, s32);

typedef struct {
    u8 pad00[0xC];
    s32 (*read)(PalConnectionRequest *, u8 *, s32);
} PalRequestMethods;

struct PalConnectionRequest {
    PalRequestMethods *methods;
    PalRequestCallback callback;
    u8 pad08[4];
    s32 f0C;
    u8 pad10[4];
    s32 flags;
    u8 pad18[0xC];
    PalConnectionRequest *next;
    u8 pad28[8];
    s64 f30;
};

typedef struct {
    u8 pad00[4];
    u8 *data;
} PalMenuTransferBuffer;

typedef struct PalMenuBufferHandle PalMenuBufferHandle;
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
    u8 pad24[0x14];
    void *(*f38)(u8 *source);
    s32 (*f3C)(void *record, u8 *destination);
    u8 pad40[0x0C];
    void *(*f4C)(s32 type);
    s64 (*f50)(void);
    u8 *f54;
    u8 pad58[4];
} PalMenuConnectionMethods;

typedef struct {
    s32 command;
    u32 available;
    u32 offset;
    u8 *buffer;
} PalConnectionBuffer;

struct PalMenuConnectionState {
    u8 pad00[0x8C];
    void *f8C;
    u8 pad90[4];
    u8 *f94;
    s32 f98;
    u8 pad9C[8];
    void *fA4;
    u8 padA8[4];
    void *fAC;
    s32 fB0;
    PalConnectionBuffer fB4;
    u8 padC4[0x34];
    PalMenuBufferHandle *fF8;
    PalMenuBufferHandle *fFC;
    u8 pad100[4];
    s32 f104;
    u8 pad108[0x0C];
    s32 f114;
    u32 f118;
    u32 f11C;
    s32 f120;
    u8 pad124[0x3C];
    void *f160;
    u8 pad164[0x18];
    MenuEntryArray *f17C;
    u8 pad180[4];
    u32 f184;
    u8 *f188;
    u8 pad18C[0xC];
};

struct PalMenuConnection {
    s32 type;
    s32 f04;
    PalMenuConnectionMethods *methods;
    PalConnectionRequest *f0C;
    PalConnectionRequest *f10;
    PalConnectionRequest *f14;
    s32 f18;
    s32 f1C;
    s32 (*f20)(PalMenuConnection *connection);
    u32 f24;
    u8 pad28[4];
    u32 f2C;
    s32 f30;
    u8 pad34[4];
    u32 f38;
    PalMenuTransferBuffer *pendingBuffer;
    s32 pendingBytes;
    s32 pendingOffset;
    u8 *f48;
    u32 f4C;
    u8 pad50[4];
    PalMenuConnectionState *state;
    void *f58;
    u32 f5C;
    u8 pad60[0x24];
    MenuResources *f84;
    u32 f88;
    u32 f8C;
    PalMenuPacketData f90;
    PalMenuSession *fB0;
    void *fB4;
    s32 fB8;
    void *fBC;
    u8 padC0[0x14];
    u32 fD4;
    u8 padD8[4];
    PalMenuPacketContext *fDC;
    u8 padE0[8];
    u64 fE8;
    MenuEntryArray *fF0;
    u8 padF4[8];
    u32 fFC;
    u64 f100;
    u32 f108;
    s32 f10C;
    s32 f110;
    s32 f114;
    u8 pad118[0x10];
    void *f128;
    u8 pad12C[4];
};

s32 func_L00_005011E0(PalMenuConnection *connection);
s32 func_L00_00506480(PalMenuConnection *connection, s32 type);
void func_L00_00528288(PalMenuConnection *connection);
s32 func_L00_00500EF8(PalMenuConnection *connection);
s32 func_L00_00500060(PalMenuConnection *connection, void *buffer, s32 length);
s32 func_L00_00516E90__pal(PalConnectionRequest *request, u8 *destination, s32 length);

PalMenuConnectionMethods *func_L00_00502550(void);
PalMenuConnectionMethods *func_L00_005088B8(void);

void func_L00_004F7710(PalConnectionRequest *request);
s32 func_L00_004F7770(PalConnectionRequest *request);
void func_L00_004F7790(PalConnectionRequest *request, PalRequestCallback callback);

#endif
