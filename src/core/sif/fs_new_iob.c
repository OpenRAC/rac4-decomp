/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00122AE0 (NTSC-U func_00122AE0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 signal_sema();
extern s32 fs_init_semaphores();
extern s32 fs_iob_sema;
extern s32 wait_sema(s32);
typedef struct { s32 x0; s32 flags; s32 x8; s32 xC; } OpenFile;
extern OpenFile fs_iob_table[32];
/* Claims a free entry of the 32-entry open-file table under its semaphore. Returns 0 if the
   table is full. */
void *fs_new_iob(void) {
    OpenFile *iob;
    fs_init_semaphores();
    wait_sema(fs_iob_sema);
    for (iob = fs_iob_table; iob < &fs_iob_table[32]; iob++) {
        if (iob->flags == 0) {
            iob->flags = 0x10000000;
            signal_sema(fs_iob_sema);
            return iob;
        }
    }
    signal_sema(fs_iob_sema);
    return 0;
}
