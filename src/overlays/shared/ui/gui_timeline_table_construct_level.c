#include "common.h"
#include "names/levels.h"

void func_005009B8(s32);                               /* extern */
void func_L00_006A90B0();                              /* extern */

/* Calls func_L00_006A90B0 on the table, empties the 48-entry timeline table with func_005009B8
   and returns it. */
s32 gui_timeline_table_construct_level(s32 table) {
    func_L00_006A90B0();
    func_005009B8(table);
    return table;
}
