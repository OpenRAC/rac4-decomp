/* cflags: -mno-split-addresses */
#include "common.h"

void func_L00_00620600();
s32 func_00622C00(s32, s32);
s32 func_0069DC90();

/* Sets the flag D_0021EEBF and sends the current context's menu to page -1, which probably
   closes the menu. */
void func_L00_00657BD0(void) {
    func_L00_00620600();
    func_00622C00(func_0069DC90(), -1);
}
