/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00500950(s32);
s32 func_00510BB8();

/* Constructs and clears an element table and returns it. */
s32 gui_element_table_construct(s32 table) {
    func_00510BB8();
    func_00500950(table);
    return table;
}
