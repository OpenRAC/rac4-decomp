/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* OpenRAC/rac3-decomp references: func_L39_004C2978, func_L39_004C29F0, func_L39_004C2D60. */
#include "menu_entry_array.h"
#include "common.h"

typedef struct PalMenuSession PalMenuSession;
struct PalMenuSession {
    u8 pad[0x8C];
    s32 f8C;
    u8 pad90[8];
    s32 f98;
    u64 fA0;
    void *fA8;
    u8 padAC[0x10];
    s32 fBC;
    u8 padC0[4];
    PalMenuSession *fC4;
    PalMenuSession *fC8;
    u8 padCC[4];
};

struct HashTable;
typedef struct PalMenuSessionOwner PalMenuSessionOwner;

struct PalMenuSessionOwner {
    u8 pad00[0x1C];
    struct HashTable *f1C;
    u8 pad20[8];
    PalMenuSession *f28;
    PalMenuSession *f2C;
    u8 pad30[0x14];
    void (*f44)(PalMenuSessionOwner *, PalMenuSession *);
};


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

s32 func_L00_00505F80(PalMenuConnection *connection, s32 type);
void func_L00_00527D88(PalMenuConnection *connection);
s32 func_L00_004FFB60(PalMenuConnection *connection, void *buffer, s32 length);


void func_L00_004F7200(PalConnectionRequest *request);

extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);

typedef struct {
    u8 pad00[0x20];
    s32 *temporaryRsa;
    s32 *temporaryRsa512;
    s32 *temporaryRsa1024;
    s32 temporaryDh;
    s32 temporaryDh512;
    u8 pad34[4];
    void *temporaryRsaCallback;
    void *temporaryDhCallback;
    u8 pad40[4];
    s32 *rsaEncryptionKey;
} PalMenuCertificateState;

typedef struct {
    u8 pad00[0xA0];
    PalMenuCertificateState *certificate;
    u8 padA4[0x6C];
    MenuEntryArray *extraCertificates;
} PalMenuCertificateContext;

extern s32 func_L00_00507D70(s32 *);
extern s32 func_L00_005263A8(s32 *);
extern s32 func_L00_005190D8(s32 *);
extern s32 func_L00_004FE6F0(s32 *, s32);
extern MenuEntryArray *func_L00_00508028(s32);

s64 func_L00_004FE7F0(PalMenuCertificateContext *context, s32 command, s64 value, void *argument)
{
    PalMenuCertificateState *certificate = context->certificate;
    s64 installed;

    switch (command) {
    case 1:
    case 13:
        if (certificate->temporaryRsa512 == NULL &&
            (certificate->rsaEncryptionKey == NULL || func_L00_00507D70(certificate->rsaEncryptionKey) > 64)) {
            return 1;
        }
        return 0;
    case 14:
        if (certificate->temporaryRsa1024 == NULL &&
            (certificate->rsaEncryptionKey == NULL || func_L00_00507D70(certificate->rsaEncryptionKey) > 128)) {
            return 1;
        }
        return 0;
    case 2:
    case 15:
        if (argument == NULL) {
            func_L00_004F84C8(0x14, 0xD9, 0x23, 0, 0);
            return 0;
        }
        if (func_L00_005263A8(argument) * 8 <= 512) {
            if (!func_L00_004FE778(&certificate->temporaryRsa512, argument)) {
                return 0;
            }
            if (certificate->temporaryRsa != NULL) {
                break;
            }
            if (func_L00_004FE778(&certificate->temporaryRsa, argument)) {
                break;
            }
            return 0;
        }
        installed = func_L00_004FE778(&certificate->temporaryRsa, argument);
        goto check_installation;
    case 16:
        if (argument == NULL) {
            func_L00_004F84C8(0x14, 0xD9, 0x23, 0, 0);
            return 0;
        }
        if (func_L00_004FE778(&certificate->temporaryRsa1024, argument)) {
            return 1;
        }
        return 0;
    case 4:
        certificate->temporaryRsaCallback = argument;
        break;
    case 3:
        if (argument == NULL) {
            func_L00_004F84C8(0x14, 0xD9, 0x23, 0, 0);
            return 0;
        }
        if (func_L00_005190D8(argument) * 8 <= 512) {
            if (!func_L00_004FE6F0(&certificate->temporaryDh512, (s32)argument)) {
                return 0;
            }
            if (certificate->temporaryDh != 0) {
                break;
            }
            if (func_L00_004FE6F0(&certificate->temporaryDh, (s32)argument)) {
                goto installed_key;
            }
            return 0;
        }
        installed = func_L00_004FE6F0(&certificate->temporaryDh, (s32)argument);
    check_installation:
        if (!installed) {
            return 0;
        }
    installed_key:
        return 1;
    case 5:
        certificate->temporaryDhCallback = argument;
        break;
    case 12:
        if (context->extraCertificates == NULL) {
            context->extraCertificates = func_L00_00508028(0);
            if (context->extraCertificates == NULL) {
                return 0;
            }
        }
        func_L00_005081E0(context->extraCertificates, (s32)argument);
        break;
    default:
        return 0;
    }
    return 1;
}

typedef struct {
    u8 pad00[0x10C];
    s32 pendingAlert;
} PalMenuShutdownState;

extern s64 func_L00_004FFC28(PalMenuConnection *, s32, s64, s32);
extern s32 func_L00_00505D50(PalMenuConnection *, s32, s32);
extern s32 func_L00_00505E00(void *);
extern s32 func_L00_00505478(PalMenuConnection *, s32, void *, s32);

s32 func_L00_004FEB60(PalMenuConnection *connection)
{
    s32 status;

    if ((func_L00_004FFC28(connection, 0x20, 0, 0) & 0x20000) ||
        (connection->f30 == 0x4000 && (func_L00_004FFC28(connection, 0x20, 0, 0) & 0x40000))) {
        connection->f2C = 3;
        return 1;
    }
    if (!(connection->f2C & 1)) {
        connection->f2C |= 1;
        status = func_L00_00505D50(connection, 1, 0);
        if (status <= 0) {
            return status;
        }
    } else if (((PalMenuShutdownState *)connection->state)->pendingAlert) {
        status = func_L00_00505E00(connection);
        if (status <= 0) {
            return status;
        }
    }
    if ((connection->f2C & 1) && (func_L00_004FFC28(connection, 0x20, 0, 0) & 0x40000)) {
        return 1;
    }
    if (!(connection->f2C & 2)) {
        status = func_L00_00505478(connection, 0, NULL, 0);
        if (status <= 0) {
            return status;
        }
    }
    if (connection->f2C == 3 && !((PalMenuShutdownState *)connection->state)->pendingAlert) {
        return 1;
    }
    return 0;
}
