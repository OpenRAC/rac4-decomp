/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* Ported from rac3-decomp's src/levels/39_multiplayer_menu/L39_004B5950.c (GPL-3.0), the same code in both games. One file, because the compiler
 * knows of the functions above in the same file that they do not throw, and that changes the branches
 * after calls to them. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_004F9150(s32, s32, s32, u32);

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

extern u32 D_004077CC;
extern void func_0011A518(void *, s32, s32);
extern s32 D_00407810;
extern s32 D_0040780C;
extern s32 D_00407820;
extern void *func_003F99D0(u32);
extern u32 D_004077D0[];
extern u32 D_004077E0[];
extern u32 D_004077E4[];
extern u32 D_004077D4;
extern s32 *D_004077EC;
extern void func_L00_004F2608(FreeRun *);
extern u32 D_004077E8[];
extern s32 D_00407814;
extern void func_0011A370(void *, void *, u32);
extern s32 D_00407824;
extern u32 D_00407840;
extern u32 D_0040783C;
extern s32 D_00498CF0;
extern Pgfree *D_00407828;
extern Pgfree *D_004077F8;
extern s32 D_004077D8;
extern s32 D_00407830;
extern char *D_0040782C;
extern s32 D_004077DC;
extern s32 D_0040781C;
extern s32 D_00407818;
extern u32 func_003F97C0(u32 size);
extern s32 func_00126BE0(s32);
extern s32 func_00126BC0(s32);
extern s32 D_00407838;
extern s32 D_00407834;

/* The allocator's reports, of errors and of warnings: both do nothing in this build. */
void func_L00_004F1750(char *message)
{
}

void func_L00_004F1758(char *message)
{
}

/* Allocate size bytes as a chunk up to half a page or a page run above that. Return
 * null on failure. */
void *func_L00_004F1D68(u32 size) {
    void *allocation;

    if (D_00407810 != 0) {
        for (;;) {
        }
    }
    if (size + D_004077CC < size) {
        allocation = 0;
    } else if (size <= D_004077CC >> 1) {
        allocation = func_003F99D0(size);
    } else {
        allocation = (void *)func_003F97C0(size);
    }
    if (D_0040780C != 0 && allocation == 0) {
        DNAS_BEGIN(func_L00_004F1D68, 0, func_L00_004F9150);
        func_L00_004F1750(DNAS_STRING("allocation failed."));
        DNAS_END_ONCE(func_L00_004F1D68, 0);
    }
    if (D_00407820 != 0 && allocation != 0) {
        func_0011A518(allocation, 0, size);
    }
    return allocation;
}

/* Resize ptr to size bytes, copying the retained data if it moves. Return the
 * resulting address or null on failure. */
