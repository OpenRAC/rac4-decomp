/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern char D_00199F28[];
extern char D_0019A438[];
void func_0011EAA0(char *, s32, char *);
s32 func_01EE0E18(s32, s32, s32);

/* Enter state 0x31 after processing the two-byte response. */
s32 func_01EE0D90__pal(s32 *state, void *payload, s32 length)
{
    if (length != 2)
        func_0011EAA0(D_00199F28, 0x573, D_0019A438);
    if (*(u8 *)((u8 *)payload + 1) == 0) {
        func_01EE0E18((s32)state, 1, 0);
        *state = 0x31;
    } else {
        *state = 0x31;
    }
    return length;
}
