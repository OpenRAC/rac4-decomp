/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012AC40 (NTSC-U func_0012AC40, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    int f0;
    int max_count;
    int initial_count;
    int fC;
    u32 f10;
    u32 name_address;
} SemaphoreParams;
extern volatile int cdvd_callback_semaphore;
extern volatile int cdvd_ncmd_semaphore;
extern volatile int cdvd_scmd_semaphore;
extern volatile int cdvd_disk_ready_semaphore;
extern volatile int cdvd_busy;
extern char cd_ncmd_semaphore_name[];
extern char cd_scmd_semaphore_name[];
extern char cd_rcmd_semaphore_name[];
extern char str_sce_cd_callback_sema[];
extern int create_sema();

/* Creates the four disc library semaphores if they do not exist yet and clears the busy flag. */
void cd_create_semaphores(void)
{
    SemaphoreParams params;

    if (cdvd_ncmd_semaphore != -1 && cdvd_scmd_semaphore != -1 && cdvd_disk_ready_semaphore != -1) {
        return;
    }
    params.initial_count = 1;
    params.max_count = 1;
    params.name_address = (u32)cd_ncmd_semaphore_name;
    cdvd_ncmd_semaphore = create_sema(&params);
    params.name_address = (u32)cd_scmd_semaphore_name;
    cdvd_scmd_semaphore = create_sema(&params);
    params.name_address = (u32)cd_rcmd_semaphore_name;
    cdvd_disk_ready_semaphore = create_sema(&params);
    params.name_address = (u32)str_sce_cd_callback_sema;
    params.initial_count = 0;
    cdvd_callback_semaphore = create_sema(&params);
    cdvd_busy = 0;
}
