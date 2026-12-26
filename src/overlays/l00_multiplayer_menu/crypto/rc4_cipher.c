/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u64 ks[0x180 / 8];
} KS_004DDC00;
typedef struct {
    KS_004DDC00 ks1;
    KS_004DDC00 ks2;
    KS_004DDC00 ks3;
} EDE_004DDC00;
typedef struct {
    void *cipher;
    s32 encrypt;
    s32 buf_len;
    u8 oiv[32];
    u8 iv[32];
    u8 buf[32];
    s32 num;
    void *app_data;
    s32 key_len;
    EDE_004DDC00 *cipher_data;
} CipherContext;
extern void func_00525A10(void *key, u64 len, u8 *indata, u8 *outdata);

/* Apply the RC4 state of ctx to inl bytes from in and write out. */
void rc4_cipher(CipherContext *ctx, u8 *out, u8 *in, u32 inl) {
    func_00525A10((u8 *)ctx->cipher_data + 0x10, inl, in, out);
}
