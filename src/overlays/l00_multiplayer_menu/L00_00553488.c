/* cflags: -mno-split-addresses */
#include "menu_node_pool.h"

void func_L00_00553488(MenuNodePool *arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0->count = arg2;
    arg0->capacity = arg3;
    if (arg1 == 0) {
        arg0->ownership = 2;
    } else {
        arg0->ownership = 0;
    }
    arg0->nodes = (MenuNode *)arg1;
}
