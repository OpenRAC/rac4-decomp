#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern int popup_queue_push(void *q, int value);
extern int popup_queue_show_next(char *p);
extern s32 tip_menu_row_is_enabled(u8 *arg0);
extern s32 tip_get_popup_id(s32 i);
extern s32 gui_context_current(void);

typedef struct {
    u8 pad0[0x8];
    s32 tip_index;
} TipRowData;

typedef struct {
    u8 pad0[0x8];
    TipRowData *data;
    u8 padC[0xC];
} UiListRow;

typedef struct {
    u8 pad0[0x34];
    UiListRow *rows;
    u8 pad38[0x18];
    s32 row_count;
    s32 selected_row;
    u8 pad58[0x14];
} UiList;

typedef struct {
    u8 pad0[0x210];
    UiList list;
    s32 pending_popup;
} TipMenu;

extern unsigned int tip_seen_bits[];
extern char popup_queue_short[];
extern TipMenu tip_menu_screens_short[];

static inline UiListRow *get_entry(UiList *sub) {
    if (sub->selected_row < 0) {
        return 0;
    }
    return &sub->rows[sub->selected_row];
}

/* Validate the selected list item for the current context, record it if unset in `tip_seen_bits`, and enqueue it. */
void tip_menu_replay_selected(void) {
    s32 ctx;
    TipMenu *slot;
    UiList *list;
    UiListRow *entry;
    TipRowData *tip;
    u32 val;

    ctx = gui_context_current();
    slot = &tip_menu_screens_short[ctx];
    list = &slot->list;
    if (list->row_count <= 0) {
        return;
    }

    entry = get_entry(list);
    tip = entry->data;
    if (tip_menu_row_is_enabled((u8 *)tip) == 0) {
        return;
    }

    val = tip_get_popup_id(tip->tip_index);
    if ((tip_seen_bits[val >> 5] & (1 << (val & 0x1F))) == 0) {
        tip_menu_screens_short[ctx].pending_popup = val;
    }
    popup_queue_push(popup_queue_short, val);
    popup_queue_show_next(popup_queue_short);
}
