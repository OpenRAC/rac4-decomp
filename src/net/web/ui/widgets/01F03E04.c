/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xB4];
    s32 fB4;
    s32 fB8;
};

s32 web_copy_string(s32, void *, s32);
extern s32 D_0019E000[];

/* Clears the words at +0xB4 and +0xB8. */
void func_01F03E04(Type1 *self) {
    web_copy_string((void *)((u8 *)self + 0x38), D_0019E000, 0x40);
    self->fB4 = 0;
    self->fB8 = 0;
}
