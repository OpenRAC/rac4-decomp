/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* Ported from rac3-decomp's src/levels/39_multiplayer_menu/L39_004B5950.c (GPL-3.0), the same code in both games. One file, because the compiler
 * knows of the functions above in the same file that they do not throw, and that changes the branches
 * after calls to them. */
#include "common.h"
#include "dnas.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_2(s32, s32, s32, u32);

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

extern u32 dnas_page_size;
extern void libc_memset(void *, s32, s32);
extern s32 dnas_heap_halted;
extern s32 dnas_report_alloc_failure;
extern s32 dnas_zero_new_blocks;
extern void *func_003F99D0(u32);
extern u32 dnas_page_shift[];
extern u32 dnas_page_adjustment[];
extern u32 dnas_first_page_bias[];
extern u32 dnas_page_mask;
extern s32 *dnas_page_directory;
extern void dnas_heap_release(FreeRun *);
extern u32 dnas_last_page_index[];
extern s32 dnas_heap_always_move;
extern void libc_memcpy(void *, void *, u32);
extern s32 dnas_poison_freed;
extern u32 dnas_pages_used;
extern u32 dnas_bytes_used;
extern s32 dnas_heap_users;
extern Pgfree *dnas_spare_run;
extern Pgfree *dnas_free_runs;
extern s32 dnas_heap_lock;
extern s32 dnas_malloc_calls;
extern char *dnas_heap_caller_name;
extern s32 dnas_heap_depth;
extern s32 dnas_zero_size_returns_null;
extern s32 dnas_report_out_of_memory;
extern u32 func_003F97C0(u32 size);
extern s32 func_00126BE0(s32);
extern s32 func_00126BC0(s32);
extern s32 dnas_free_calls;
extern s32 dnas_realloc_calls;

/* The allocator's reports, of errors and of warnings: both do nothing in this build. */
void wrterror(char *message)
{
}

/* Receives the allocator's warning messages and does nothing. */
void wrtwarning(char *message)
{
}

/* Allocate size bytes as a chunk up to half a page or a page run above that. Return
 * null on failure. */
void *imalloc(u32 size) {
    void *allocation;

    if (dnas_heap_halted != 0) {
        for (;;) {
        }
    }
    if (size + dnas_page_size < size) {
        allocation = 0;
    } else if (size <= dnas_page_size >> 1) {
        allocation = func_003F99D0(size);
    } else {
        allocation = (void *)func_003F97C0(size);
    }
    if (dnas_report_alloc_failure != 0 && allocation == 0) {
        DNAS_BEGIN(func_003F9D50, 0, func_003FBE88);
        wrterror(DNAS_STRING("allocation failed."));
        DNAS_END_ONCE(func_003F9D50, 0);
    }
    if (dnas_zero_new_blocks != 0 && allocation != 0) {
        libc_memset(allocation, 0, size);
    }
    return allocation;
}

/* Resize ptr to size bytes, copying the retained data if it moves. Return the
 * resulting address or null on failure. */
