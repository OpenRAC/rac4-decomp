/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

s32 voice_vu_set_mode(s32 mode);

/* Calls `voice_vu_set_mode` with mode and returns 0 on success, else error 0x1815. */
s32 voice_select_vu_mode(s32 mode) {
    return (voice_vu_set_mode(mode) == 0) ? 0 : 0x1815;
}
