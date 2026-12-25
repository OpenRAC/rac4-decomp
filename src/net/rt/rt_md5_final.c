/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u32 state[4]; u32 count[2]; u8 buf[64]; u32 _p58[2]; } Md5State;
extern void func_01EB1C60(Md5State *, u8 *, u32);
extern void func_01EB2C50(u8 *, u32 *, u32);
extern u8 rt_md5_padding[];
extern void *libc_memset(void *, s32, s32);
/* Finishes an MD5 digest: pads to 56 bytes, appends the bit count, writes the 16-byte digest to
   out and clears the context. */
void rt_md5_final(u8 *digest, Md5State *context) {
    u8 enc[8];
    u32 bits[2];
    u32 held;
    u32 pad;
    bits[0] = context->count[0];
    bits[1] = context->count[1];
    held = bits[0] & 0x3F;
    pad = ((held < 56) ? 56 : 120) - held;
    func_01EB1C60(context, rt_md5_padding, pad);
    bits[1] = (bits[1] << 3) + (bits[0] >> 29);
    bits[0] <<= 3;
    func_01EB2C50(enc, bits, 8);
    func_01EB1C60(context, enc, 8);
    func_01EB2C50(digest, context->state, 16);
    libc_memset(context, 0, sizeof(*context));
}
