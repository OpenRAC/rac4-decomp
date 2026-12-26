#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);
extern s32 fs_initialized[];
extern s32 fs_iop_version[];

// Clears a global flag and reinitializes a system with a fixed mode, then returns 0.
s32 fs_reset(void) {
    fs_initialized[0] = 0;
    libc_memset((void *)fs_iop_version, 0, 4);
    return 0;
}
