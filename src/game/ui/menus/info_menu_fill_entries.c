#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 label;
    s32 entry_id;
} InfoMenuEntry;

extern InfoMenuEntry info_menu_entries[];
extern s32 text_get(s32);

/* Fills the table at `info_menu_entries`: a handle at each even word, a tag after it, the tags counting down from 5 first. */
void info_menu_fill_entries(void) {
    s32 i;

    i = 5;
    do {
        info_menu_entries[i].entry_id = i;
        i -= 1;
    } while (i >= 0);
    info_menu_entries[0].label = text_get(0x322A);
    info_menu_entries[0].entry_id = 0;
    info_menu_entries[1].label = text_get(0x322B);
    info_menu_entries[1].entry_id = 1;
    info_menu_entries[2].label = text_get(0x322C);
    info_menu_entries[2].entry_id = 2;
    info_menu_entries[3].label = text_get(0x322D);
    info_menu_entries[3].entry_id = 3;
    info_menu_entries[4].label = text_get(0x322E);
    info_menu_entries[4].entry_id = 4;
    info_menu_entries[5].label = text_get(0x322F);
    info_menu_entries[5].entry_id = 5;
}
