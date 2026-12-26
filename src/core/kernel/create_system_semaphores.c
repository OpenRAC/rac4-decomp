/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00124988 (NTSC-U func_00124988, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct { s32 pad0; s32 max_count; s32 initial_count; s32 fc; s32 f10; void *name_address; s32 f18; s32 f1C; s32 f20; s32 second_max_count; s32 second_initial_count; s32 f2C; s32 f30; void *second_name_address; } SemaphoreParamPair;
extern s32 libc_malloc_lock_sema_full[];
extern s32 D_00164DB4[];
extern u8 str_sce_kernel_libc[];
extern u8 str_sce_kernel_libc_eh[];
extern s32 create_sema(void *);
/* Creates two binary system semaphores and stores their ids. */
void create_system_semaphores(void) {
    SemaphoreParamPair params;
    params.max_count = 1;
    params.initial_count = 1;
    params.name_address = str_sce_kernel_libc;
    params.second_max_count = 1;
    params.second_initial_count = 1;
    params.second_name_address = str_sce_kernel_libc_eh;
    libc_malloc_lock_sema_full[0] = create_sema(&params);
    D_00164DB4[0] = create_sema((u8 *)&params + 0x20);
}
