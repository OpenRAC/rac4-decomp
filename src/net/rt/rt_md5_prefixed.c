/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u32 state[4]; u32 count[2]; u8 buf[64]; } Md5;
extern void rt_md5_init(Md5 *);
extern void func_01EB1C60(Md5 *, u8 *, u32);
extern void rt_md5_final(u8 *, Md5 *);
/* Computes the MD5 digest of an optional prefix followed by the data, into out. */
void rt_md5_prefixed(u8 *prefix, u32 prefix_size, u8 *data, u32 data_size, u8 *digest) {
    Md5 ctx;
    rt_md5_init(&ctx);
    if (prefix != 0 && prefix_size != 0) {
        func_01EB1C60(&ctx, prefix, prefix_size);
    }
    func_01EB1C60(&ctx, data, data_size);
    rt_md5_final(digest, &ctx);
}
