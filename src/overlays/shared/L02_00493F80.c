/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

void guber_proxy_kind_3_node_update();
s32 func_00544188(s32, s32, s32);

/* Calls `guber_proxy_kind_3_node_update`, then func_00544188 with the argument, 1 and -1. */
void func_L02_00493F80(s32 arg0) {
    guber_proxy_kind_3_node_update();
    func_00544188(arg0, 1, -1);
}
