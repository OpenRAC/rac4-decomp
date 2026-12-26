/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_00622C00(s32, s32);
s32 func_0069DC90();

/* Sends the current context's menu to page -1, which probably closes the menu. */
void small_gallery_close_all_level(void) {
    func_00622C00(func_0069DC90(), -1);
}
