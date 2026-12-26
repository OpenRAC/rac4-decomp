#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void gui_timeline_table_clear(s32);                               /* extern */
void gui_handlers_table_reset_level();                              /* extern */

/* Calls `gui_handlers_table_reset_level` on the table, empties the 48-entry timeline table with `gui_timeline_table_clear`
   and returns it. */
s32 gui_timeline_table_construct_level(s32 table) {
    gui_handlers_table_reset_level();
    gui_timeline_table_clear(table);
    return table;
}
