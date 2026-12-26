/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

/* OpenSSL ssl23_connect (s23_clnt.c) */

typedef struct Type1 Type1;
typedef s32 (*Type1Callback)(Type1 *connection, s32 event, s32 value);

typedef struct {
    u8 pad00[0x4C];
    s32 f4C;
    u8 pad50[0x2C];
    Type1Callback f7C;
} Type2;

struct Type1 {
    u8 pad00[4];
    s32 f04;
    u8 pad08[8];
    void *f10;
    u8 pad14[8];
    s32 f1C;
    u8 pad20[4];
    s32 f24;
    u8 pad28[4];
    s32 f2C;
    s32 f30;
    u8 pad34[8];
    void *f3C;
    s32 f40;
    u8 pad44[0x6C];
    void *fB0;
    u8 padB4[0xC];
    Type1Callback fC0;
    u8 padC4[0x18];
    Type2 *fDC;
    void *fE0;
};

extern void *crypto_random_get_method_pal(void);
extern s32 crypto_random_reseed_pal(void *object, s32 mode);
extern void err_clear_error_pal(void);
extern s32 *libc_errno_ptr(void);
extern s32 SSL_state(Type1 *connection);
extern s32 ssl_clear_and_restore_method(Type1 *connection);
extern s32 ssl23_get_server_hello(Type1 *connection);
extern void *buf_mem_new_pal(void);
extern s32 buf_mem_grow(void *buffer, s32 size);
extern s32 ssl3_setup_buffers(Type1 *connection);
extern s32 ssl3_init_finished_hashes_pal(Type1 *connection);
extern s32 ssl23_client_hello(Type1 *connection);
extern void ERR_put_error_pal(s32, s32, s32, const char *, s32);
extern s32 func_L00_00517148(void *request, s32 command, s32 option, void *value);

/* Run the connection handshake state machine until a step fails or completes, reporting state changes to the callback. */
s32 ssl23_connect(Type1 *connection)
{
    Type1Callback callback;
    s32 ret;
    s32 previous;
    s32 next;
    void *buffer;

    crypto_random_reseed_pal(crypto_random_get_method_pal(), 2);
    err_clear_error_pal();
    *libc_errno_ptr() = 0;
    callback = NULL;
    if (connection->fC0 != NULL) {
        callback = connection->fC0;
    } else if (connection->fDC->f7C != NULL) {
        callback = connection->fDC->f7C;
    }
    if (!(SSL_state(connection) & 0x3000) || (SSL_state(connection) & 0x4000)) {
        ssl_clear_and_restore_method(connection);
    }
    connection->f1C++;
    for (;;) {
        previous = connection->f30;
        switch (connection->f30) {
        case 0x4000:
        case 0x1000:
        case 0x5000:
        case 0x1003:
            if (connection->fB0 != NULL) {
                ERR_put_error_pal(0x14, 0x75, 0xDD, NULL, 0);
                ret = -1;
                goto done;
            }
            connection->f24 = 0;
            if (callback != NULL) {
                callback(connection, 0x10, 1);
            }
            connection->f04 = 0x1000;
            if (connection->f3C == NULL) {
                if ((buffer = buf_mem_new_pal()) == NULL) {
                    ret = -1;
                    goto done;
                }
                if (!buf_mem_grow(buffer, 0x800)) {
                    ret = -1;
                    goto done;
                }
                connection->f3C = buffer;
            }
            if (!ssl3_setup_buffers(connection)) {
                ret = -1;
                goto done;
            }
            if (!ssl3_init_finished_hashes_pal(connection)) {
                ret = -1;
                goto done;
            }
            connection->f30 = 0x1210;
            connection->fDC->f4C++;
            connection->f40 = 0;
            break;
        case 0x1210:
        case 0x1211:
            connection->f2C = 0;
            ret = ssl23_client_hello(connection);
            if (ret <= 0) {
                goto done;
            }
            connection->f30 = 0x1220;
            connection->f40 = 0;
            break;
        case 0x1220:
        case 0x1221:
            ret = ssl23_get_server_hello(connection);
            if (ret >= 0) {
                callback = NULL;
            }
            goto done;
        default:
            ERR_put_error_pal(0x14, 0x75, 0xFF, NULL, 0);
            ret = -1;
            goto done;
        }
        if (connection->fE0 != NULL) {
            func_L00_00517148(connection->f10, 0xB, 0, NULL);
        }
        if (callback != NULL && connection->f30 != previous) {
            next = connection->f30;
            connection->f30 = previous;
            callback(connection, 0x1001, 1);
            connection->f30 = next;
        }
    }
done:
    connection->f1C--;
    if (callback != NULL) {
        callback(connection, 0x1002, ret);
    }
    return ret;
}
