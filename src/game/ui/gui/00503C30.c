#include "common.h"
#include "names/game_data.h"

extern void func_0015DB88(s32 *);
extern void *func_005010E0(void);
extern void *func_005011A8(void *, s32);
extern s32 gui_manager[];

/* Returns every event list of a 48-entry table to the manager's second pool, and frees the table
   itself when bit 0 of free_flags is set. */
void func_00503C30(s32 *table, s32 free_flags) {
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
                object = func_005010E0();
            }
            entry = func_005011A8(object, 2);
            i++;
            (*(void (**)(void *, s32))(*(u8 **)entry + 0xC))(entry, *cur);
            *cur = 0;
            cur++;
        } while (i < 0x30 && *cur != 0);
        }
    }
    if (free_flags & 1) func_0015DB88(table);
}
