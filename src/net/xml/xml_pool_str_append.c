/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct XmlPoolBlock {
    u32 capacity;
    u32 used;
    s32 f8;
    u32 last_offset;
    struct XmlPoolBlock *next;
    u8 data[1];
} XmlPoolBlock;

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 libc_strlen(u8 *);
XmlPoolBlock *xml_pool_find_block(XmlPoolBlock *, u32);
extern void *xml_pool_alloc(XmlPoolBlock *pool, u32 n);

/* Appends a run of text to a string held in the pool, extending it in place when it is the last
   allocation with room, and returns the combined string. */
u8 *xml_pool_str_append(XmlPoolBlock *pool, u8 *text, u32 text_length, u8 *suffix, u32 suffix_length)
{
    XmlPoolBlock *b;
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
    for (b = pool; b != 0; b = b->next) {
        if (&b->data[b->last_offset] == text) {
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
    if (suffix_length < b->capacity - b->used) {
        d = &b->data[b->last_offset];
        libc_memcpy(d + text_length, suffix, suffix_length);
        b->used += suffix_length;
        b->data[b->used] = 0;
    } else {
        pad = 8 - ((text_length + suffix_length + 1) & 7);
        size = text_length + pad;
        b = xml_pool_find_block(pool, size + suffix_length + 1);
        if (b == 0) {
            return 0;
        }
        b->last_offset = b->used;
        d = &b->data[b->used];
        libc_memcpy(d, text, text_length);
        b->used += text_length;
        libc_memcpy(&b->data[b->used], suffix, suffix_length);
        b->used += suffix_length;
        b->data[b->used] = 0;
        b->used++;
    }
    b->used = b->used - (b->used & 7) + 8;
    return d;
}
