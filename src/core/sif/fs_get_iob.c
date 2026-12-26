/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 fs_iob_sema;
extern u8 fs_iob_table[];
extern void fs_init_semaphores(void);
extern s32 wait_sema(s32);
extern s32 signal_sema(s32);

/* Returns the open-file table entry for a descriptor, or NULL if the descriptor is out of range. */
void *fs_get_iob(u32 fd) {
    void *iob;

    fs_init_semaphores();
    wait_sema(fs_iob_sema);
    if (fd >= 0x20U) {
        signal_sema(fs_iob_sema);
        return NULL;
    }
    iob = fs_iob_table + fd * 16;
    signal_sema(fs_iob_sema);
    return iob;
}
