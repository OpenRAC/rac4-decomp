/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* Ported from rac3-decomp's src/levels/39_multiplayer_menu/L39_004B5950.c (GPL-3.0), the same code in both games. One file, because the compiler
 * knows of the functions above in the same file that they do not throw, and that changes the branches
 * after calls to them. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_003FBE88(s32, s32, s32, u32);

typedef struct FreeRun {
    struct FreeRun *next;
    struct FreeRun *prev;
    u32 addr;
    u32 pad;
    u32 size;
} FreeRun;
typedef struct ChunkPage {
    struct ChunkPage *next;
    u32 base;
    u32 size : 16;
    u32 shift : 16;
    u32 free : 16;
    u32 total : 16;
    u32 bitmap[1];
} ChunkPage;
/* phkmalloc's struct pgfree, the free list's page runs */
typedef struct Pgfree {
    struct Pgfree *next;
    struct Pgfree *prev;
    void *page;
    void *end;
    u32 size;
} Pgfree;

extern u32 D_0035618C;
extern void func_0011A518(void *, s32, s32);
extern s32 D_003561D0;
extern s32 D_003561CC;
extern s32 D_003561E0;
extern void *func_003F99D0(u32);
extern u32 D_00356190[];
extern u32 D_003561A0[];
extern u32 D_003561A4[];
extern u32 D_00356194;
extern s32 *D_003561AC;
extern void func_003FA5F0(FreeRun *);
extern u32 D_003561A8[];
extern s32 D_003561D4;
extern void func_0011A370(void *, void *, u32);
extern s32 D_003561E4;
extern u32 D_00356200;
extern u32 D_003561FC;
extern s32 D_003CB990;
extern Pgfree *D_003561E8;
extern Pgfree *D_003561B8;
extern s32 D_00356198;
extern s32 D_003561F0;
extern char *D_003561EC;
extern s32 D_0035619C;
extern s32 D_003561DC;
extern s32 D_003561D8;
extern u32 func_003F97C0(u32 size);
extern s32 func_00126BE0(s32);
extern s32 func_00126BC0(s32);
extern s32 D_003561F8;
extern s32 D_003561F4;

/* The allocator's reports, of errors and of warnings: both do nothing in this build. */
void func_003F9738(char *message)
{
}

void func_003F9740(char *message)
{
}

/* Allocate size bytes as a chunk up to half a page or a page run above that. Return
 * null on failure. */
void *func_003F9D50(u32 size) {
    void *allocation;

    if (D_003561D0 != 0) {
        for (;;) {
        }
    }
    if (size + D_0035618C < size) {
        allocation = 0;
    } else if (size <= D_0035618C >> 1) {
        allocation = func_003F99D0(size);
    } else {
        allocation = (void *)func_003F97C0(size);
    }
    if (D_003561CC != 0 && allocation == 0) {
        DNAS_BEGIN(func_003F9D50, 0, func_003FBE88);
        func_003F9738(DNAS_STRING("allocation failed."));
        DNAS_END_ONCE(func_003F9D50, 0);
    }
    if (D_003561E0 != 0 && allocation != 0) {
        func_0011A518(allocation, 0, size);
    }
    return allocation;
}

/* Resize ptr to size bytes, copying the retained data if it moves. Return the
 * resulting address or null on failure. */
