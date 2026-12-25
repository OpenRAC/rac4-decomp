/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0013A150 (NTSC-U func_0013A150, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 ksnprintf();
extern s32 mpeg_error();
/* Formats fmt with x into a 256-byte buffer and reports it through mpeg_error. */
void mpeg_error_format(void *player, char *fmt, int value) {
    char message[0x100];
    ksnprintf(message, 0x100, fmt, value);
    mpeg_error(player, message);
}
