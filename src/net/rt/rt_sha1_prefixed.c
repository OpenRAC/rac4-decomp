/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u32 w[24]; } Sc_60;
extern void rt_sha1_init(Sc_60 *);
extern void rt_sha1_update(Sc_60 *, u8 *, u32);
extern void rt_sha1_final(Sc_60 *, u8 *, u32);
/* Computes the SHA-1 digest of an optional prefix followed by the data and writes outlen bytes
   of it to out. */
void rt_sha1_prefixed(u8 *prefix, u32 prefix_size, u8 *data, u32 data_size, u8 *out, u32 outlen) {
    Sc_60 ctx;
    rt_sha1_init(&ctx);
    if (prefix != 0 && prefix_size != 0) {
        rt_sha1_update(&ctx, prefix, prefix_size);
    }
    rt_sha1_update(&ctx, data, data_size);
    rt_sha1_final(&ctx, out, outlen);
}
