#include "common.h"
#include "names/game.h"
typedef struct {
    s32 mode, flags;
    char rest[0x160];
} State;
extern State D_00322FC8[];
extern s32 gui_context_current(void);
typedef struct {
    u8 enabled;
    u8 pad[0x23];
} MenuEntry;

extern void func_004A1170(void *arg0);
extern void ui_list_set_selected(void *, s32);
extern void ui_list_insert_row(void *, void *, s32);
extern void func_004DC2C8(void);
extern s32 func_004DC7D8(void);
extern MenuEntry D_00323130[];

/* Rebuild the list from enabled templates, select an entry, and request a refresh. */
void func_004DC200(void)
{
    State *state;
    u8 *base;
    MenuEntry *entry;
    MenuEntry *end;
    u8 *list;

    state = D_00322FC8 + gui_context_current();
    base = (u8 *)state;
    func_004DC2C8();
    func_004A1170(base + 0xE4);
    entry = D_00323130;
    end = entry + 9;
    do {
        if (entry->enabled != 0)
            ui_list_insert_row(base + 0xE4, entry, -1);
        list = base + 0xE4;
        entry++;
    } while ((s32)entry < (s32)end);

    if (*(s32 *)(list + 0x50) > 0) {
        ui_list_set_selected(list, func_004DC7D8());
    }
    state->flags = (state->flags | 2) & ~1;
}
