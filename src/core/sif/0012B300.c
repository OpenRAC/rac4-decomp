#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);
extern s32 fs_initialized[];
extern s32 D_001A9268[];

// Clears a global flag and reinitializes a system with a fixed mode, then returns 0.
s32 func_0012B300(void) {
    fs_initialized[0] = 0;
    libc_memset((void *)D_001A9268, 0, 4);
    return 0;
}
