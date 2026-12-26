#include "pal/menu_context.h"
#include "pal/menu_flow.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

/* PAL reconstruction adapted from the retained 004B41F8 attempt. */
typedef struct {
    s32 first, second;
} EntryLabels;

extern EntryLabels results_screen_stat_rows[];
extern const char *text_get(s32 id);
extern s32 gui_element_set_visible(s32 handle, s32 enabled);
extern s32 gui_element_set_text(u32 handle, const char *text);
extern s32 gui_element_set_color(s32 handle, u32 value);

/* Appends a stat row with its target value, formatter, sound and label to the results screen and
   draws its initial value. */
void results_screen_add_stat_row(s32 value, void (*arg1)(PalMenuFlowEntry *), s32 sound, s32 label_id)
{
    s32 n = results_screen_state.entryCount;
    PalMenuFlowEntry *entry;
    s32 *second;
    s32 *first;
    s32 handle;

    results_screen_state.entryCount = n + 1;
    first = &results_screen_stat_rows[n].first;
    second = &results_screen_stat_rows[n].second;
    entry = &results_screen_state.entries[n];
    entry->f4 = value;
    entry->callback = arg1;
    entry->f20 = sound;
    entry->f0 = 0;
    entry->name[0] = 0;
    gui_element_set_visible(ui_id_offset(&D_L00_002228D8, *second), 1);
    gui_element_set_visible(ui_id_offset(&D_L00_002228D8, *first), 1);
    handle = ui_id_offset(&D_L00_002228D8, *first);
    gui_element_set_text(handle, text_get(label_id));
    gui_element_set_text(ui_id_offset(&D_L00_002228D8, *second), results_screen_state.entries[n].name);
    gui_element_set_color(ui_id_offset(&D_L00_002228D8, *second), 0x80404040U);
    if (entry->callback != NULL)
        entry->callback(entry);
}