void *func_L00_004F1F08(void *ptr, u32 size) {
    void *replacement;
    u32 old_size;
    u32 index;
    s32 *mp;
    u32 i;

    if (D_00407810 != 0) {
        for (;;) {
        }
    }
    index = (((u32)ptr + D_004077E0[0]) >> D_004077D0[0]) - D_004077E4[0];
    DNAS_BEGIN(func_L00_004F1F08, 0, func_L00_004F9150);
    if (index < D_004077D0[0]) {
        func_L00_004F1758(DNAS_STRING("junk pointer, too low to make sense."));
        return 0;
    }
    if (index > D_004077E8[0]) {
        func_L00_004F1758(DNAS_STRING("junk pointer, too high to make sense."));
        return 0;
    }
    DNAS_END_ONCE(func_L00_004F1F08, 0);
    mp = &D_004077EC[index];
    if (*mp == 2) {
        if (((u32)ptr + D_004077E0[0]) & D_004077D4) {
            DNAS_BEGIN(func_L00_004F1F08, 1, func_L00_004F9150);
            func_L00_004F1758(DNAS_STRING("modified (page-) pointer."));
            DNAS_END_ONCE(func_L00_004F1F08, 1);
            return 0;
        }
        for (old_size = D_004077CC, mp++; *mp == 3; mp++) {
            old_size += D_004077CC;
        }
        if (!D_00407814 && size <= old_size && size > old_size - D_004077CC) {
            return ptr;
        }
    } else if ((u32)*mp >= 4) {
        ChunkPage *info = (ChunkPage *)*mp;
        if (((u32)ptr + D_004077E0[0]) & (info->size - 1)) {
            DNAS_BEGIN(func_L00_004F1F08, 2, func_L00_004F9150);
            func_L00_004F1758(DNAS_STRING("modified (page-) pointer."));
            DNAS_END_ONCE(func_L00_004F1F08, 2);
            return 0;
        }
        i = (((u32)ptr + D_004077E0[0]) & D_004077D4) >> info->shift;
        if (info->bitmap[i / 32] & (1 << (i % 32))) {
            DNAS_BEGIN(func_L00_004F1F08, 3, func_L00_004F9150);
            func_L00_004F1758(DNAS_STRING("chunk is already free."));
            DNAS_END_ONCE(func_L00_004F1F08, 3);
            return 0;
        }
        old_size = info->size;
        if (!D_00407814 && size < old_size && (size > old_size / 2 || old_size == 16)) {
            return ptr;
        }
    } else {
        DNAS_BEGIN(func_L00_004F1F08, 4, func_L00_004F9150);
        func_L00_004F1758(DNAS_STRING("pointer to wrong page."));
        DNAS_END_ONCE(func_L00_004F1F08, 4);
        return 0;
    }
    replacement = func_L00_004F1D68(size);
    if (replacement) {
        if (!size || !old_size)
            ;
        else if (old_size < size)
            func_0011A370(replacement, ptr, old_size);
        else
            func_0011A370(replacement, ptr, size);
        func_L00_004F2608((FreeRun *)ptr);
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
        DNAS_BEGIN(func_L00_004F2608, 1, func_L00_004F9150);
        func_L00_004F1758(DNAS_STRING("page is already free."));
        DNAS_END_ONCE(func_L00_004F2608, 1);
        return;
    }
    if ((u32)info != 2) {
        DNAS_BEGIN(func_L00_004F2608, 2, func_L00_004F9150);
        func_L00_004F1758(DNAS_STRING("pointer to wrong page."));
        DNAS_END_ONCE(func_L00_004F2608, 2);
        return;
    }
    if (((u32)ptr + D_004077E0[0]) & D_004077D4) {
        DNAS_BEGIN(func_L00_004F2608, 3, func_L00_004F9150);
        func_L00_004F1758(DNAS_STRING("modified (page-) pointer."));
        DNAS_END_ONCE(func_L00_004F2608, 3);
        return;
    }
    D_004077EC[index] = 1;
    for (i = 1; D_004077EC[index + i] == 3; i++) {
        D_004077EC[index + i] = 1;
    }
    D_00407840 -= i;
    D_0040783C -= i * D_004077CC;
    l = i << D_004077D0[0];
    if (D_00407824) {
        func_0011A518(ptr, 0xD0, l);
    }
    tail = (u8 *)ptr + l;
    if (!D_00407828) {
        D_00407828 = func_L00_004F1D68(sizeof *pt);
    }
    D_00407828->page = ptr;
    D_00407828->end = tail;
    D_00407828->size = l;
    if (!D_004077F8) {
        D_00407828->next = D_004077F8;
        D_00407828->prev = (Pgfree *)&D_004077F8;
        D_004077F8 = D_00407828;
        pf = D_00407828;
        D_00407828 = 0;
    } else {
        tail = (u8 *)ptr + l;
        for (pf = D_004077F8; pf->end < (void *)ptr && pf->next; pf = pf->next)
            ;
        if (pf->page > tail) {
            D_00407828->next = pf;
            D_00407828->prev = pf->prev;
            pf->prev = D_00407828;
            D_00407828->prev->next = D_00407828;
            pf = D_00407828;
            D_00407828 = 0;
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
            D_00407828->next = 0;
            D_00407828->prev = pf;
            pf->next = D_00407828;
            pf = D_00407828;
            D_00407828 = 0;
        } else {
            DNAS_BEGIN(func_L00_004F2608, 4, func_L00_004F9150);
            func_L00_004F1750(DNAS_STRING("freelist is destroyed."));
            DNAS_END_ONCE(func_L00_004F2608, 4);
        }
    }
    if (pt) {
        func_L00_004F2608((FreeRun *)pt);
    }
}

/* Return ptr to the bitmap for its page at index. Release the page when
 * every chunk is free. */
static __inline__ void free_bytes(FreeRun *ptr, u32 index, ChunkPage *info)
{
    u32 i;
    ChunkPage **mp;
    void *vp;

    i = (((u32)ptr + D_004077E0[0]) & D_004077D4) >> info->shift;
    if (((u32)ptr + D_004077E0[0]) & (info->size - 1)) {
        DNAS_BEGIN(func_L00_004F2608, 5, func_L00_004F9150);
        func_L00_004F1758(DNAS_STRING("modified (page-) pointer."));
        DNAS_END_ONCE(func_L00_004F2608, 5);
        return;
    }
    if (info->bitmap[i / 32] & (1 << (i % 32))) {
        DNAS_BEGIN(func_L00_004F2608, 6, func_L00_004F9150);
        func_L00_004F1758(DNAS_STRING("page is already free."));
        DNAS_END_ONCE(func_L00_004F2608, 6);
        return;
    }
    if (D_00407824) {
        func_0011A518(ptr, 0xD0, info->size);
    }
    info->bitmap[i / 32] |= 1 << (i % 32);
    info->free++;
    D_0040783C -= info->size;
    mp = (ChunkPage **)D_004077EC + info->shift;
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
    D_004077EC[index] = 2;
    vp = (void *)info->base;
    if (vp != (void *)info) {
        func_L00_004F2608((FreeRun *)info);
    }
    D_0040783C += D_004077CC;
    func_L00_004F2608((FreeRun *)vp);
}

/* Validate ptr against the page directory and return its chunk or page run to
 * the arena. */
