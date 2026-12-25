/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

s32 func_001475D0(s32 mode);

/* Calls func_001475D0 with mode and returns 0 on success, else error 0x1815. */
s32 voice_select_vu_mode(s32 mode) {
    return (func_001475D0(mode) == 0) ? 0 : 0x1815;
}
