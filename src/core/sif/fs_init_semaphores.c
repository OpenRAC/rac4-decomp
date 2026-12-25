/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00122A68 (NTSC-U func_00122A68, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct { s32 f0; s32 f4; s32 f8; s32 fc; s32 f10; s32 f14; } Type1;
extern s32 fs_iob_sema[];
extern s32 D_00164734[];
extern char D_00193020[];
extern char D_00193030[];
extern int func_00126BA0();

/* Creates the two semaphores of the file library on first use. */
void fs_init_semaphores(void) {
    Type1 sema_param;
    if (fs_iob_sema[0] == -1) {
        sema_param.f8 = 1;
        sema_param.f14 = (s32)D_00193020;
        sema_param.f4 = 1;
        fs_iob_sema[0] = func_00126BA0(&sema_param);
        sema_param.f14 = (s32)D_00193030;
        D_00164734[0] = func_00126BA0(&sema_param);
    }
}
