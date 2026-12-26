#include "common.h"
#include "names/levels.h"

// Clear +0x0, +0x58 and +0x5C and set +0x4 to 30.

typedef struct Base64DecodeContext {
    s32 num;
    s32 length;
    char _p8[0x58 - 0x8];
    s32 line_num;
    s32 expect_newline;
} Base64DecodeContext;

/* Resets a base64 decode context: empty buffer and line state, expected output length 30. */
void evp_decode_init(Base64DecodeContext *ctx) {
    ctx->expect_newline = 0;
    ctx->num = 0;
    ctx->line_num = 0;
    ctx->length = 30;
}
