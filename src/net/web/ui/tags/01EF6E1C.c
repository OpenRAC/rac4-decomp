/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xB4];
    s32 fB4;
    s32 fB8;
};

void web_copy_string(s32, void *, s32);
extern s32 D_0019CCA8[];

/* Sets a widget's default name, a value of -1 and clears the word at 0xB8. */
void func_01EF6E1C(Type1 *widget) {
    web_copy_string((void *)((u8 *)widget + 0x38), D_0019CCA8, 0x40);
    widget->fB4 = -1;
    widget->fB8 = 0;
}