void func_L00_004F2608(FreeRun *ptr) {
    ChunkPage *info;
    u32 index;

    if (!ptr) {
        return;
    }
    DNAS_BEGIN(func_L00_004F2608, 0, func_L00_004F9150);
    if (!D_00498CF0) {
        func_L00_004F1758(DNAS_STRING("malloc() has never been called."));
        return;
    }
    if (D_00407810) {
        return;
    }
    index = (((u32)ptr + D_004077E0[0]) >> D_004077D0[0]) - D_004077E4[0];
    if (index < D_004077D0[0]) {
        func_L00_004F1758(DNAS_STRING("junk pointer, too low to make sense."));
        return;
    }
    if (index > D_004077E8[0]) {
        func_L00_004F1758(DNAS_STRING("junk pointer, too high to make sense."));
        return;
    }
    DNAS_END_ONCE(func_L00_004F2608, 0);
    info = (ChunkPage *)D_004077EC[index];
    if ((u32)info < 4) {
        free_pages(ptr, index, info);
    } else {
        free_bytes(ptr, index, info);
    }
    return;
}

/* Allocate size bytes under the DNAS heap lock. Return null for failure,
 * recursion or an inactive heap. */
void *func_L00_004F3548(u32 size) {
    void *allocation;
    s32 old;
    char *name;

    DNAS_BEGIN(func_L00_004F3548, 0, func_L00_004F9150);
    func_00126BE0(D_004077D8);
    D_00407830++;
    name = DNAS_STRING(" in _sce_dnas_malloc():");
    D_0040782C = name;
    old = D_004077DC;
    if (++D_004077DC != 1) {
        func_L00_004F1758(DNAS_STRING("recursive call."));
        D_004077DC = old;
        goto fail;
    }
    if (D_00498CF0 == 0) {
        func_L00_004F1758(DNAS_STRING("call _sce_dnas_malloc_init() first."));
        goto fail;
    }
    DNAS_END_ONCE(func_L00_004F3548, 0);
    if (D_0040781C != 0 && size == 0) {
        allocation = 0;
    } else {
        allocation = func_L00_004F1D68(size);
    }
    D_004077DC--;
    do { func_00126BC0(D_004077D8); } while (0);
    if (allocation == 0 && (size != 0 || D_0040781C == 0) && D_00407818 != 0) {
        DNAS_BEGIN(func_L00_004F3548, 1, func_L00_004F9150);
        func_L00_004F1750(DNAS_STRING("out of memory."));
        DNAS_END_ONCE(func_L00_004F3548, 1);
    }
    return allocation;
fail:
    do { func_00126BC0(D_004077D8); } while (0);
    return 0;
}

/* Release ptr under the heap lock after checking initialization and recursion. */
void func_L00_004F3880(FreeRun *ptr) {
    s32 old;
    char *name;

    DNAS_BEGIN(func_L00_004F3880, 0, func_L00_004F9150);
    func_00126BE0(D_004077D8);
    D_00407838++;
    name = DNAS_STRING(" in _sce_dnas_free():");
    D_0040782C = name;
    old = D_004077DC;
    if (++D_004077DC != 1) {
        func_L00_004F1758(DNAS_STRING("recursive call."));
        D_004077DC = old;
        goto out;
    }
    func_L00_004F2608(ptr);
    D_004077DC--;
    DNAS_END_ONCE(func_L00_004F3880, 0);
out:
    do { func_00126BC0(D_004077D8); } while (0);
}

/* Resize ptr to size bytes under the heap lock. Return the resulting pointer
 * or null on failure or a configured zero-size free. */
void *func_L00_004F3A20(void *ptr, u32 size) {
    void *allocation;
    s32 old;
    char *name;

    DNAS_BEGIN(func_L00_004F3A20, 0, func_L00_004F9150);
    func_00126BE0(D_004077D8);
    D_00407834++;
    name = DNAS_STRING(" in _sce_dnas_realloc():");
    D_0040782C = name;
    old = D_004077DC;
    if (++D_004077DC != 1) {
        func_L00_004F1758(DNAS_STRING("recursive call."));
        D_004077DC = old;
        goto fail;
    }
    if (ptr != 0 && D_00498CF0 == 0) {
        func_L00_004F1758(DNAS_STRING("malloc() has never been called."));
        ptr = 0;
    }
    if (D_00498CF0 == 0) {
        func_L00_004F1758(DNAS_STRING("call _sce_dnas_malloc_init() first."));
        goto fail;
    }
    DNAS_END_ONCE(func_L00_004F3A20, 0);
    if (D_0040781C != 0 && size == 0) {
        func_L00_004F2608(ptr);
        allocation = 0;
    } else if (ptr == 0) {
        allocation = func_L00_004F1D68(size);
    } else {
        allocation = func_L00_004F1F08(ptr, size);
    }
    D_004077DC--;
    do { func_00126BC0(D_004077D8); } while (0);
    if (allocation == 0 && (size != 0 || D_0040781C == 0) && D_00407818 != 0) {
        DNAS_BEGIN(func_L00_004F3A20, 1, func_L00_004F9150);
        func_L00_004F1750(DNAS_STRING("out of memory."));
        DNAS_END_ONCE(func_L00_004F3A20, 1);
    }
    return allocation;
fail:
    do { func_00126BC0(D_004077D8); } while (0);
    return 0;
}
