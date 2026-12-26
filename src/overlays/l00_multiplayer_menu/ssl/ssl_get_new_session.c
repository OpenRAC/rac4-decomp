/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004CB730). */
typedef struct SslContext {
    u8 pad0[0x1C];
    void *sessions;
    u8 pad20[0x38 - 0x20];
    unsigned long session_timeout;
} SslContext;

typedef struct SslSession {
    s32 ssl_version;
    u8 pad4[0x44 - 0x4];
    s32 session_id_length;
    u8 session_id[0x68 - 0x48];
    s32 sid_ctx_length;
    u8 sid_ctx[0xA0 - 0x6C];
    unsigned long timeout;
} SslSession;

typedef struct SslConnection {
    s32 version;
    u8 pad4[0x8C - 0x4];
    s32 sid_ctx_length;
    u8 sid_ctx[0xB0 - 0x90];
    SslSession *session;
    u8 padB4[0xDC - 0xB4];
    SslContext *ctx;
} SslConnection;

extern void *ssl_session_new(void);
extern unsigned long ssl_get_default_timeout(SslConnection *);
extern void ssl_session_free();
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern s32 crypto_random_get_method(void);
extern void crypto_random_bytes(s32, void *, s32);
extern s32 crypto_lock(s32, s32, char *, s32);
extern s32 lh_retrieve(void *, SslSession *);
extern void libc_memcpy(void *, void *, s32);
extern char str_ssl_sess_c[];

/* Creates a new SSL session for a connection, replacing its old one, and sets the timeout. When
   asked for a session ID it draws random IDs until one is not in the context's cache. Returns 1,
   or 0 on failure. */
s32 ssl_get_new_session(SslConnection *ssl, s32 wants_session_id)
{
    SslSession *session;
    unsigned long timeout;
    s32 x;
    s32 found;

    session = ssl_session_new();
    if (session == 0) {
        return 0;
    }
    timeout = ssl->ctx->session_timeout;
    if (timeout != 0) {
        session->timeout = timeout;
    } else {
        session->timeout = ssl_get_default_timeout(ssl);
    }
    if (ssl->session != 0) {
        ssl_session_free(ssl->session);
        ssl->session = 0;
    }
    if (wants_session_id != 0) {
                if (ssl->version == 2) {
            session->ssl_version = ssl->version;
            session->session_id_length = 0x10;
        } else if (ssl->version == 0x300) {
            session->ssl_version = ssl->version;
            session->session_id_length = 0x20;
        } else if (ssl->version == 0x301) {
            session->ssl_version = ssl->version;
            session->session_id_length = 0x20;
        } else {
            ERR_put_error(0x14, 0xB5, 0x103, 0, 0);
            ssl_session_free(session);
            return 0;
        }
        do {
            crypto_random_bytes(crypto_random_get_method(), session->session_id, session->session_id_length);
            crypto_lock(5, 0xC, str_ssl_sess_c, 0x87);
            found = lh_retrieve(ssl->ctx->sessions, session);
            crypto_lock(6, 0xC, str_ssl_sess_c, 0x8A);
        } while (found != 0);
    } else {
        session->session_id_length = 0;
    }
    libc_memcpy(session->sid_ctx, ssl->sid_ctx, ssl->sid_ctx_length);
    session->sid_ctx_length = ssl->sid_ctx_length;
    ssl->session = session;
    session->ssl_version = ssl->version;
    return 1;
}
