/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct Type1 Type1;
typedef void (*Type1Callback)(Type1 *connection, s32 event, s32 value, s32 argument);

typedef struct {
    u8 pad00[4];
    u8 *f04;
} Type2;

typedef struct {
    u8 pad00[0x80];
    Type1Callback f80;
    s32 f84;
} Type3;

struct Type1 {
    u8 pad00[0x30];
    s32 f30;
    u8 pad34[8];
    Type2 *f3C;
    s32 f40;
    s32 f44;
    u8 pad48[0xC];
    u8 *f54;
    u8 pad58[0x6C];
    Type1Callback fC4;
    s32 fC8;
    u8 padCC[0x10];
    Type3 *fDC;
    u8 padE0[0x20];
    u64 f100;
    u8 pad108[4];
    s32 f10C;
};

extern void *crypto_random_get_method(void);
extern s32 crypto_random_bytes(void *object, s32 bufferAddress, s32 length);
extern s32 func_L00_004FFF68(Type1 *connection);
extern s32 ssl_encode_cipher_list(Type1 *connection, void *records, u8 *destination);
extern void *libc_memset(void *dest, s32 value, u32 size);
extern void *libc_memcpy(void *dest, const void *source, u32 size);
extern void ssl3_update_finished_digests(Type1 *connection, const u8 *buffer, u32 length);
extern s32 ssl23_write_bytes(Type1 *connection);
extern s32 ERR_put_error(s32 lib, s32 func, s32 reason, s32 file, s32 line);

/* Builds the version-negotiating client hello, offering TLS 1.0, SSLv3 or SSLv2 as the options
   allow, then writes it. Returns the write result or -1. */
s32 ssl23_client_hello(Type1 *connection)
{
    Type1Callback callback;
    s32 argument;
    u8 *record;
    u8 *d;
    u8 *p;
    s32 i;
    s32 length;

    argument = 0;
    callback = NULL;
    if (connection->fC4 != NULL) {
        callback = connection->fC4;
        argument = connection->fC8;
    } else if (connection->fDC->f80 != NULL) {
        callback = connection->fDC->f80;
        argument = connection->fDC->f84;
    }

    record = connection->f3C->f04;
    if (connection->f30 == 0x1210) {
        p = connection->f54 + 0x64;
        crypto_random_bytes(crypto_random_get_method(), (s32)p, 0x20);

        d = &record[2];
        p = d + 9;

        *(d++) = 1;
        if (!(connection->f100 & 0x4000000)) {
            *(d++) = 3;
            *(d++) = 1;
            connection->f10C = 0x301;
        } else if (!(connection->f100 & 0x2000000)) {
            *(d++) = 3;
            *(d++) = 0;
            connection->f10C = 0x300;
        } else if (!(connection->f100 & 0x1000000)) {
            *(d++) = 0;
            *(d++) = 2;
            connection->f10C = 2;
        } else {
            if (callback != NULL) {
                callback(connection, 0x4008, 0, argument);
            }
            ERR_put_error(0x14, 0x74, 0xBF, 0, 0);
            return -1;
        }

        i = ssl_encode_cipher_list(connection, (void *)func_L00_004FFF68(connection), p);
        if (i == 0) {
            if (callback != NULL) {
                callback(connection, 0x4004, 1, argument);
            }
            ERR_put_error(0x14, 0x74, 0xB5, 0, 0);
            return -1;
        }
        d[0] = i >> 8;
        d[1] = i;
        d += 2;
        p += i;

        d[0] = 0;
        d[1] = 0;
        d += 2;

        if (connection->f100 & 2) {
            length = 0x10;
        } else {
            length = 0x20;
        }
        if (0x20 < length) {
            i = 0x20;
        } else {
            i = length;
        }
        d[0] = i >> 8;
        d[1] = i;
        libc_memset(connection->f54 + 0x64, 0, 0x20);
        crypto_random_bytes(crypto_random_get_method(), (s32)(connection->f54 + 0x84 - i), i);
        libc_memcpy(p, connection->f54 + 0x84 - i, i);
        p += i;

        i = p - &record[2];
        record[0] = (i >> 8) | 0x80;
        record[1] = i;
        connection->f30 = 0x1211;
        connection->f40 = i + 2;
        connection->f44 = 0;
        ssl3_update_finished_digests(connection, &record[2], i);
    }
    return ssl23_write_bytes(connection);
}
