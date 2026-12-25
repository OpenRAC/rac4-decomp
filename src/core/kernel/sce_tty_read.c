/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_001203F0 (NTSC-U func_001203F0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    int f0;
    volatile int f4;
    u8 *f8;
} Type1;
typedef struct {
    u8 pad0[0x18];
    Type1 *f18;
} Type2;
extern Type2 D_001A5C90;
extern void tty_queue_read_advance();

/* Reads up to max_length bytes from the TTY input ring into buf, waiting for data, and stops after a
   newline or carriage return. Returns the number of bytes read. */
int sceTtyRead(char *buf, int max_length)
{
    int i;

    for (i = 0; i < max_length; i++) {
        while (D_001A5C90.f18->f4 == 0) {
        }
        buf[i] = *D_001A5C90.f18->f8;
        tty_queue_read_advance(D_001A5C90.f18);
        if (buf[i] == '\n' || buf[i] == '\r') {
            return i + 1;
        }
    }
    return i;
}
