/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void assert_fail(void *, s32);
extern void libc_memset(void *, s32, s32);
extern char D_0019E360[];
extern s8 func_01F06A04(s8 *, s32 *);
/* Decodes a string in place with func_01F06A04, one character at a time, and zeroes the bytes
   left over. */
void func_01F06988(s8 *text) {
    s32 read_pos;
    s32 write_pos;
    if (text == NULL) {
        assert_fail(D_0019E360, 0x5D);
    }
    read_pos = 0;
    write_pos = 0;
    do {
        text[write_pos] = func_01F06A04(text, &read_pos);
        write_pos++;
    } while (text[read_pos] != 0);
    libc_memset(text + write_pos, 0, read_pos - write_pos);
}
