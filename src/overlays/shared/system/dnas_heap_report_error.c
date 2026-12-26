/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* Ported from rac3-decomp's src/levels/39_multiplayer_menu/L39_004B5950.c (GPL-3.0), the same code in both games. One file, because the compiler
 * knows of the functions above in the same file that they do not throw, and that changes the branches
 * after calls to them. */
#include "common.h"
#include "dnas.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);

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

extern u32 heap_page_size;
extern void libc_memset(void *, s32, s32);
extern s32 heap_halted;
extern s32 heap_report_allocation_failures;
extern s32 heap_zero_fill;
extern void *malloc_bytes(u32);
extern u32 heap_page_shift[];
extern u32 heap_address_bias[];
extern u32 heap_first_page_number[];
extern u32 heap_page_mask;
extern s32 *heap_page_directory;
extern void dnas_heap_free(FreeRun *);
extern u32 heap_last_page_index[];
extern s32 heap_always_move;
extern void libc_memcpy(void *, void *, u32);
extern s32 heap_junk_fill;
extern u32 heap_pages_in_use;
extern u32 heap_bytes_in_use;
extern s32 heap_user_count;
extern Pgfree *heap_spare_run_node;
extern Pgfree *heap_free_runs;
extern s32 heap_lock_sema;
extern s32 heap_malloc_call_count;
extern char *heap_error_context;
extern s32 heap_recursion_depth;
extern s32 heap_zero_size_returns_null;
extern s32 heap_report_out_of_memory;
extern u32 malloc_pages(u32 size);
extern s32 wait_sema(s32);
extern s32 signal_sema(s32);
extern s32 heap_free_call_count;
extern s32 heap_realloc_call_count;

/* The allocator's reports, of errors and of warnings: both do nothing in this build. */
void dnas_heap_report_error(char *message)
{
}

void dnas_heap_report_warning(char *message)
{
}

/* Allocate size bytes as a chunk up to half a page or a page run above that. Return
 * null on failure. */
void *dnas_heap_alloc(u32 size) {
    void *allocation;

    if (heap_halted != 0) {
        for (;;) {
        }
    }
    if (size + heap_page_size < size) {
        allocation = 0;
    } else if (size <= heap_page_size >> 1) {
        allocation = malloc_bytes(size);
    } else {
        allocation = (void *)malloc_pages(size);
    }
    if (heap_report_allocation_failures != 0 && allocation == 0) {
        DNAS_BEGIN(func_L00_004F1D68, 0, func_L00_004F9150);
        dnas_heap_report_error(DNAS_STRING("allocation failed."));
        DNAS_END_ONCE(func_L00_004F1D68, 0);
    }
    if (heap_zero_fill != 0 && allocation != 0) {
        libc_memset(allocation, 0, size);
    }
    return allocation;
}

/* Resize ptr to size bytes, copying the retained data if it moves. Return the
 * resulting address or null on failure. */