void *irealloc(void *ptr, u32 size) {
    void *new_block;
    u32 old_size;
    u32 page_index;
    s32 *page_entry;
    u32 i;

    if (dnas_heap_halted != 0) {
        for (;;) {
        }
    }
    page_index = (((u32)ptr + dnas_page_adjustment[0]) >> dnas_page_shift[0]) - dnas_first_page_bias[0];
    DNAS_BEGIN(func_003F9EF0, 0, func_003FBE88);
    if (page_index < dnas_page_shift[0]) {
        wrtwarning(DNAS_STRING("junk pointer, too low to make sense."));
        return 0;
    }
    if (page_index > dnas_last_page_index[0]) {
        wrtwarning(DNAS_STRING("junk pointer, too high to make sense."));
        return 0;
    }
    DNAS_END_ONCE(func_003F9EF0, 0);
    page_entry = &dnas_page_directory[page_index];
    if (*page_entry == 2) {
        if (((u32)ptr + dnas_page_adjustment[0]) & dnas_page_mask) {
            DNAS_BEGIN(func_003F9EF0, 1, func_003FBE88);
            wrtwarning(DNAS_STRING("modified (page-) pointer."));
            DNAS_END_ONCE(func_003F9EF0, 1);
            return 0;
        }
        for (old_size = dnas_page_size, page_entry++; *page_entry == 3; page_entry++) {
            old_size += dnas_page_size;
        }
        if (!dnas_heap_always_move && size <= old_size && size > old_size - dnas_page_size) {
            return ptr;
        }
    } else if ((u32)*page_entry >= 4) {
        ChunkPage *info = (ChunkPage *)*page_entry;
        if (((u32)ptr + dnas_page_adjustment[0]) & (info->size - 1)) {
            DNAS_BEGIN(func_003F9EF0, 2, func_003FBE88);
            wrtwarning(DNAS_STRING("modified (page-) pointer."));
            DNAS_END_ONCE(func_003F9EF0, 2);
            return 0;
        }
        i = (((u32)ptr + dnas_page_adjustment[0]) & dnas_page_mask) >> info->shift;
        if (info->bitmap[i / 32] & (1 << (i % 32))) {
            DNAS_BEGIN(func_003F9EF0, 3, func_003FBE88);
            wrtwarning(DNAS_STRING("chunk is already free."));
            DNAS_END_ONCE(func_003F9EF0, 3);
            return 0;
        }
        old_size = info->size;
        if (!dnas_heap_always_move && size < old_size && (size > old_size / 2 || old_size == 16)) {
            return ptr;
        }
    } else {
        DNAS_BEGIN(func_003F9EF0, 4, func_003FBE88);
        wrtwarning(DNAS_STRING("pointer to wrong page."));
        DNAS_END_ONCE(func_003F9EF0, 4);
        return 0;
    }
    new_block = imalloc(size);
    if (new_block) {
        if (!size || !old_size)
            ;
        else if (old_size < size)
            libc_memcpy(new_block, ptr, old_size);
        else
            libc_memcpy(new_block, ptr, size);
        dnas_heap_release((FreeRun *)ptr);
    }
    return new_block;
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
        wrtwarning(DNAS_STRING("page is already free."));
        DNAS_END_ONCE(func_003FA5F0, 1);
        return;
    }
    if ((u32)info != 2) {
        DNAS_BEGIN(func_003FA5F0, 2, func_003FBE88);
        wrtwarning(DNAS_STRING("pointer to wrong page."));
        DNAS_END_ONCE(func_003FA5F0, 2);
        return;
    }
    if (((u32)ptr + dnas_page_adjustment[0]) & dnas_page_mask) {
        DNAS_BEGIN(func_003FA5F0, 3, func_003FBE88);
        wrtwarning(DNAS_STRING("modified (page-) pointer."));
        DNAS_END_ONCE(func_003FA5F0, 3);
        return;
    }
    dnas_page_directory[index] = 1;
    for (i = 1; dnas_page_directory[index + i] == 3; i++) {
        dnas_page_directory[index + i] = 1;
    }
    dnas_pages_used -= i;
    dnas_bytes_used -= i * dnas_page_size;
    l = i << dnas_page_shift[0];
    if (dnas_poison_freed) {
        libc_memset(ptr, 0xD0, l);
    }
    tail = (u8 *)ptr + l;
    if (!dnas_spare_run) {
        dnas_spare_run = imalloc(sizeof *pt);
    }
    dnas_spare_run->page = ptr;
    dnas_spare_run->end = tail;
    dnas_spare_run->size = l;
    if (!dnas_free_runs) {
        dnas_spare_run->next = dnas_free_runs;
        dnas_spare_run->prev = (Pgfree *)&dnas_free_runs;
        dnas_free_runs = dnas_spare_run;
        pf = dnas_spare_run;
        dnas_spare_run = 0;
    } else {
        tail = (u8 *)ptr + l;
        for (pf = dnas_free_runs; pf->end < (void *)ptr && pf->next; pf = pf->next)
            ;
        if (pf->page > tail) {
            dnas_spare_run->next = pf;
            dnas_spare_run->prev = pf->prev;
            pf->prev = dnas_spare_run;
            dnas_spare_run->prev->next = dnas_spare_run;
            pf = dnas_spare_run;
            dnas_spare_run = 0;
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
            dnas_spare_run->next = 0;
            dnas_spare_run->prev = pf;
            pf->next = dnas_spare_run;
            pf = dnas_spare_run;
            dnas_spare_run = 0;
        } else {
            DNAS_BEGIN(func_003FA5F0, 4, func_003FBE88);
            wrterror(DNAS_STRING("freelist is destroyed."));
            DNAS_END_ONCE(func_003FA5F0, 4);
        }
    }
    if (pt) {
        dnas_heap_release((FreeRun *)pt);
    }
}