void *func_003F9EF0(void *ptr, u32 size) {
    void *replacement;
    u32 old_size;
    u32 index;
    s32 *mp;
    u32 i;

    if (D_003561D0 != 0) {
        for (;;) {
        }
    }
    index = (((u32)ptr + D_003561A0[0]) >> D_00356190[0]) - D_003561A4[0];
    DNAS_BEGIN(func_003F9EF0, 0, func_003FBE88);
    if (index < D_00356190[0]) {
        func_003F9740(DNAS_STRING("junk pointer, too low to make sense."));
        return 0;
    }
    if (index > D_003561A8[0]) {
        func_003F9740(DNAS_STRING("junk pointer, too high to make sense."));
        return 0;
    }
    DNAS_END_ONCE(func_003F9EF0, 0);
    mp = &D_003561AC[index];
    if (*mp == 2) {
        if (((u32)ptr + D_003561A0[0]) & D_00356194) {
            DNAS_BEGIN(func_003F9EF0, 1, func_003FBE88);
            func_003F9740(DNAS_STRING("modified (page-) pointer."));
            DNAS_END_ONCE(func_003F9EF0, 1);
            return 0;
        }
        for (old_size = D_0035618C, mp++; *mp == 3; mp++) {
            old_size += D_0035618C;
        }
        if (!D_003561D4 && size <= old_size && size > old_size - D_0035618C) {
            return ptr;
        }
    } else if ((u32)*mp >= 4) {
        ChunkPage *info = (ChunkPage *)*mp;
        if (((u32)ptr + D_003561A0[0]) & (info->size - 1)) {
            DNAS_BEGIN(func_003F9EF0, 2, func_003FBE88);
            func_003F9740(DNAS_STRING("modified (page-) pointer."));
            DNAS_END_ONCE(func_003F9EF0, 2);
            return 0;
        }
        i = (((u32)ptr + D_003561A0[0]) & D_00356194) >> info->shift;
        if (info->bitmap[i / 32] & (1 << (i % 32))) {
            DNAS_BEGIN(func_003F9EF0, 3, func_003FBE88);
            func_003F9740(DNAS_STRING("chunk is already free."));
            DNAS_END_ONCE(func_003F9EF0, 3);
            return 0;
        }
        old_size = info->size;
        if (!D_003561D4 && size < old_size && (size > old_size / 2 || old_size == 16)) {
            return ptr;
        }
    } else {
        DNAS_BEGIN(func_003F9EF0, 4, func_003FBE88);
        func_003F9740(DNAS_STRING("pointer to wrong page."));
        DNAS_END_ONCE(func_003F9EF0, 4);
        return 0;
    }
    replacement = func_003F9D50(size);
    if (replacement) {
        if (!size || !old_size)
            ;
        else if (old_size < size)
            func_0011A370(replacement, ptr, old_size);
        else
            func_0011A370(replacement, ptr, size);
        func_003FA5F0((FreeRun *)ptr);
    }
    return replacement;
}

/* Return the run at ptr to the free list and merge adjacent runs. Index
 * locates its first page in the directory. */
static __inline__ void free_pages(FreeRun *ptr, u32 index, ChunkPage *info)
{
    u32 i;
    u32 l;
    void *tail;
    Pgfree *pf;
    Pgfree *pt;

    pt = 0;
    if ((u32)info == 1) {
        DNAS_BEGIN(func_003FA5F0, 1, func_003FBE88);
        func_003F9740(DNAS_STRING("page is already free."));
        DNAS_END_ONCE(func_003FA5F0, 1);
        return;
    }
    if ((u32)info != 2) {
        DNAS_BEGIN(func_003FA5F0, 2, func_003FBE88);
        func_003F9740(DNAS_STRING("pointer to wrong page."));
        DNAS_END_ONCE(func_003FA5F0, 2);
        return;
    }
    if (((u32)ptr + D_003561A0[0]) & D_00356194) {
        DNAS_BEGIN(func_003FA5F0, 3, func_003FBE88);
        func_003F9740(DNAS_STRING("modified (page-) pointer."));
        DNAS_END_ONCE(func_003FA5F0, 3);
        return;
    }
    D_003561AC[index] = 1;
    for (i = 1; D_003561AC[index + i] == 3; i++) {
        D_003561AC[index + i] = 1;
    }
    D_00356200 -= i;
    D_003561FC -= i * D_0035618C;
    l = i << D_00356190[0];
    if (D_003561E4) {
        func_0011A518(ptr, 0xD0, l);
    }
    tail = (u8 *)ptr + l;
    if (!D_003561E8) {
        D_003561E8 = func_003F9D50(sizeof *pt);
    }
    D_003561E8->page = ptr;
    D_003561E8->end = tail;
    D_003561E8->size = l;
    if (!D_003561B8) {
        D_003561E8->next = D_003561B8;
        D_003561E8->prev = (Pgfree *)&D_003561B8;
        D_003561B8 = D_003561E8;
        pf = D_003561E8;
        D_003561E8 = 0;
    } else {
        tail = (u8 *)ptr + l;
        for (pf = D_003561B8; pf->end < (void *)ptr && pf->next; pf = pf->next)
            ;
        if (pf->page > tail) {
            D_003561E8->next = pf;
            D_003561E8->prev = pf->prev;
            pf->prev = D_003561E8;
            D_003561E8->prev->next = D_003561E8;
            pf = D_003561E8;
            D_003561E8 = 0;
        } else if (pf->end == (void *)ptr) {
            pf->end = (u8 *)pf->end + l;
            pf->size += l;
            if (pf->next && pf->end == pf->next->page) {
                pt = pf->next;
                pf->end = pt->end;
                pf->size += pt->size;
                pf->next = pt->next;
                if (pf->next) {
                    pf->next->prev = pf;
                }
            }
        } else if (pf->page == tail) {
            pf->size += l;
            pf->page = ptr;
        } else if (!pf->next) {
            D_003561E8->next = 0;
            D_003561E8->prev = pf;
            pf->next = D_003561E8;
            pf = D_003561E8;
            D_003561E8 = 0;
        } else {
            DNAS_BEGIN(func_003FA5F0, 4, func_003FBE88);
            func_003F9738(DNAS_STRING("freelist is destroyed."));
            DNAS_END_ONCE(func_003FA5F0, 4);
        }
    }
    if (pt) {
        func_003FA5F0((FreeRun *)pt);
    }
}

