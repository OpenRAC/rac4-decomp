#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void gui_element_table_clear(s32);                               /* extern */
void gui_handlers_table_reset_level();                              /* extern */

/* Calls `gui_handlers_table_reset_level` on the table, empties the element table with gui_element_table_clear
   and returns it. */
s32 gui_element_table_construct_level(s32 table) {
    gui_handlers_table_reset_level();
    gui_element_table_clear(table);
    return table;
}
