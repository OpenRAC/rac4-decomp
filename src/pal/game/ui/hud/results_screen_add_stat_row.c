#include "pal/menu_context.h"
#include "pal/menu_flow.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

/* PAL reconstruction adapted from the retained 004B41F8 attempt. */
typedef struct {
    s32 first, second;
} EntryLabels;

extern EntryLabels D_003D1CB8[];
extern const char *func_0045E850(s32 id);
extern s32 func_00506000(s32 handle, s32 enabled);
extern s32 func_005062D0(u32 handle, const char *text);
extern s32 func_005063C0(s32 handle, u32 value);

/* Appends a stat row with its target value, formatter, sound and label to the results screen and
   draws its initial value. */
void func_004B50C0(s32 value, void (*arg1)(PalMenuFlowEntry *), s32 sound, s32 label_id)
{
    s32 n = results_screen_state.entryCount;
    PalMenuFlowEntry *entry;
    s32 *second;
    s32 *first;
    s32 handle;

    results_screen_state.entryCount = n + 1;
    first = &D_003D1CB8[n].first;
    second = &D_003D1CB8[n].second;
    entry = &results_screen_state.entries[n];
    entry->f4 = value;
    entry->callback = arg1;
    entry->f20 = sound;
    entry->f0 = 0;
    entry->name[0] = 0;
    func_00506000(ui_id_offset(&D_L00_002228D8, *second), 1);
    func_00506000(ui_id_offset(&D_L00_002228D8, *first), 1);
    handle = ui_id_offset(&D_L00_002228D8, *first);
    func_005062D0(handle, func_0045E850(label_id));
    func_005062D0(ui_id_offset(&D_L00_002228D8, *second), results_screen_state.entries[n].name);
    func_005063C0(ui_id_offset(&D_L00_002228D8, *second), 0x80404040U);
    if (entry->callback != NULL)
        entry->callback(entry);
}
