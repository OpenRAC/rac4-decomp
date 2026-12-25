/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00122AE0 (NTSC-U func_00122AE0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 func_00126BC0();
extern s32 fs_init_semaphores();
extern s32 fs_iob_sema;
extern s32 func_00126BE0(s32);
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } Type1;
extern Type1 fs_iob_table[32];
/* Claims a free entry of the 32-entry open-file table under its semaphore. Returns 0 if the
   table is full. */
void *fs_new_iob(void) {
    Type1 *iob;
    fs_init_semaphores();
    func_00126BE0(fs_iob_sema);
    for (iob = fs_iob_table; iob < &fs_iob_table[32]; iob++) {
        if (iob->x4 == 0) {
            iob->x4 = 0x10000000;
            func_00126BC0(fs_iob_sema);
            return iob;
        }
    }
    func_00126BC0(fs_iob_sema);
    return 0;
}
