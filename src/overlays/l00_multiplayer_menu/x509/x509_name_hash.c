/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void func_004FAD28(void *);
extern void *crypto_malloc(unsigned int);
extern s32 i2d_X509_NAME(s32, u8 **);
extern u8 *digest_buffer_oneshot(s32 arg0, s32 arg1, u8 *arg2);

/* Returns the first four bytes of the MD5 digest of the encoded name as a little-endian number. */
u64 X509_NAME_hash(s32 name) {
    u8 digest[16];
    u8 buf[256];
    u8 *ptr;
    u8 *p;
    s32 size;

    size = i2d_X509_NAME(name, 0);
    if (size > 256) {
        p = crypto_malloc(size);
    } else {
        p = buf;
    }
    ptr = p;
    i2d_X509_NAME(name, &ptr);
    digest_buffer_oneshot((s32)p, size, digest);
    if (p != buf) {
        func_004FAD28(p);
    }
    return digest[0] | ((u64)digest[1] << 8) | ((u64)digest[2] << 16) | ((u64)digest[3] << 24);
}
