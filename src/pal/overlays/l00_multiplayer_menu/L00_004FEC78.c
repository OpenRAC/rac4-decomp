/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* OpenRAC/rac3-decomp references: func_L39_004C2978, func_L39_004C29F0, func_L39_004C2D60. */
#include "pal/menu_connection.h"

extern s32 *func_L00_00526938(s32 *);
extern void func_L00_00526210(void *);
extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);

s32 func_L00_004FEC78(s32 **slot, s32 *source)
{
    s32 *copy = func_L00_00526938(source);

    if (copy == NULL) {
        func_L00_004F84C8(0x14, 0xD7, 0x804, 0, 0);
        return 0;
    }
    if (*slot != NULL) {
        func_L00_00526210(*slot);
    }
    *slot = copy;
    return 1;
}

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
extern MenuEntryArray *func_L00_00508528__pal(s32);

s64 func_L00_004FECF0(PalMenuCertificateContext *context, s32 command, s64 value, void *argument)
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
            if (!func_L00_004FEC78(&certificate->temporaryRsa512, argument)) {
                return 0;
            }
            if (certificate->temporaryRsa != NULL) {
                break;
            }
            if (func_L00_004FEC78(&certificate->temporaryRsa, argument)) {
                break;
            }
            return 0;
        }
        installed = func_L00_004FEC78(&certificate->temporaryRsa, argument);
        goto check_installation;
    case 16:
        if (argument == NULL) {
            func_L00_004F84C8(0x14, 0xD9, 0x23, 0, 0);
            return 0;
        }
        if (func_L00_004FEC78(&certificate->temporaryRsa1024, argument)) {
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
            context->extraCertificates = func_L00_00508528__pal(0);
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
extern s32 func_L00_00506250(PalMenuConnection *, s32, s32);
extern s32 func_L00_00505E00(void *);
extern s32 func_L00_00505978(PalMenuConnection *, s32, void *, s32);

s32 func_L00_004FF060(PalMenuConnection *connection)
{
    s32 status;

    if ((func_L00_004FFC28(connection, 0x20, 0, 0) & 0x20000) ||
        (connection->f30 == 0x4000 && (func_L00_004FFC28(connection, 0x20, 0, 0) & 0x40000))) {
        connection->f2C = 3;
        return 1;
    }
    if (!(connection->f2C & 1)) {
        connection->f2C |= 1;
        status = func_L00_00506250(connection, 1, 0);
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
        status = func_L00_00505978(connection, 0, NULL, 0);
        if (status <= 0) {
            return status;
        }
    }
    if (connection->f2C == 3 && !((PalMenuShutdownState *)connection->state)->pendingAlert) {
        return 1;
    }
    return 0;
}
