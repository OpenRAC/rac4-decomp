/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
extern u32 dnas_page_shift[];
extern u32 dnas_page_adjustment[];
extern u32 dnas_first_page_bias[];
typedef struct FreeBlock {
    struct FreeBlock *next;
    struct FreeBlock *prev;
    u32 addr;
    u32 pad;
    u32 size;
} FreeBlock;
extern u32 dnas_page_mask;
extern FreeBlock *dnas_free_runs;
extern s32 *dnas_page_directory;
extern s32 dnas_poison_freed;
extern u32 dnas_pages_used;
extern u32 dnas_malloc_peak_bytes;
extern u32 dnas_malloc_peak_pages;
extern u32 dnas_page_size;
extern u32 dnas_bytes_used;
extern FreeBlock *dnas_spare_run;
extern void libc_memset(void *, s32, s32);
extern void dnas_heap_release(FreeBlock *);
u32 map_pages(u32 arg0);

/* Allocate size bytes in whole pages, from the first free block that is large enough or from new
 * pages. Mark the pages as used and update the totals. Return the address, or 0. */
u32 malloc_pages(u32 size)
{
    FreeBlock *node;
    FreeBlock *found;
    u32 ptr;
    u32 i;
    s32 idx;

    size = (size + dnas_page_mask) & ~dnas_page_mask;
    ptr = 0;
    found = 0;
    for (node = dnas_free_runs; node != 0; node = node->next) {
        if (node->size >= size) {
            if (node->size == size) {
                ptr = node->addr;
                if (node->next != 0) {
                    node->next->prev = node->prev;
                }
                node->prev->next = node->next;
                found = node;
            } else {
                node->size -= size;
                ptr = node->addr;
                node->addr = ptr + size;
            }
            break;
        }
    }
    size >>= dnas_page_shift[0];
    if (ptr == 0) {
        ptr = map_pages(size);
    }
    if (ptr != 0) {
        idx = ((ptr + dnas_page_adjustment[0]) >> dnas_page_shift[0]) - dnas_first_page_bias[0];
        dnas_page_directory[idx] = 2;
        for (i = 1; i < size; i++) {
            dnas_page_directory[idx + i] = 3;
        }
        if (dnas_poison_freed != 0) {
            libc_memset((void *)ptr, 0xD0, size << dnas_page_shift[0]);
        }
        dnas_pages_used += size;
        if (dnas_malloc_peak_pages < dnas_pages_used) {
            dnas_malloc_peak_pages = dnas_pages_used;
            dnas_malloc_peak_bytes = dnas_malloc_peak_pages * dnas_page_size;
        }
        dnas_bytes_used += size * dnas_page_size;
    }
    if (found != 0) {
        if (dnas_spare_run == 0) {
            dnas_spare_run = found;
        } else {
            dnas_heap_release(found);
        }
    }
    return ptr;
}

typedef struct Bucket {
    struct Bucket *next;
    u32 base;
    u32 size : 16;
    u32 shift : 16;
    u32 free : 16;
    u32 total : 16;
    u32 bitmap[1];
} Bucket;
extern void *imalloc(u32);

/* Take a page for cells of 1 << shift bytes and put it at the head of that size's list. Its
 * header is in the page itself when the cells are large enough. Return 0 without memory. */
static inline s32 grow(s32 shift)
{
    Bucket *p;
    u32 page;
    s32 hdr;
    s32 i;
    s32 cnt;

    page = malloc_pages(dnas_page_size);
    if (page == 0) {
        return 0;
    }
    dnas_bytes_used -= dnas_page_size;
    hdr = ((((dnas_page_size >> shift) + 31) >> 5) << 2) + 16;
    if ((1 << shift) <= hdr + hdr) {
        p = (Bucket *)page;
    } else {
        p = imalloc(hdr);
        if (p == 0) {
            dnas_heap_release((FreeBlock *)page);
            return 0;
        }
    }
    p->shift = shift;
    p->size = 1 << shift;
    i = 0;
    p->total = p->free = dnas_page_size >> shift;
    p->base = page;
    cnt = p->total;
    while ((u32)(cnt - i) >= 32) {
        p->bitmap[(u32)i >> 5] = -1;
        i += 32;
    }
    for (; i < cnt; i++) {
        p->bitmap[(u32)i >> 5] |= 1 << (i & 31);
    }
    if ((u32)p == p->base) {
        for (i = 0; hdr > 0; i++) {
            hdr -= 1 << shift;
            p->bitmap[(u32)i >> 5] &= ~(1 << (i & 31));
            p->free--;
            p->total--;
        }
    }
    ((Bucket **)dnas_page_directory)[((page + dnas_page_adjustment[0]) >> dnas_page_shift[0]) - dnas_first_page_bias[0]] = p;
    *(Bucket **)p = ((Bucket **)dnas_page_directory)[shift];
    ((Bucket **)dnas_page_directory)[shift] = p;
    return 1;
}

/* Allocate a cell for size bytes (16 at least) from the pages of the next power of two, taking a
 * new page when none has a free cell. The function only matches when `malloc_pages` is compiled in
 * the same file. */
void *malloc_bytes(u32 size)
{
    Bucket *p;
    u32 *w;
    u32 bit;
    u32 n;
    s32 shift;
    u32 j;

    if (size < 16) {
        size = 16;
    }
    shift = 1;
    n = size - 1;
    while (n >>= 1) {
        shift++;
    }
    if (((Bucket **)dnas_page_directory)[shift] == 0 && !grow(shift)) {
        return 0;
    }
    p = ((Bucket **)dnas_page_directory)[shift];
    w = p->bitmap;
    while (*w == 0) {
        w++;
    }
    bit = 1;
    j = 0;
    while ((*w & bit) == 0) {
        bit <<= 1;
        j++;
    }
    *w ^= bit;
    if (--p->free == 0) {
        ((Bucket **)dnas_page_directory)[shift] = p->next;
        p->next = 0;
    }
    j += (w - p->bitmap) * 32;
    j <<= p->shift;
    if (dnas_poison_freed != 0) {
        libc_memset((void *)(p->base + j), 0xD0, p->size);
    }
    dnas_bytes_used += p->size;
    return (void *)(((u32 *)p)[1] + j);
}
