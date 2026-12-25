/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* OpenRAC/rac3-decomp references: func_L39_004C2978, func_L39_004C29F0, func_L39_004C2D60. */
#include "pal/menu_connection.h"
#include "names/pal/levels.h"

extern s32 *func_L00_00526938(s32 *);
extern void func_L00_00526210(void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* Duplicates the RSA key and stores it in the slot in place of the old one. Returns 1, or 0
   after reporting an error. */
s32 ssl3_replace_temp_rsa(s32 **slot, s32 *source)
{
    s32 *copy = func_L00_00526938(source);

    if (copy == NULL) {
        ERR_put_error(0x14, 0xD7, 0x804, 0, 0);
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

extern s32 ssl_key_size(s32 *);
extern s32 rsa_size(s32 *);
extern s32 dh_size(s32 *);
extern s32 ssl3_replace_temp_dh(s32 *, s32);
extern MenuEntryArray *func_L00_00508528__pal(s32);

/* Handles SSLv3 context control commands: says whether a temporary RSA key is needed, installs
   temporary RSA and DH keys and their callbacks, and appends an extra chain certificate. Returns
   1 on success. */
s64 ssl3_ctx_ctrl(PalMenuCertificateContext *ctx, s32 command, s64 larg, void *parg)
{
    PalMenuCertificateState *certificate = ctx->certificate;
    s64 installed;

    switch (command) {
    case 1:
    case 13:
        if (certificate->temporaryRsa512 == NULL &&
            (certificate->rsaEncryptionKey == NULL || ssl_key_size(certificate->rsaEncryptionKey) > 64)) {
            return 1;
        }
        return 0;
    case 14:
        if (certificate->temporaryRsa1024 == NULL &&
            (certificate->rsaEncryptionKey == NULL || ssl_key_size(certificate->rsaEncryptionKey) > 128)) {
            return 1;
        }
        return 0;
    case 2:
    case 15:
        if (parg == NULL) {
            ERR_put_error(0x14, 0xD9, 0x23, 0, 0);
            return 0;
        }
        if (rsa_size(parg) * 8 <= 512) {
            if (!ssl3_replace_temp_rsa(&certificate->temporaryRsa512, parg)) {
                return 0;
            }
            if (certificate->temporaryRsa != NULL) {
                break;
            }
            if (ssl3_replace_temp_rsa(&certificate->temporaryRsa, parg)) {
                break;
            }
            return 0;
        }
        installed = ssl3_replace_temp_rsa(&certificate->temporaryRsa, parg);
        goto check_installation;
    case 16:
        if (parg == NULL) {
            ERR_put_error(0x14, 0xD9, 0x23, 0, 0);
            return 0;
        }
        if (ssl3_replace_temp_rsa(&certificate->temporaryRsa1024, parg)) {
            return 1;
        }
        return 0;
    case 4:
        certificate->temporaryRsaCallback = parg;
        break;
    case 3:
        if (parg == NULL) {
            ERR_put_error(0x14, 0xD9, 0x23, 0, 0);
            return 0;
        }
        if (dh_size(parg) * 8 <= 512) {
            if (!ssl3_replace_temp_dh(&certificate->temporaryDh512, (s32)parg)) {
                return 0;
            }
            if (certificate->temporaryDh != 0) {
                break;
            }
            if (ssl3_replace_temp_dh(&certificate->temporaryDh, (s32)parg)) {
                goto installed_key;
            }
            return 0;
        }
        installed = ssl3_replace_temp_dh(&certificate->temporaryDh, (s32)parg);
    check_installation:
        if (!installed) {
            return 0;
        }
    installed_key:
        return 1;
    case 5:
        certificate->temporaryDhCallback = parg;
        break;
    case 12:
        if (ctx->extraCertificates == NULL) {
            ctx->extraCertificates = func_L00_00508528__pal(0);
            if (ctx->extraCertificates == NULL) {
                return 0;
            }
        }
        func_L00_005081E0(ctx->extraCertificates, (s32)parg);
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

extern s64 SSL_ctrl(PalMenuConnection *, s32, s64, s32);
extern s32 ssl3_send_alert(PalMenuConnection *, s32, s32);
extern s32 ssl3_dispatch_alert(void *);
extern s32 ssl3_read_bytes(PalMenuConnection *, s32, void *, s32);

/* Sends the close_notify alert and waits for the peer's, honoring the quiet-shutdown settings.
   Returns 1 when the shutdown is complete, 0 while it is not, or a negative I/O result. */
s32 ssl3_shutdown(PalMenuConnection *ssl)
{
    s32 status;

    if ((SSL_ctrl(ssl, 0x20, 0, 0) & 0x20000) ||
        (ssl->f30 == 0x4000 && (SSL_ctrl(ssl, 0x20, 0, 0) & 0x40000))) {
        ssl->f2C = 3;
        return 1;
    }
    if (!(ssl->f2C & 1)) {
        ssl->f2C |= 1;
        status = ssl3_send_alert(ssl, 1, 0);
        if (status <= 0) {
            return status;
        }
    } else if (((PalMenuShutdownState *)ssl->state)->pendingAlert) {
        status = ssl3_dispatch_alert(ssl);
        if (status <= 0) {
            return status;
        }
    }
    if ((ssl->f2C & 1) && (SSL_ctrl(ssl, 0x20, 0, 0) & 0x40000)) {
        return 1;
    }
    if (!(ssl->f2C & 2)) {
        status = ssl3_read_bytes(ssl, 0, NULL, 0);
        if (status <= 0) {
            return status;
        }
    }
    if (ssl->f2C == 3 && !((PalMenuShutdownState *)ssl->state)->pendingAlert) {
        return 1;
    }
    return 0;
}
