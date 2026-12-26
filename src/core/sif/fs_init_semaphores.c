/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00122A68 (NTSC-U func_00122A68, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct { s32 f0; s32 max_count; s32 initial_count; s32 fc; s32 f10; s32 name; } SemaphoreParams;
extern s32 fs_iob_sema[];
extern s32 fs_reply_slot_semaphore[];
extern char str_sce_stdio_iob_sema[];
extern char str_sce_stdio_que_sema[];
extern int create_sema();

/* Creates the two semaphores of the file library on first use. */
void fs_init_semaphores(void) {
    SemaphoreParams sema_param;
    if (fs_iob_sema[0] == -1) {
        sema_param.initial_count = 1;
        sema_param.name = (s32)str_sce_stdio_iob_sema;
        sema_param.max_count = 1;
        fs_iob_sema[0] = create_sema(&sema_param);
        sema_param.name = (s32)str_sce_stdio_que_sema;
        fs_reply_slot_semaphore[0] = create_sema(&sema_param);
    }
}
