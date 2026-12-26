/* cflags: @ee29 @eeas -O2 -G8 */
/* C adapted from rac3 func_L39_004C6E08 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"



typedef struct {
    s32 ssl_version;
    u8 pad4[0x40];
    u32 session_id_length;
    u8 session_id[0x20];
    u8 pad68[0x24];
    s32 not_resumable;
} SslSession;

typedef struct {
    u8 pad0[0x64];
    u8 client_random[0x20];
} Ssl3State;

typedef struct {
    s32 length;
    u8 *data;
} MessageBuffer;

typedef struct {
    s32 version;
    u8 pad4[0x24];
    s32 new_session;
    u8 pad2C[0x4];
    s32 state;
    u8 pad34[0x8];
    MessageBuffer *init_buf;
    s32 init_num;
    s32 init_off;
    u8 pad48[0xC];
    Ssl3State *s3;
    u8 pad58[0x58];
    SslSession *session;
    u8 padB4[0x58];
    s32 client_version;
} SslConnection;

extern void *libc_memcpy(void *, const void *, unsigned int);

extern s32 ssl_get_new_session(SslConnection *, s32);

extern void ERR_put_error(s32, s32, s32, s32, s32);

typedef struct { u8 b[32]; } RandomBytes;
typedef struct {
    char _p0[0x38];
    s32 (*f38)(void *);
    s32 (*f3C)(void *, void *);
} SslMethod;
typedef struct {
    char _p0[0x44];
    s32 f44;
    u8 f48[0xAC - 0x48];
    s32 fAC;
} TB0_004C6E08;
typedef struct {
    char _p0[0x44];
    RandomBytes f44;
    char _p64[0x15C - 0x64];
    s32 f15C;
} T54_004C6E08;
typedef struct { s32 f0; u8 *f4; } T3C_004C6E08;
typedef struct {
    s32 f0;
    char _p4[4];
    SslMethod *f8;
    char _pC[0x3C - 0xC];
    T3C_004C6E08 *f3C;
    char _p40[0x54 - 0x40];
    T54_004C6E08 *f54;
    char _p58[4];
    s32 is_session_reused;
    char _p60[0xB0 - 0x60];
    s32 fB0;
    char _pB4[0x100 - 0xB4];
    s64 f100;
} S_004C6E08;
extern s32 ssl_get_sorted_ciphers(S_004C6E08 *);
extern s32 sk_find(s32, s32);
/* Reads the ServerHello, checks the version, stores the server random and session id, notes
   whether the session was resumed, and selects the cipher. Returns 1, or -1 after sending a
   fatal alert. */
s32 ssl3_get_server_hello(S_004C6E08 *ssl) {
    s32 ok;
    long message_len;
    u8 *cursor;
    u8 *message;
    u32 session_id_len;
    u32 cipher;
    u32 alert;

    message_len = ssl3_get_message(ssl, 0x1120, 0x1121, 2, 0x400, &ok);
    if (ok == 0) {
        return message_len;
    }
    cursor = ssl->f3C->f4;
    message = cursor;
    if (cursor[0] != (ssl->f0 >> 8) || cursor[1] != (ssl->f0 & 0xFF)) {
        ERR_put_error(20, 0x92, 0x10A, 0, 0);
        alert = 0x46;
        ssl->f0 = (ssl->f0 & 0xFF00) | cursor[1];
        goto fail;
    }
    cursor += 2;
    ssl->f54->f44 = *(RandomBytes *)cursor;
    cursor += 0x20;
    session_id_len = *cursor++;
    if (session_id_len > 0x20) {
        alert = 0x2F;
        ERR_put_error(20, 0x92, 0x451, 0, 0);
        goto fail;
    }
    if (session_id_len != 0 && session_id_len == ((TB0_004C6E08 *)ssl->fB0)->f44 && libc_memcmp(cursor, ((TB0_004C6E08 *)ssl->fB0)->f48, session_id_len) == 0) {
        ssl->is_session_reused = 1;
    } else {
        ssl->is_session_reused = 0;
        if (((TB0_004C6E08 *)ssl->fB0)->f44 != 0) {
            if (ssl_get_new_session((void *)ssl, 0) == 0) {
                alert = 0x50;
                goto fail;
            }
        }
        ((TB0_004C6E08 *)ssl->fB0)->f44 = session_id_len;
        libc_memcpy(((TB0_004C6E08 *)ssl->fB0)->f48, cursor, session_id_len);
    }
    cursor += session_id_len;
    cipher = ssl->f8->f38(cursor);
    if (cipher == 0) {
        alert = 0x2F;
        ERR_put_error(20, 0x92, 0xF8, 0, 0);
        goto fail;
    }
    cursor += ssl->f8->f3C(0, 0);
    if (sk_find(ssl_get_sorted_ciphers(ssl), cipher) < 0) {
        alert = 0x2F;
        ERR_put_error(20, 0x92, 0x105, 0, 0);
        goto fail;
    }
    if (ssl->is_session_reused != 0 && ((TB0_004C6E08 *)ssl->fB0)->fAC != cipher && (ssl->f100 & 8) == 0) {
        alert = 0x2F;
        ERR_put_error(20, 0x92, 0xC5, 0, 0);
        goto fail;
    }
    ssl->f54->f15C = cipher;
    cipher = *cursor++;
    if (cipher != 0) {
        alert = 0x2F;
        ERR_put_error(20, 0x92, 0x101, 0, 0);
        goto fail;
    }
    if (cursor != message + (s32)message_len) {
        ERR_put_error(20, 0x92, 0x73, 0, 0);
        return -1;
    }
    return 1;
fail:
    ssl3_send_alert(ssl, 2, alert);
    return -1;
}
