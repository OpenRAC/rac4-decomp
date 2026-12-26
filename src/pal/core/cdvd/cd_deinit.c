/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern int D_00166054;
extern int cdvd_callback_semaphore;
extern int cdvd_ncmd_semaphore;
extern int cdvd_scmd_semaphore;
extern int cdvd_disk_ready_semaphore;
extern int cd_running_ncmd;

extern int delete_sema(int);
extern void signal_sema(int);
extern void sif_remove_cmd_handler(int);
extern int disable_interrupts(void);
extern void enable_interrupts(void);

/* Release the four handles and unregister the handler. */
void cd_deinit(void)
{
    s32 restore;

    if (D_00166054 != 0) {
        do {
            cd_running_ncmd = -1;
        } while (0);
        signal_sema(cdvd_callback_semaphore);
    }
    delete_sema(cdvd_ncmd_semaphore);
    delete_sema(cdvd_scmd_semaphore);
    delete_sema(cdvd_disk_ready_semaphore);
    delete_sema(cdvd_callback_semaphore);
    restore = disable_interrupts();
    sif_remove_cmd_handler(0x80000012);
    if (restore != 0) {
        enable_interrupts();
    }
}
