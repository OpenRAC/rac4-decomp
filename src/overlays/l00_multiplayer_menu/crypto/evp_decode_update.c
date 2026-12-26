/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Base64DecodeContext {
    s32 num;
    s32 length;
    u8 buffer[0x50];
    s32 line_num;
    s32 expect_newline;
} Base64DecodeContext;

extern u8 base64_decode_table[];
extern s32 evp_decode_block(s32, void *, s32);

/* Feeds base64 text into the decoder, buffering up to 64 characters before decoding a block.
   Returns 0 at the end of data, 1 to continue and -1 on a bad character or over-long line. */
s32 evp_decode_update(Base64DecodeContext *ctx, s32 out, s32 *out_length, u8 *input, s32 length) {
    s32 seen = -1, count = 0, result = -1, total = 0, i, v, c, buffered, line_length, expect_newline;
    u8 *block;

    buffered = ctx->num;
    block = ctx->buffer;
    line_length = ctx->line_num;
    expect_newline = ctx->expect_newline;

    if (length == 0 || (buffered == 0 && base64_decode_table[*input & 0x7F] == 0xF2)) {
        result = 0;
        goto end;
    }

    for (i = 0; i < length; i++) {
        if (line_length >= 80) {
            result = -1;
            goto end;
        }
        c = *(input++);
        v = base64_decode_table[c & 0x7F];
        if ((v | 0x13) != 0xF3) {
            block[buffered++] = c;
            line_length++;
        } else if (v == 0xFF) {
            result = -1;
            goto end;
        }
        if (c == '=') {
            if (seen == -1) seen = buffered;
            count++;
        }
        if (v == 0xF0) {
            line_length = 0;
            if (expect_newline) {
                expect_newline = 0;
                continue;
            }
        }
        expect_newline = 0;
        if (i + 1 == length && ((buffered & 3) == 0 || count))
            v = 0xF2;
        if (v == 0xF2 || buffered >= 64) {
            if (v != 0xF2 && buffered >= 64) expect_newline = 1;
            if (buffered > 0) {
                v = evp_decode_block(out, block, buffered);
                if (v < 0) {
                    result = 0;
                    goto end;
                }
                buffered = 0;
                total += v - count;
            } else {
                count = 1;
                v = 0;
            }
            if (v < ctx->length && count) {
                result = 0;
                goto end;
            } else {
                ctx->length = v;
            }
            if (seen >= 0) {
                result = 0;
                goto end;
            }
            out += v;
        }
    }
    result = 1;
end:
    *out_length = total;
    ctx->num = buffered;
    ctx->line_num = line_length;
    ctx->expect_newline = expect_newline;
    return result;
}
