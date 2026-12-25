/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x94];
    void *f94;
    s32 f98;
    u8 pad9C[0x10];
    void *fAC;
    s32 fB0;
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
} Type1;
typedef struct {
    s32 f0;
    u8 pad4[0x48];
    s32 f4C;
    u8 pad50[0x4];
    Type1 *f54;
} Type2;

extern void *libc_memset(void *, s32, s32);
extern void crypto_free(void *);
extern void func_L00_004FE578(void *);
extern void ssl_free_buffering(void *);

/* Resets the SSLv3 state for a new handshake, keeping the two buffers and digest contexts, and
   sets the protocol version to 3.0 (0x300). */
void ssl3_clear(Type2 *ssl) {
    void *read_buffer = ssl->f54->f94;
    void *write_buffer = ssl->f54->fAC;
    s32 read_buffer_size = ssl->f54->f98;
    s32 write_buffer_size = ssl->f54->fB0;
    void *digest_a = ssl->f54->fF8;
    void *digest_b = ssl->f54->fFC;

    if (ssl->f54->fC8 != 0) {
        crypto_free(ssl->f54->fC8);
        ssl->f54->fC8 = 0;
    }
    func_L00_004FE578(ssl);
    libc_memset(ssl->f54, 0, 0x198);
    ssl->f54->f98 = read_buffer_size;
    ssl->f54->fB0 = write_buffer_size;
    ssl->f54->f94 = read_buffer;
    ssl->f54->fAC = write_buffer;
    ssl->f54->fF8 = digest_a;
    ssl->f54->fFC = digest_b;
    if (ssl->f54->f94 != 0) {
        libc_memset(ssl->f54->f94, 0, ssl->f54->f98);
    }
    ssl_free_buffering(ssl);
    ssl->f4C = 0;
    ssl->f54->f114 = 0;
    ssl->f54->f118 = 0;
    ssl->f54->f11C = 0;
    ssl->f54->f120 = 0;
    ssl->f0 = 0x300;
    ssl->f54->fB8 = 0;
    ssl->f54->fBC = 0;
}