void *dnas_heap_realloc(void *ptr, u32 size) {
    void *replacement;
    u32 old_size;
    u32 index;
    s32 *directory_entry;
    u32 i;

    if (heap_halted != 0) {
        for (;;) {
        }
    }
    index = (((u32)ptr + heap_address_bias[0]) >> heap_page_shift[0]) - heap_first_page_number[0];
    DNAS_BEGIN(func_L00_004F1F08, 0, func_L00_004F9150);
    if (index < heap_page_shift[0]) {
        dnas_heap_report_warning(DNAS_STRING("junk pointer, too low to make sense."));
        return 0;
    }
    if (index > heap_last_page_index[0]) {
        dnas_heap_report_warning(DNAS_STRING("junk pointer, too high to make sense."));
        return 0;
    }
    DNAS_END_ONCE(func_L00_004F1F08, 0);
    directory_entry = &heap_page_directory[index];
    if (*directory_entry == 2) {
        if (((u32)ptr + heap_address_bias[0]) & heap_page_mask) {
            DNAS_BEGIN(func_L00_004F1F08, 1, func_L00_004F9150);
            dnas_heap_report_warning(DNAS_STRING("modified (page-) pointer."));
            DNAS_END_ONCE(func_L00_004F1F08, 1);
            return 0;
        }
        for (old_size = heap_page_size, directory_entry++; *directory_entry == 3; directory_entry++) {
            old_size += heap_page_size;
        }
        if (!heap_always_move && size <= old_size && size > old_size - heap_page_size) {
            return ptr;
        }
    } else if ((u32)*directory_entry >= 4) {
        ChunkPage *info = (ChunkPage *)*directory_entry;
        if (((u32)ptr + heap_address_bias[0]) & (info->size - 1)) {
            DNAS_BEGIN(func_L00_004F1F08, 2, func_L00_004F9150);
            dnas_heap_report_warning(DNAS_STRING("modified (page-) pointer."));
            DNAS_END_ONCE(func_L00_004F1F08, 2);
            return 0;
        }
        i = (((u32)ptr + heap_address_bias[0]) & heap_page_mask) >> info->shift;
        if (info->bitmap[i / 32] & (1 << (i % 32))) {
            DNAS_BEGIN(func_L00_004F1F08, 3, func_L00_004F9150);
            dnas_heap_report_warning(DNAS_STRING("chunk is already free."));
            DNAS_END_ONCE(func_L00_004F1F08, 3);
            return 0;
        }
        old_size = info->size;
        if (!heap_always_move && size < old_size && (size > old_size / 2 || old_size == 16)) {
            return ptr;
        }
    } else {
        DNAS_BEGIN(func_L00_004F1F08, 4, func_L00_004F9150);
        dnas_heap_report_warning(DNAS_STRING("pointer to wrong page."));
        DNAS_END_ONCE(func_L00_004F1F08, 4);
        return 0;
    }
    replacement = dnas_heap_alloc(size);
    if (replacement) {
        if (!size || !old_size)
            ;
        else if (old_size < size)
            libc_memcpy(replacement, ptr, old_size);
        else
            libc_memcpy(replacement, ptr, size);
        dnas_heap_free((FreeRun *)ptr);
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
        dnas_heap_report_warning(DNAS_STRING("page is already free."));
        DNAS_END_ONCE(func_L00_004F2608, 1);
        return;
    }
    if ((u32)info != 2) {
        DNAS_BEGIN(func_L00_004F2608, 2, func_L00_004F9150);
        dnas_heap_report_warning(DNAS_STRING("pointer to wrong page."));
        DNAS_END_ONCE(func_L00_004F2608, 2);
        return;
    }
    if (((u32)ptr + heap_address_bias[0]) & heap_page_mask) {
        DNAS_BEGIN(func_L00_004F2608, 3, func_L00_004F9150);
        dnas_heap_report_warning(DNAS_STRING("modified (page-) pointer."));
        DNAS_END_ONCE(func_L00_004F2608, 3);
        return;
    }
    heap_page_directory[index] = 1;
    for (i = 1; heap_page_directory[index + i] == 3; i++) {
        heap_page_directory[index + i] = 1;
    }
    heap_pages_in_use -= i;
    heap_bytes_in_use -= i * heap_page_size;
    l = i << heap_page_shift[0];
    if (heap_junk_fill) {
        libc_memset(ptr, 0xD0, l);
    }
    tail = (u8 *)ptr + l;
    if (!heap_spare_run_node) {
        heap_spare_run_node = dnas_heap_alloc(sizeof *pt);
    }
    heap_spare_run_node->page = ptr;
    heap_spare_run_node->end = tail;
    heap_spare_run_node->size = l;
    if (!heap_free_runs) {
        heap_spare_run_node->next = heap_free_runs;
        heap_spare_run_node->prev = (Pgfree *)&heap_free_runs;
        heap_free_runs = heap_spare_run_node;
        pf = heap_spare_run_node;
        heap_spare_run_node = 0;
    } else {
        tail = (u8 *)ptr + l;
        for (pf = heap_free_runs; pf->end < (void *)ptr && pf->next; pf = pf->next)
            ;
        if (pf->page > tail) {
            heap_spare_run_node->next = pf;
            heap_spare_run_node->prev = pf->prev;
            pf->prev = heap_spare_run_node;
            heap_spare_run_node->prev->next = heap_spare_run_node;
            pf = heap_spare_run_node;
            heap_spare_run_node = 0;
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
            heap_spare_run_node->next = 0;
            heap_spare_run_node->prev = pf;
            pf->next = heap_spare_run_node;
            pf = heap_spare_run_node;
            heap_spare_run_node = 0;
        } else {
            DNAS_BEGIN(func_L00_004F2608, 4, func_L00_004F9150);
            dnas_heap_report_error(DNAS_STRING("freelist is destroyed."));
            DNAS_END_ONCE(func_L00_004F2608, 4);
        }
    }
    if (pt) {
        dnas_heap_free((FreeRun *)pt);
    }
}

