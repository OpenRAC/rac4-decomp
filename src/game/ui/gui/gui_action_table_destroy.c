#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void func_0015DB88(s32 *);
extern void *gui_manager_init(void);
extern void *gui_manager_get_heap(void *, s32);
extern s32 gui_manager[];

/* Returns every event list of a 48-entry table to the manager's second pool, and frees the table
   itself when bit 0 of free_flags is set. */
void gui_action_table_destroy(s32 *table, s32 free_flags) {
    s32 i;
    s32 *cur;
    u8 *object;
    u8 *entry;

    if (table != 0) {
        i = 0;
        if (*table != 0) {
        cur = table;
        do {
            if (gui_manager[1] != 0) {
                object = (u8 *)gui_manager;
            } else {
                object = gui_manager_init();
            }
            entry = gui_manager_get_heap(object, 2);
            i++;
            (*(void (**)(void *, s32))(*(u8 **)entry + 0xC))(entry, *cur);
            *cur = 0;
            cur++;
        } while (i < 0x30 && *cur != 0);
        }
    }
    if (free_flags & 1) func_0015DB88(table);
}
