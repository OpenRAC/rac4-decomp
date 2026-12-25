/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xB8];
    s32 fB8;
};

void web_copy_string(s32, void *, s32);
extern s32 D_0019E078[];

/* Sets the word at +0xB8 to 1. */
void func_01F045E8(Type1 *self) {
    web_copy_string((void *)((u8 *)self + 0x38), D_0019E078, 0x40);
    self->fB8 = 1;
}
