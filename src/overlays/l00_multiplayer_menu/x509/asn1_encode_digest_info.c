/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_00505620). */
extern s32 libc_strlen(void *);
extern void *libc_memcpy(void *, const void *, u32);

/* Writes a DER sequence holding an algorithm identifier with NULL parameters and a digest octet
   string. Stores the total size in out and returns 1 if it does not fit, else 0. */
s32 asn1_encode_digest_info(u8 *buf, s32 *out, s32 size, u8 *object_id, void *digest, s32 digest_length) {
    s32 n;
    s32 total;
    s32 l2;
    u8 *q;
    s32 hdr;

    n = libc_strlen(object_id);
    hdr = digest_length + 8;
    total = n + hdr;
    *out = total + 2;
    if (size < *out) {
        return 1;
    }
    l2 = total - 4;
    buf[0] = 0x30;
    buf[1] = total;
    buf[2] = 0x30;
    total = l2 - digest_length;
    buf[3] = total;
    buf[4] = 6;
    buf[5] = n;
    libc_memcpy(buf + 6, object_id, n);
    q = buf + 6 + n;
    q[0] = 5;
    q[1] = 0;
    q[2] = 4;
    q[3] = digest_length;
    libc_memcpy(q + 4, digest, digest_length);
    return 0;
}
