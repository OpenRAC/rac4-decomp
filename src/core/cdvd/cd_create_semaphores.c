/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012AC40 (NTSC-U func_0012AC40, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    int f0;
    int f4;
    int f8;
    int fC;
    u32 f10;
    u32 f14;
} Type1;
extern volatile int cdvd_callback_semaphore;
extern volatile int cdvd_ncmd_semaphore;
extern volatile int cdvd_scmd_semaphore;
extern volatile int cdvd_disk_ready_semaphore;
extern volatile int cdvd_busy;
extern char D_00194840[];
extern char D_00194850[];
extern char D_00194860[];
extern char D_00194870[];
extern int func_00126BA0();

/* Creates the four disc library semaphores if they do not exist yet and clears the busy flag. */
void cd_create_semaphores(void)
{
    Type1 params;

    if (cdvd_ncmd_semaphore != -1 && cdvd_scmd_semaphore != -1 && cdvd_disk_ready_semaphore != -1) {
        return;
    }
    params.f8 = 1;
    params.f4 = 1;
    params.f14 = (u32)D_00194840;
    cdvd_ncmd_semaphore = func_00126BA0(&params);
    params.f14 = (u32)D_00194850;
    cdvd_scmd_semaphore = func_00126BA0(&params);
    params.f14 = (u32)D_00194860;
    cdvd_disk_ready_semaphore = func_00126BA0(&params);
    params.f14 = (u32)D_00194870;
    params.f8 = 0;
    cdvd_callback_semaphore = func_00126BA0(&params);
    cdvd_busy = 0;
}