/* Return ptr to the bitmap for its page at index. Release the page when
 * every chunk is free. */
static __inline__ void free_bytes(FreeRun *ptr, u32 index, ChunkPage *info)
{
    u32 i;
    ChunkPage **mp;
    void *vp;

    i = (((u32)ptr + D_003561A0[0]) & D_00356194) >> info->shift;
    if (((u32)ptr + D_003561A0[0]) & (info->size - 1)) {
        DNAS_BEGIN(func_003FA5F0, 5, func_003FBE88);
        func_003F9740(DNAS_STRING("modified (page-) pointer."));
        DNAS_END_ONCE(func_003FA5F0, 5);
        return;
    }
    if (info->bitmap[i / 32] & (1 << (i % 32))) {
        DNAS_BEGIN(func_003FA5F0, 6, func_003FBE88);
        func_003F9740(DNAS_STRING("page is already free."));
        DNAS_END_ONCE(func_003FA5F0, 6);
        return;
    }
    if (D_003561E4) {
        func_0011A518(ptr, 0xD0, info->size);
    }
    info->bitmap[i / 32] |= 1 << (i % 32);
    info->free++;
    D_003561FC -= info->size;
    mp = (ChunkPage **)D_003561AC + info->shift;
    if (info->free == 1) {
        while (*mp && (*mp)->next && (*mp)->next->base < info->base) {
            mp = &(*mp)->next;
        }
        info->next = *mp;
        *mp = info;
        return;
    }
    if (info->free != info->total) {
        return;
    }
    while (*mp != info) {
        mp = &((*mp)->next);
    }
    *mp = info->next;
    D_003561AC[index] = 2;
    vp = (void *)info->base;
    if (vp != (void *)info) {
        func_003FA5F0((FreeRun *)info);
    }
    D_003561FC += D_0035618C;
    func_003FA5F0((FreeRun *)vp);
}

/* Validate ptr against the page directory and return its chunk or page run to
 * the arena. */
void func_003FA5F0(FreeRun *ptr) {
    ChunkPage *info;
    u32 index;

    if (!ptr) {
        return;
    }
    DNAS_BEGIN(func_003FA5F0, 0, func_003FBE88);
    if (!D_003CB990) {
        func_003F9740(DNAS_STRING("malloc() has never been called."));
        return;
    }
    if (D_003561D0) {
        return;
    }
    index = (((u32)ptr + D_003561A0[0]) >> D_00356190[0]) - D_003561A4[0];
    if (index < D_00356190[0]) {
        func_003F9740(DNAS_STRING("junk pointer, too low to make sense."));
        return;
    }
    if (index > D_003561A8[0]) {
        func_003F9740(DNAS_STRING("junk pointer, too high to make sense."));
        return;
    }
    DNAS_END_ONCE(func_003FA5F0, 0);
    info = (ChunkPage *)D_003561AC[index];
    if ((u32)info < 4) {
        free_pages(ptr, index, info);
    } else {
        free_bytes(ptr, index, info);
    }
    return;
}

