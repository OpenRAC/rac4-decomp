/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00123080 (NTSC-U func_00123080, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct { s32 pad0; s32 max_count; s32 initial_count; s32 fc; s32 f10; void *name; } SemaphoreParams;
extern s32 fs_call_sema[];
extern u8 str_sce_stdio_fio_sema[];
extern s32 create_sema(void *);
/* Creates the semaphore that serializes file RPC calls on first use. */
void fs_call_sema_init(void) {
    SemaphoreParams sema_param;
    if (fs_call_sema[0] == -1) {
        sema_param.initial_count = 1;
        sema_param.max_count = 1;
        sema_param.name = str_sce_stdio_fio_sema;
        fs_call_sema[0] = create_sema(&sema_param);
    }
}