/* Return ptr to the bitmap for its page at index. Release the page when
 * every chunk is free. */
static __inline__ void free_bytes(FreeRun *ptr, u32 index, ChunkPage *info)
{
    u32 i;
    ChunkPage **mp;
    void *vp;

    i = (((u32)ptr + heap_address_bias[0]) & heap_page_mask) >> info->shift;
    if (((u32)ptr + heap_address_bias[0]) & (info->size - 1)) {
        DNAS_BEGIN(func_L00_004F2608, 5, func_L00_004F9150);
        dnas_heap_report_warning(DNAS_STRING("modified (page-) pointer."));
        DNAS_END_ONCE(func_L00_004F2608, 5);
        return;
    }
    if (info->bitmap[i / 32] & (1 << (i % 32))) {
        DNAS_BEGIN(func_L00_004F2608, 6, func_L00_004F9150);
        dnas_heap_report_warning(DNAS_STRING("page is already free."));
        DNAS_END_ONCE(func_L00_004F2608, 6);
        return;
    }
    if (heap_junk_fill) {
        libc_memset(ptr, 0xD0, info->size);
    }
    info->bitmap[i / 32] |= 1 << (i % 32);
    info->free++;
    heap_bytes_in_use -= info->size;
    mp = (ChunkPage **)heap_page_directory + info->shift;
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
    heap_page_directory[index] = 2;
    vp = (void *)info->base;
    if (vp != (void *)info) {
        dnas_heap_free((FreeRun *)info);
    }
    heap_bytes_in_use += heap_page_size;
    dnas_heap_free((FreeRun *)vp);
}

/* Validate ptr against the page directory and return its chunk or page run to
 * the arena. */
void dnas_heap_free(FreeRun *ptr) {
    ChunkPage *info;
    u32 index;

    if (!ptr) {
        return;
    }
    DNAS_BEGIN(func_L00_004F2608, 0, func_L00_004F9150);
    if (!heap_user_count) {
        dnas_heap_report_warning(DNAS_STRING("malloc() has never been called."));
        return;
    }
    if (heap_halted) {
        return;
    }
    index = (((u32)ptr + heap_address_bias[0]) >> heap_page_shift[0]) - heap_first_page_number[0];
    if (index < heap_page_shift[0]) {
        dnas_heap_report_warning(DNAS_STRING("junk pointer, too low to make sense."));
        return;
    }
    if (index > heap_last_page_index[0]) {
        dnas_heap_report_warning(DNAS_STRING("junk pointer, too high to make sense."));
        return;
    }
    DNAS_END_ONCE(func_L00_004F2608, 0);
    info = (ChunkPage *)heap_page_directory[index];
    if ((u32)info < 4) {
        free_pages(ptr, index, info);
    } else {
        free_bytes(ptr, index, info);
    }
    return;
}

/* Allocate size bytes under the DNAS heap lock. Return null for failure,
 * recursion or an inactive heap. */
