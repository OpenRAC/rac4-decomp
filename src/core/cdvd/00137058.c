/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern int D_00165FD4;
extern int cdvd_callback_semaphore;
extern int cdvd_ncmd_semaphore;
extern int cdvd_scmd_semaphore;
extern int cdvd_disk_ready_semaphore;
extern int D_00166020;

extern int func_00126BB0(int);
extern void func_00126BC0(int);
extern void sif_remove_cmd_handler(int);
extern int disable_interrupts(void);
extern void enable_interrupts(void);

/* Release the four handles and unregister the handler. */
void func_00137058(void)
{
    s32 restore;

    if (D_00165FD4 != 0) {
        do {
            D_00166020 = -1;
        } while (0);
        func_00126BC0(cdvd_callback_semaphore);
    }
    func_00126BB0(cdvd_ncmd_semaphore);
    func_00126BB0(cdvd_scmd_semaphore);
    func_00126BB0(cdvd_disk_ready_semaphore);
    func_00126BB0(cdvd_callback_semaphore);
    restore = disable_interrupts();
    sif_remove_cmd_handler(0x80000012);
    if (restore != 0) {
        enable_interrupts();
    }
}