/* Return ptr to the bitmap for its page at index. Release the page when
 * every chunk is free. */
static __inline__ void free_bytes(FreeRun *ptr, u32 index, ChunkPage *info)
{
    u32 i;
    ChunkPage **mp;
    void *vp;

    i = (((u32)ptr + dnas_page_adjustment[0]) & dnas_page_mask) >> info->shift;
    if (((u32)ptr + dnas_page_adjustment[0]) & (info->size - 1)) {
        DNAS_BEGIN(func_003FA5F0, 5, func_003FBE88);
        wrtwarning(DNAS_STRING("modified (page-) pointer."));
        DNAS_END_ONCE(func_003FA5F0, 5);
        return;
    }
    if (info->bitmap[i / 32] & (1 << (i % 32))) {
        DNAS_BEGIN(func_003FA5F0, 6, func_003FBE88);
        wrtwarning(DNAS_STRING("page is already free."));
        DNAS_END_ONCE(func_003FA5F0, 6);
        return;
    }
    if (dnas_poison_freed) {
        libc_memset(ptr, 0xD0, info->size);
    }
    info->bitmap[i / 32] |= 1 << (i % 32);
    info->free++;
    dnas_bytes_used -= info->size;
    mp = (ChunkPage **)dnas_page_directory + info->shift;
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
    dnas_page_directory[index] = 2;
    vp = (void *)info->base;
    if (vp != (void *)info) {
        dnas_heap_release((FreeRun *)info);
    }
    dnas_bytes_used += dnas_page_size;
    dnas_heap_release((FreeRun *)vp);
}

/* Validate ptr against the page directory and return its chunk or page run to
 * the arena. */
void dnas_heap_release(FreeRun *ptr) {
    ChunkPage *info;
    u32 index;

    if (!ptr) {
        return;
    }
    DNAS_BEGIN(func_003FA5F0, 0, func_003FBE88);
    if (!dnas_heap_users) {
        wrtwarning(DNAS_STRING("malloc() has never been called."));
        return;
    }
    if (dnas_heap_halted) {
        return;
    }
    index = (((u32)ptr + dnas_page_adjustment[0]) >> dnas_page_shift[0]) - dnas_first_page_bias[0];
    if (index < dnas_page_shift[0]) {
        wrtwarning(DNAS_STRING("junk pointer, too low to make sense."));
        return;
    }
    if (index > dnas_last_page_index[0]) {
        wrtwarning(DNAS_STRING("junk pointer, too high to make sense."));
        return;
    }
    DNAS_END_ONCE(func_003FA5F0, 0);
    info = (ChunkPage *)dnas_page_directory[index];
    if ((u32)info < 4) {
        free_pages(ptr, index, info);
    } else {
        free_bytes(ptr, index, info);
    }
    return;
}

/* Allocate size bytes under the DNAS heap lock. Return null for failure,
 * recursion or an inactive heap. */
