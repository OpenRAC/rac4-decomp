#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct {
    char pad[0x30];
    s32 label;
} Data;
typedef struct {
    s32 a, b;
    Data *data;
    char tail[12];
} Item;
typedef struct {
    char pad[0x34];
    Item *items;
    char gap[0x18];
    s32 count, index;
} List;
typedef struct {
    s32 a, b, flags;
    char pad[0x968];
    List list;
    char tail[0x14];
} State;
extern State help_log_screens[];
extern s32 help_log_gui;
extern s32 gui_context_current_pal(void), ui_id_offset_pal(s32 *, s32), gui_element_set_text(s32, const char *), gui_element_set_visible(s32, s32);
extern const char *text_get(s32);
static inline Item *selected(List *l)
{
    if (l->index < 0)
        return 0;
    return l->items + l->index;
}
/* Shows the full text of the selected message, or hides that widget when the list is empty, then
   clears dirty bit 2. */
void help_log_show_message(void)
{
    State *p = help_log_screens + gui_context_current_pal();
    List *list = &p->list;
    if (list->count > 0) {
        Data *d = selected(list)->data;
        s32 handle = ui_id_offset_pal(&help_log_gui, 0xD);
        gui_element_set_text(handle, text_get(d->label));
        gui_element_set_visible(ui_id_offset_pal(&help_log_gui, 0xD), 1);
    } else
        gui_element_set_visible(ui_id_offset_pal(&help_log_gui, 0xD), 0);
    p->flags &= ~2;
}
