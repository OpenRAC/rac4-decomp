/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00120668 (NTSC-U func_00120668, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 kputchar(s32);
/* Outputs a character on the serial console, turning a newline into carriage return plus
   newline. */
void serialPutchar(s32 ch) {
    if (ch == '\n') {
        kputchar('\r');
        kputchar('\n');
    } else {
        kputchar(ch);
    }
}
