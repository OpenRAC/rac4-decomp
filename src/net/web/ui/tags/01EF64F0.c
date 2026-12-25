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
extern s32 D_0019CB08[];

/* Sets a widget's default name and clears its two extra words. */
void func_01EF64F0(Type1 *widget) {
    web_copy_string((void *)((u8 *)widget + 0x38), D_0019CB08, 0x40);
    widget->fB4 = 0;
    widget->fB8 = 0;
}
