/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

typedef struct SslConnection SslConnection;
typedef struct SslContext SslContext;
typedef struct SslCert SslCert;
typedef struct Type4 Type4;
typedef struct Ssl3State Ssl3State;
typedef struct Type6 Type6;
typedef struct CertKey CertKey;

struct CertKey {
    s32 certificate;
    s32 private_key;
};

struct SslCert {
    u8 pad[4];
    CertKey *key;
};

struct Ssl3State {
    u8 pad[0x16C];
    s32 cert_request;
};

struct SslContext {
    u8 pad[0xDC];
    s32 (*client_cert_callback)(SslConnection *, Type4 **, Type4 **);
};

struct SslConnection {
    s32 version;
    u8 pad04[0x14];
    s32 rwstate;
    u8 pad1C[0x14];
    s32 state;
    u8 pad34[0xC];
    s32 init_num;
    s32 init_off;
    u8 pad48[0xC];
    Ssl3State *s3;
    u8 pad58[0x2C];
    SslCert *cert;
    u8 pad88[0x54];
    SslContext *ctx;
};

extern s32 ssl_use_certificate(SslConnection *, Type4 *);
extern s32 ssl_use_private_key(SslConnection *, Type4 *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void ssl_dispatch_cert_free(void *);
extern void ssl_dispatch_key_free(void *);
extern s32 ssl3_send_alert(SslConnection *, s32, s32);
extern unsigned long ssl3_output_cert_chain(SslConnection *, void *);
extern s32 ssl3_do_write(SslConnection *, s32);

// Advances connection states 0x1170..0x1173 and installs the two objects the packet-context callback returns.
s32 ssl3_send_client_certificate(SslConnection *arg0)
{
    Type4 *first = NULL;
    Type4 *second = NULL;
    s32 state = arg0->state;
    s32 result;
    SslCert *res;

    if (state == 0x1170) {
        res = arg0->cert;
        if (res == NULL || res->key->certificate == 0 || res->key->private_key == 0) {
            arg0->state = 0x1171;
            state = 0x1171;
        } else {
            arg0->state = 0x1172;
            state = 0x1172;
        }
    }

    if (state == 0x1171) {
        result = 0;
        if (arg0->ctx->client_cert_callback != NULL) {
            result = arg0->ctx->client_cert_callback(arg0, &first, &second);
        }
        if (result < 0) {
            arg0->rwstate = 4;
            return -1;
        }
        arg0->rwstate = 1;
        if (result == 1 && second != NULL && first != NULL) {
            arg0->state = state;
            if (!ssl_use_certificate(arg0, first) || !ssl_use_private_key(arg0, second)) {
                result = 0;
            }
        } else if (result == 1) {
            result = 0;
            ERR_put_error(0x14, 0x98, 0x6A, 0, 0);
        }
        if (first != NULL) {
            ssl_dispatch_cert_free(first);
        }
        if (second != NULL) {
            ssl_dispatch_key_free(second);
        }
        if (result == 0) {
            if (arg0->version == 0x300) {
                arg0->s3->cert_request = 0;
                ssl3_send_alert(arg0, 1, 0x29);
                return 1;
            }
            arg0->s3->cert_request = 2;
        }
        arg0->state = 0x1172;
        state = 0x1172;
    }

    if (state == 0x1172) {
        arg0->state = 0x1173;
        arg0->init_num = ssl3_output_cert_chain(arg0, arg0->s3->cert_request == 2 ? NULL : (void *)arg0->cert->key->certificate);
        arg0->init_off = 0;
    }

    return ssl3_do_write(arg0, 0x16);
}
