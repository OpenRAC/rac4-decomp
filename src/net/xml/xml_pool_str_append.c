/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Blk {
    u32 f0;
    u32 f4;
    s32 f8;
    u32 fC;
    struct Blk *f10;
    u8 data[1];
} Blk;

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 libc_strlen(u8 *);
Blk *xml_pool_find_block(Blk *, u32);
extern void *xml_pool_alloc(Blk *pool, u32 n);

/* Appends a run of text to a string held in the pool, extending it in place when it is the last
   allocation with room, and returns the combined string. */
u8 *xml_pool_str_append(Blk *pool, u8 *text, u32 text_length, u8 *suffix, u32 suffix_length)
{
    Blk *b;
    u8 *d;
    u32 n;
    u32 pad;
    u32 size;

    if (text_length == 0) {
        text_length = libc_strlen(text);
    }
    if (suffix_length == 0) {
        suffix_length = libc_strlen(suffix);
    }
    for (b = pool; b != 0; b = b->f10) {
        if (&b->data[b->fC] == text) {
            break;
        }
    }
    if (b == 0) {
        n = text_length + suffix_length;
        d = xml_pool_alloc(pool, n + 1);
        libc_memcpy(d, text, text_length);
        libc_memcpy(d + text_length, suffix, suffix_length);
        d[n] = 0;
        return d;
    }
    if (suffix_length < b->f0 - b->f4) {
        d = &b->data[b->fC];
        libc_memcpy(d + text_length, suffix, suffix_length);
        b->f4 += suffix_length;
        b->data[b->f4] = 0;
    } else {
        pad = 8 - ((text_length + suffix_length + 1) & 7);
        size = text_length + pad;
        b = xml_pool_find_block(pool, size + suffix_length + 1);
        if (b == 0) {
            return 0;
        }
        b->fC = b->f4;
        d = &b->data[b->f4];
        libc_memcpy(d, text, text_length);
        b->f4 += text_length;
        libc_memcpy(&b->data[b->f4], suffix, suffix_length);
        b->f4 += suffix_length;
        b->data[b->f4] = 0;
        b->f4++;
    }
    b->f4 = b->f4 - (b->f4 & 7) + 8;
    return d;
}
