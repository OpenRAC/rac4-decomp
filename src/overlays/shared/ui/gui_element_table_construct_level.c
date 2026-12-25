#include "common.h"
#include "names/levels.h"

void func_00500950(s32);                               /* extern */
void func_L00_006A90B0();                              /* extern */

/* Calls func_L00_006A90B0 on the table, empties the element table with gui_element_table_clear
   and returns it. */
s32 gui_element_table_construct_level(s32 table) {
    func_L00_006A90B0();
    func_00500950(table);
    return table;
}
