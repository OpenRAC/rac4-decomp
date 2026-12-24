/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    s32 nid;
    s32 block_size;
    s32 key_len;
    s32 iv_len;
} CipherMethod;

typedef struct {
    CipherMethod *method;
    u8 pad4[0x7C];
    s32 key_override;
} CipherContext;

typedef struct {
    u8 pad0[0x1C];
    CipherContext *ctx;
} CipherOperation;

extern s32 func_L00_005184C8(CipherOperation *);

s32 func_L00_005186E0(CipherOperation *op) {
    s32 ret = func_L00_005184C8(op);
    if (ret == 0) {
        op->ctx->method->key_len = 8;
        op->ctx->key_override = 8;
        op->ctx->method->iv_len = 8;
    }
    return ret;
}