void *_sce_dnas_malloc(u32 size) {
    void *allocation;
    s32 old_depth;
    char *caller_name;

    DNAS_BEGIN(func_003FB530, 0, func_003FBE88);
    func_00126BE0(dnas_heap_lock);
    dnas_malloc_calls++;
    caller_name = DNAS_STRING(" in _sce_dnas_malloc():");
    dnas_heap_caller_name = caller_name;
    old_depth = dnas_heap_depth;
    if (++dnas_heap_depth != 1) {
        wrtwarning(DNAS_STRING("recursive call."));
        dnas_heap_depth = old_depth;
        goto fail;
    }
    if (dnas_heap_users == 0) {
        wrtwarning(DNAS_STRING("call _sce_dnas_malloc_init() first."));
        goto fail;
    }
    DNAS_END_ONCE(func_003FB530, 0);
    if (dnas_zero_size_returns_null != 0 && size == 0) {
        allocation = 0;
    } else {
        allocation = imalloc(size);
    }
    dnas_heap_depth--;
    do { func_00126BC0(dnas_heap_lock); } while (0);
    if (allocation == 0 && (size != 0 || dnas_zero_size_returns_null == 0) && dnas_report_out_of_memory != 0) {
        DNAS_BEGIN(func_003FB530, 1, func_003FBE88);
        wrterror(DNAS_STRING("out of memory."));
        DNAS_END_ONCE(func_003FB530, 1);
    }
    return allocation;
fail:
    do { func_00126BC0(dnas_heap_lock); } while (0);
    return 0;
}

/* Release ptr under the heap lock after checking initialization and recursion. */
void _sce_dnas_free(FreeRun *ptr) {
    s32 old_depth;
    char *caller_name;

    DNAS_BEGIN(func_003FB868, 0, func_003FBE88);
    func_00126BE0(dnas_heap_lock);
    dnas_free_calls++;
    caller_name = DNAS_STRING(" in _sce_dnas_free():");
    dnas_heap_caller_name = caller_name;
    old_depth = dnas_heap_depth;
    if (++dnas_heap_depth != 1) {
        wrtwarning(DNAS_STRING("recursive call."));
        dnas_heap_depth = old_depth;
        goto out;
    }
    dnas_heap_release(ptr);
    dnas_heap_depth--;
    DNAS_END_ONCE(func_003FB868, 0);
out:
    do { func_00126BC0(dnas_heap_lock); } while (0);
}

/* Resize ptr to size bytes under the heap lock. Return the resulting pointer
 * or null on failure or a configured zero-size free. */
void *_sce_dnas_realloc(void *ptr, u32 size) {
    void *allocation;
    s32 old_depth;
    char *caller_name;

    DNAS_BEGIN(func_003FBA08, 0, func_003FBE88);
    func_00126BE0(dnas_heap_lock);
    dnas_realloc_calls++;
    caller_name = DNAS_STRING(" in _sce_dnas_realloc():");
    dnas_heap_caller_name = caller_name;
    old_depth = dnas_heap_depth;
    if (++dnas_heap_depth != 1) {
        wrtwarning(DNAS_STRING("recursive call."));
        dnas_heap_depth = old_depth;
        goto fail;
    }
    if (ptr != 0 && dnas_heap_users == 0) {
        wrtwarning(DNAS_STRING("malloc() has never been called."));
        ptr = 0;
    }
    if (dnas_heap_users == 0) {
        wrtwarning(DNAS_STRING("call _sce_dnas_malloc_init() first."));
        goto fail;
    }
    DNAS_END_ONCE(func_003FBA08, 0);
    if (dnas_zero_size_returns_null != 0 && size == 0) {
        dnas_heap_release(ptr);
        allocation = 0;
    } else if (ptr == 0) {
        allocation = imalloc(size);
    } else {
        allocation = irealloc(ptr, size);
    }
    dnas_heap_depth--;
    do { func_00126BC0(dnas_heap_lock); } while (0);
    if (allocation == 0 && (size != 0 || dnas_zero_size_returns_null == 0) && dnas_report_out_of_memory != 0) {
        DNAS_BEGIN(func_003FBA08, 1, func_003FBE88);
        wrterror(DNAS_STRING("out of memory."));
        DNAS_END_ONCE(func_003FBA08, 1);
    }
    return allocation;
fail:
    do { func_00126BC0(dnas_heap_lock); } while (0);
    return 0;
}