/* Allocate size bytes under the DNAS heap lock. Return null for failure,
 * recursion or an inactive heap. */
void *func_003FB530(u32 size) {
    void *allocation;
    s32 old;
    char *name;

    DNAS_BEGIN(func_003FB530, 0, func_003FBE88);
    func_00126BE0(D_00356198);
    D_003561F0++;
    name = DNAS_STRING(" in _sce_dnas_malloc():");
    D_003561EC = name;
    old = D_0035619C;
    if (++D_0035619C != 1) {
        func_003F9740(DNAS_STRING("recursive call."));
        D_0035619C = old;
        goto fail;
    }
    if (D_003CB990 == 0) {
        func_003F9740(DNAS_STRING("call _sce_dnas_malloc_init() first."));
        goto fail;
    }
    DNAS_END_ONCE(func_003FB530, 0);
    if (D_003561DC != 0 && size == 0) {
        allocation = 0;
    } else {
        allocation = func_003F9D50(size);
    }
    D_0035619C--;
    do { func_00126BC0(D_00356198); } while (0);
    if (allocation == 0 && (size != 0 || D_003561DC == 0) && D_003561D8 != 0) {
        DNAS_BEGIN(func_003FB530, 1, func_003FBE88);
        func_003F9738(DNAS_STRING("out of memory."));
        DNAS_END_ONCE(func_003FB530, 1);
    }
    return allocation;
fail:
    do { func_00126BC0(D_00356198); } while (0);
    return 0;
}

/* Release ptr under the heap lock after checking initialization and recursion. */
void func_003FB868(FreeRun *ptr) {
    s32 old;
    char *name;

    DNAS_BEGIN(func_003FB868, 0, func_003FBE88);
    func_00126BE0(D_00356198);
    D_003561F8++;
    name = DNAS_STRING(" in _sce_dnas_free():");
    D_003561EC = name;
    old = D_0035619C;
    if (++D_0035619C != 1) {
        func_003F9740(DNAS_STRING("recursive call."));
        D_0035619C = old;
        goto out;
    }
    func_003FA5F0(ptr);
    D_0035619C--;
    DNAS_END_ONCE(func_003FB868, 0);
out:
    do { func_00126BC0(D_00356198); } while (0);
}

/* Resize ptr to size bytes under the heap lock. Return the resulting pointer
 * or null on failure or a configured zero-size free. */
void *func_003FBA08(void *ptr, u32 size) {
    void *allocation;
    s32 old;
    char *name;

    DNAS_BEGIN(func_003FBA08, 0, func_003FBE88);
    func_00126BE0(D_00356198);
    D_003561F4++;
    name = DNAS_STRING(" in _sce_dnas_realloc():");
    D_003561EC = name;
    old = D_0035619C;
    if (++D_0035619C != 1) {
        func_003F9740(DNAS_STRING("recursive call."));
        D_0035619C = old;
        goto fail;
    }
    if (ptr != 0 && D_003CB990 == 0) {
        func_003F9740(DNAS_STRING("malloc() has never been called."));
        ptr = 0;
    }
    if (D_003CB990 == 0) {
        func_003F9740(DNAS_STRING("call _sce_dnas_malloc_init() first."));
        goto fail;
    }
    DNAS_END_ONCE(func_003FBA08, 0);
    if (D_003561DC != 0 && size == 0) {
        func_003FA5F0(ptr);
        allocation = 0;
    } else if (ptr == 0) {
        allocation = func_003F9D50(size);
    } else {
        allocation = func_003F9EF0(ptr, size);
    }
    D_0035619C--;
    do { func_00126BC0(D_00356198); } while (0);
    if (allocation == 0 && (size != 0 || D_003561DC == 0) && D_003561D8 != 0) {
        DNAS_BEGIN(func_003FBA08, 1, func_003FBE88);
        func_003F9738(DNAS_STRING("out of memory."));
        DNAS_END_ONCE(func_003FBA08, 1);
    }
    return allocation;
fail:
    do { func_00126BC0(D_00356198); } while (0);
    return 0;
}
