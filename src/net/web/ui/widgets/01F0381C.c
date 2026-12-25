/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x1B8];
    s32 f1B8;
};

s32 libc_memset(s32, s32, s32);
s32 web_copy_string(s32, void *, s32);
extern s32 D_0019DF60[];

/* Clears the word at +0x1B8. */
void func_01F0381C(Type1 *self) {
    web_copy_string((void *)((u8 *)self + 0x38), D_0019DF60, 0x40);
    libc_memset((void *)((u8 *)self + 0xB4), 0, 0x100);
    self->f1B8 = 0;
}
