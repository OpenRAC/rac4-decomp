#include "common.h"
#include "names/core.h"
#include "names/levels.h"

s32 libc_sprintf(s32, void *, s32, s32);
extern s32 D_00221900_[];
#define D_00221900 (D_00221900_[0])

/* Formats a number of seconds as minutes and remaining seconds into the buffer. */
void stats_format_time(s32 seconds, s32 out) {
    libc_sprintf(out, &D_00221900, seconds / 60, seconds % 60);
}
