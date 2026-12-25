/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_001205B8 (NTSC-U func_001205B8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern int tty_line_length;
extern char tty_line_buffer[];
extern s32 kputs();

/* Appends a character to the debug line buffer and prints the buffer on newline or when it is
   nearly full. */
void deci2Putchar(int ch)
{
    int length;

    if (tty_line_length >= 0x7E) {
        tty_line_length = 0;
        tty_line_buffer[0x7F] = 0;
        kputs(tty_line_buffer);
    }
    length = tty_line_length;
    if (ch == '\n') {
        tty_line_length = 0;
        tty_line_buffer[length] = ch;
        tty_line_buffer[length + 1] = 0;
        kputs(tty_line_buffer);
        return;
    }
    tty_line_length = length + 1;
    tty_line_buffer[length] = ch;
}
