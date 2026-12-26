/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern char *libc_strncpy(char *, char *, s32);
extern s32 dnas_initialized[];
extern u8 dnas_session[];

/* Copies the stored name and value to the caller's buffers; -11 for bad arguments, -8 when not ready. */
s32 dnas_get_proxy(s32 *out0, char *buf, s32 count, u16 *out1)
{
    u8 *state;
    if (buf == NULL || out1 == NULL || count <= 0) {
        return -0xB;
    }
    if (dnas_initialized[0] == 0) {
        return -8;
    }
    state = dnas_session;
    if (*(s32 *)(state + 0x404) != 0) {
        *out0 = *(s32 *)(state + 0x404);
        libc_strncpy(buf, state + 0x204, count);
        *out1 = *(u16 *)(state + 0x408);
    } else {
        *out0 = 0;
    }
    return 0;
}