void *dnas_malloc(u32 size) {
    void *allocation;
    s32 old;
    char *name;

    DNAS_BEGIN(func_L00_004F3548, 0, func_L00_004F9150);
    wait_sema(heap_lock_sema);
    heap_malloc_call_count++;
    name = DNAS_STRING(" in _sce_dnas_malloc():");
    heap_error_context = name;
    old = heap_recursion_depth;
    if (++heap_recursion_depth != 1) {
        dnas_heap_report_warning(DNAS_STRING("recursive call."));
        heap_recursion_depth = old;
        goto fail;
    }
    if (heap_user_count == 0) {
        dnas_heap_report_warning(DNAS_STRING("call _sce_dnas_malloc_init() first."));
        goto fail;
    }
    DNAS_END_ONCE(func_L00_004F3548, 0);
    if (heap_zero_size_returns_null != 0 && size == 0) {
        allocation = 0;
    } else {
        allocation = dnas_heap_alloc(size);
    }
    heap_recursion_depth--;
    do { signal_sema(heap_lock_sema); } while (0);
    if (allocation == 0 && (size != 0 || heap_zero_size_returns_null == 0) && heap_report_out_of_memory != 0) {
        DNAS_BEGIN(func_L00_004F3548, 1, func_L00_004F9150);
        dnas_heap_report_error(DNAS_STRING("out of memory."));
        DNAS_END_ONCE(func_L00_004F3548, 1);
    }
    return allocation;
fail:
    do { signal_sema(heap_lock_sema); } while (0);
    return 0;
}

/* Release ptr under the heap lock after checking initialization and recursion. */
void dnas_free(FreeRun *ptr) {
    s32 old;
    char *name;

    DNAS_BEGIN(func_L00_004F3880, 0, func_L00_004F9150);
    wait_sema(heap_lock_sema);
    heap_free_call_count++;
    name = DNAS_STRING(" in _sce_dnas_free():");
    heap_error_context = name;
    old = heap_recursion_depth;
    if (++heap_recursion_depth != 1) {
        dnas_heap_report_warning(DNAS_STRING("recursive call."));
        heap_recursion_depth = old;
        goto out;
    }
    dnas_heap_free(ptr);
    heap_recursion_depth--;
    DNAS_END_ONCE(func_L00_004F3880, 0);
out:
    do { signal_sema(heap_lock_sema); } while (0);
}

/* Resize ptr to size bytes under the heap lock. Return the resulting pointer
 * or null on failure or a configured zero-size free. */
void *dnas_realloc(void *ptr, u32 size) {
    void *allocation;
    s32 previous_depth;
    char *name;

    DNAS_BEGIN(func_L00_004F3A20, 0, func_L00_004F9150);
    wait_sema(heap_lock_sema);
    heap_realloc_call_count++;
    name = DNAS_STRING(" in _sce_dnas_realloc():");
    heap_error_context = name;
    previous_depth = heap_recursion_depth;
    if (++heap_recursion_depth != 1) {
        dnas_heap_report_warning(DNAS_STRING("recursive call."));
        heap_recursion_depth = previous_depth;
        goto fail;
    }
    if (ptr != 0 && heap_user_count == 0) {
        dnas_heap_report_warning(DNAS_STRING("malloc() has never been called."));
        ptr = 0;
    }
    if (heap_user_count == 0) {
        dnas_heap_report_warning(DNAS_STRING("call _sce_dnas_malloc_init() first."));
        goto fail;
    }
    DNAS_END_ONCE(func_L00_004F3A20, 0);
    if (heap_zero_size_returns_null != 0 && size == 0) {
        dnas_heap_free(ptr);
        allocation = 0;
    } else if (ptr == 0) {
        allocation = dnas_heap_alloc(size);
    } else {
        allocation = dnas_heap_realloc(ptr, size);
    }
    heap_recursion_depth--;
    do { signal_sema(heap_lock_sema); } while (0);
    if (allocation == 0 && (size != 0 || heap_zero_size_returns_null == 0) && heap_report_out_of_memory != 0) {
        DNAS_BEGIN(func_L00_004F3A20, 1, func_L00_004F9150);
        dnas_heap_report_error(DNAS_STRING("out of memory."));
        DNAS_END_ONCE(func_L00_004F3A20, 1);
    }
    return allocation;
fail:
    do { signal_sema(heap_lock_sema); } while (0);
    return 0;
}
