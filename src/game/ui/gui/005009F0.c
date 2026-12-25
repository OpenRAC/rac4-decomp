/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_005009B8(s32);
s32 func_00510BB8();

/* Constructs and clears the page's second, 48-entry table and returns it. */
s32 func_005009F0(s32 table) {
    func_00510BB8();
    func_005009B8(table);
    return table;
}
