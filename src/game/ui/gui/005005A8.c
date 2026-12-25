/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_00500B58(s32, s32, s32);

/* Registers element `element` under id element_id in the page's element table. */
void func_005005A8(s32 *page, s32 element, s32 element_id) {
    func_00500B58(*page + 0x1CC, element_id, element);
}
