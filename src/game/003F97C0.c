/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
#include "common.h"
extern u32 D_00356190[];
extern u32 D_003561A0[];
extern u32 D_003561A4[];
typedef struct FreeBlock {
    struct FreeBlock *next;
    struct FreeBlock *prev;
    u32 addr;
    u32 pad;
    u32 size;
} FreeBlock;
extern u32 D_00356194;
extern FreeBlock *D_003561B8;
extern s32 *D_003561AC;
extern s32 D_003561E4;
extern u32 D_00356200;
extern u32 D_00356204;
extern u32 D_00356208;
extern u32 D_0035618C;
extern u32 D_003561FC;
extern FreeBlock *D_003561E8;
extern void func_0011A518(void *, s32, s32);
extern void func_003FA5F0(FreeBlock *);
u32 func_003F9748(u32 arg0);

/* Allocate size bytes in whole pages, from the first free block that is large enough or from new
 * pages. Mark the pages as used and update the totals. Return the address, or 0. */
u32 func_003F97C0(u32 size)
{
    FreeBlock *node;
    FreeBlock *found;
    u32 ptr;
    u32 i;
    s32 idx;

    size = (size + D_00356194) & ~D_00356194;
    ptr = 0;
    found = 0;
    for (node = D_003561B8; node != 0; node = node->next) {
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
    size >>= D_00356190[0];
    if (ptr == 0) {
        ptr = func_003F9748(size);
    }
    if (ptr != 0) {
        idx = ((ptr + D_003561A0[0]) >> D_00356190[0]) - D_003561A4[0];
        D_003561AC[idx] = 2;
        for (i = 1; i < size; i++) {
            D_003561AC[idx + i] = 3;
        }
        if (D_003561E4 != 0) {
            func_0011A518((void *)ptr, 0xD0, size << D_00356190[0]);
        }
        D_00356200 += size;
        if (D_00356208 < D_00356200) {
            D_00356208 = D_00356200;
            D_00356204 = D_00356208 * D_0035618C;
        }
        D_003561FC += size * D_0035618C;
    }
    if (found != 0) {
        if (D_003561E8 == 0) {
            D_003561E8 = found;
        } else {
            func_003FA5F0(found);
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
extern void *func_003F9D50(u32);

/* Take a page for cells of 1 << shift bytes and put it at the head of that size's list. Its
 * header is in the page itself when the cells are large enough. Return 0 without memory. */
static inline s32 grow(s32 shift)
{
    Bucket *p;
    u32 page;
    s32 hdr;
    s32 i;
    s32 cnt;

    page = func_003F97C0(D_0035618C);
    if (page == 0) {
        return 0;
    }
    D_003561FC -= D_0035618C;
    hdr = ((((D_0035618C >> shift) + 31) >> 5) << 2) + 16;
    if ((1 << shift) <= hdr + hdr) {
        p = (Bucket *)page;
    } else {
        p = func_003F9D50(hdr);
        if (p == 0) {
            func_003FA5F0((FreeBlock *)page);
            return 0;
        }
    }
    p->shift = shift;
    p->size = 1 << shift;
    i = 0;
    p->total = p->free = D_0035618C >> shift;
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
    ((Bucket **)D_003561AC)[((page + D_003561A0[0]) >> D_00356190[0]) - D_003561A4[0]] = p;
    *(Bucket **)p = ((Bucket **)D_003561AC)[shift];
    ((Bucket **)D_003561AC)[shift] = p;
    return 1;
}

/* Allocate a cell for size bytes (16 at least) from the pages of the next power of two, taking a
 * new page when none has a free cell. The function only matches when func_003F97C0 is compiled in
 * the same file. */
void *func_003F99D0(u32 size)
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
    if (((Bucket **)D_003561AC)[shift] == 0 && !grow(shift)) {
        return 0;
    }
    p = ((Bucket **)D_003561AC)[shift];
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
        ((Bucket **)D_003561AC)[shift] = p->next;
        p->next = 0;
    }
    j += (w - p->bitmap) * 32;
    j <<= p->shift;
    if (D_003561E4 != 0) {
        func_0011A518((void *)(p->base + j), 0xD0, p->size);
    }
    D_003561FC += p->size;
    return (void *)(((u32 *)p)[1] + j);
}
