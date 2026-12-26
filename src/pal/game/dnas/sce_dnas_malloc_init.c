/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004B7418. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern u32 dnas_heap_limit[];
extern u32 dnas_heap_break[];
extern u32 dnas_page_shift[];
extern u32 dnas_page_adjustment[];
extern u32 dnas_first_page_bias[];
extern u32 dnas_page_slots[];

typedef struct S_004B59D8 {
    struct S_004B59D8 *next;
    struct S_004B59D8 *prev;
    u32 addr;
    u32 pad;
    u32 size;
} S_004B59D8;

extern u32 dnas_page_mask;
extern S_004B59D8 *dnas_free_runs;
extern s32 *dnas_page_directory;
extern s32 dnas_poison_freed;
extern u32 dnas_pages_used;
extern u32 dnas_malloc_peak_bytes;
extern u32 dnas_malloc_peak_pages;
extern u32 dnas_page_size;
extern u32 dnas_bytes_used;
extern S_004B59D8 *dnas_spare_run;
extern void libc_memset(void *, s32, s32);
extern s32 dnas_heap_halted;
extern s32 dnas_zero_new_blocks;
extern u32 dnas_last_page_index[];

typedef struct SemaphoreParams {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    void *name;
} SemaphoreParams;

extern s32 dnas_heap_users;
extern u32 D_003CB994;
extern s32 dnas_heap_lock;
extern s32 dnas_malloc_calls;
extern s32 dnas_realloc_calls;
extern s32 dnas_free_calls;
extern u8 dnas_heap_memory[];
extern s32 dnas_heap_always_move;
extern u32 dnas_heap_base;
extern u8 str_sce_dnas2_inst_sema0[];
extern s32 create_sema(SemaphoreParams *);
typedef void *(*memset)(void *, s32, s32);
extern void *imalloc(u32);

/* Initializes the library's private heap on the first call and counts later calls: clears the
   static arena, sets 4 KB pages, builds the page directory and creates the semaphore. Returns 0,
   or -1 when the semaphore cannot be created. */
s32 _sce_dnas_malloc_init(void)
{
    SemaphoreParams semaphore_params;
    s32 directory_size;
    s32 semaphore_id;
    u32 first_page;

    if (dnas_heap_users != 0) {
        dnas_heap_users++;
        return 0;
    }
    ((memset)libc_memset)(dnas_heap_memory, 0, 0x5E800);
    ((memset)libc_memset)(&dnas_free_runs, 0, 0x14);
    dnas_last_page_index[0] = 0;
    D_003CB994 = 0x10;
    dnas_heap_halted = 0;
    dnas_page_size = 0x1000;
    dnas_page_mask = 0xFFF;
    for (dnas_page_shift[0] = 0; (1L << dnas_page_shift[0]) != dnas_page_size; dnas_page_shift[0]++) {
    }
    dnas_heap_base = (u32)dnas_heap_memory;
    dnas_heap_limit[0] = (u32)dnas_heap_memory + 0x5E800;
    dnas_heap_break[0] = (u32)dnas_heap_memory;
    if (dnas_zero_new_blocks != 0) {
        dnas_poison_freed = 1;
    }
    if (dnas_poison_freed != 0) {
        dnas_heap_always_move = 1;
    }
    dnas_page_directory = (s32 *)dnas_heap_base;
    directory_size = (u32)(0x5E800 >> dnas_page_shift[0]) / (dnas_page_size >> 2) + 1;
    ((memset)libc_memset)((void *)dnas_heap_base, 0, directory_size * dnas_page_size);
    directory_size *= dnas_page_size;
    dnas_heap_break[0] += directory_size;
    first_page = (dnas_heap_break[0] + dnas_page_mask) & ~dnas_page_mask;
    dnas_page_adjustment[0] = first_page - dnas_heap_break[0];
    dnas_first_page_bias[0] = (first_page >> dnas_page_shift[0]) - dnas_page_shift[0];
    dnas_page_slots[0] = (u32)directory_size >> 2;
    if (D_003CB994 == 0) {
        D_003CB994 = 1;
    }
    D_003CB994 <<= dnas_page_shift[0];
    dnas_spare_run = imalloc(0x14);
    ((memset)libc_memset)(&semaphore_params, 0, 0x18);
    semaphore_params.f8 = 1;
    semaphore_params.f4 = 1;
    semaphore_params.name = str_sce_dnas2_inst_sema0;
    semaphore_id = create_sema(&semaphore_params);
    dnas_heap_lock = semaphore_id;
    if (semaphore_id < 0) {
        return -1;
    }
    dnas_heap_users++;
    dnas_malloc_calls = 0;
    dnas_realloc_calls = 0;
    dnas_free_calls = 0;
    dnas_pages_used = 0;
    dnas_bytes_used = 0;
    dnas_malloc_peak_bytes = 0;
    dnas_malloc_peak_pages = 0;
    return 0;
}
