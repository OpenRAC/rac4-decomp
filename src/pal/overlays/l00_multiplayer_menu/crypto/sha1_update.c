/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004ED888. */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u64 h0, h1, h2, h3, h4;
    u64 Nl, Nh;
    u64 data[16];
    s32 num;
    void (*block)();
} Sha1Context;

#define c2nl(c, l) (l = (((u64)(*((c)++))) << 24), \
                             l |= (((u64)(*((c)++))) << 16), \
                             l |= (((u64)(*((c)++))) << 8), \
                             l |= (((u64)(*((c)++)))))

/* Adds data to a SHA-1 computation: updates the bit count, completes any partly filled block,
   processes whole 64-byte blocks and keeps the rest. */
void SHA1_Update(Sha1Context *ctx, u8 *data, u64 length) {
    u64 *words;
    s32 ew, ec, sw, sc;
    u64 word;

    if (length == 0)
        return;

    word = (ctx->Nl + (length << 3)) & 0xffffffff;
    if (word < ctx->Nl)
        ctx->Nh++;
    ctx->Nh += (length >> 29);
    ctx->Nl = word;

    if (ctx->num != 0) {
        words = ctx->data;
        sw = ctx->num >> 2;
        sc = ctx->num & 0x03;

        if ((ctx->num + length) >= 64) {
            word = words[sw];
            switch (sc) {
            case 0: word = ((u64)(*(data++))) << 24;
            case 1: word |= ((u64)(*(data++))) << 16;
            case 2: word |= ((u64)(*(data++))) << 8;
            case 3: word |= ((u64)(*(data++)));
            }
            words[sw] = word;
            sw++;
            for (; sw < 16; sw++) {
                c2nl(data, word);
                words[sw] = word;
            }
            length -= (64 - ctx->num);

            ctx->block(ctx, words, 64);
            ctx->num = 0;
        } else {
            ctx->num += (s32)length;
            if ((sc + length) < 4) {
                word = words[sw];
                switch (sc) {
                case 0: word = ((u64)(*(data++))) << 24;
                    if (--length == 0) break;
                case 1: word |= ((u64)(*(data++))) << 16;
                    if (--length == 0) break;
                case 2: word |= ((u64)(*(data++))) << 8;
                }
                words[sw] = word;
            } else {
                ew = (ctx->num >> 2);
                ec = (ctx->num & 0x03);
                word = words[sw];
                switch (sc) {
                case 0: word = ((u64)(*(data++))) << 24;
                case 1: word |= ((u64)(*(data++))) << 16;
                case 2: word |= ((u64)(*(data++))) << 8;
                case 3: word |= ((u64)(*(data++)));
                }
                words[sw] = word;
                sw++;
                for (; sw < ew; sw++) {
                    c2nl(data, word);
                    words[sw] = word;
                }
                if (ec) {
                    word = 0;
                    data += ec;
                    switch (ec) {
                    case 3: word = ((u64)(*(--data))) << 8;
                    case 2: word |= ((u64)(*(--data))) << 16;
                    case 1: word |= ((u64)(*(--data))) << 24;
                    }
                    words[sw] = word;
                }
            }
            return;
        }
    }

    words = ctx->data;
    while (length >= 64) {
        for (sw = 16 / 4; sw; sw--) {
            c2nl(data, word); *(words++) = word;
            c2nl(data, word); *(words++) = word;
            c2nl(data, word); *(words++) = word;
            c2nl(data, word); *(words++) = word;
        }
        words = ctx->data;
        ctx->block(ctx, words, 64);
        length -= 64;
    }
    ec = (s32)length;
    ctx->num = ec;
    ew = (ec >> 2);
    ec &= 0x03;

    for (sw = 0; sw < ew; sw++) {
        c2nl(data, word);
        words[sw] = word;
    }
    word = 0;
    data += ec;
    switch (ec) {
    case 3: word = ((u64)(*(--data))) << 8;
    case 2: word |= ((u64)(*(--data))) << 16;
    case 1: word |= ((u64)(*(--data))) << 24;
    }
    words[sw] = word;
}
