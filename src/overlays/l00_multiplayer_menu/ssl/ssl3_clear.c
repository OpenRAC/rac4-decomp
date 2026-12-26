/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x94];
    void *read_buffer;
    s32 read_buffer_size;
    u8 pad9C[0x10];
    void *write_buffer;
    s32 write_buffer_size;
    u8 padB4[0x4];
    s32 fB8;
    s32 fBC;
    u8 padC0[0x8];
    void *fC8;
    u8 padCC[0x2C];
    void *fF8;
    void *fFC;
    u8 pad100[0x14];
    s32 f114;
    s32 f118;
    s32 f11C;
    s32 f120;
} Ssl3State;
typedef struct {
    s32 version;
    u8 pad4[0x48];
    s32 f4C;
    u8 pad50[0x4];
    Ssl3State *s3;
} SslConnection;

extern void *libc_memset(void *, s32, s32);
extern void crypto_free(void *);
extern void ssl3_cleanup_handshake(void *);
extern void ssl_free_buffering(void *);

/* Resets the SSLv3 state for a new handshake, keeping the two buffers and digest contexts, and
   sets the protocol version to 3.0 (0x300). */
void ssl3_clear(SslConnection *ssl) {
    void *read_buffer = ssl->s3->read_buffer;
    void *write_buffer = ssl->s3->write_buffer;
    s32 read_buffer_size = ssl->s3->read_buffer_size;
    s32 write_buffer_size = ssl->s3->write_buffer_size;
    void *digest_a = ssl->s3->fF8;
    void *digest_b = ssl->s3->fFC;

    if (ssl->s3->fC8 != 0) {
        crypto_free(ssl->s3->fC8);
        ssl->s3->fC8 = 0;
    }
    ssl3_cleanup_handshake(ssl);
    libc_memset(ssl->s3, 0, 0x198);
    ssl->s3->read_buffer_size = read_buffer_size;
    ssl->s3->write_buffer_size = write_buffer_size;
    ssl->s3->read_buffer = read_buffer;
    ssl->s3->write_buffer = write_buffer;
    ssl->s3->fF8 = digest_a;
    ssl->s3->fFC = digest_b;
    if (ssl->s3->read_buffer != 0) {
        libc_memset(ssl->s3->read_buffer, 0, ssl->s3->read_buffer_size);
    }
    ssl_free_buffering(ssl);
    ssl->f4C = 0;
    ssl->s3->f114 = 0;
    ssl->s3->f118 = 0;
    ssl->s3->f11C = 0;
    ssl->s3->f120 = 0;
    ssl->version = 0x300;
    ssl->s3->fB8 = 0;
    ssl->s3->fBC = 0;
}
