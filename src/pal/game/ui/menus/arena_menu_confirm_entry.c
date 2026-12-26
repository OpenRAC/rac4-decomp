#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Item {
    u8 disabled;
    u8 rest1[3];
    s32 id;
} Item;
typedef struct Row {
    u8 prefix[8];
    Item *item;
    u8 rest[12];
} Row;
typedef struct List {
    u8 prefix[0x34];
    Row *rows;
    u8 rest38[0x18];
    s32 count;
    s32 selected;
    u8 rest58[0x14];
} List;
typedef struct State {
    u8 prefix[0x4C8];
    List list;
} State;
typedef struct ItemInfo {
    s32 level;
} ItemInfo;
extern State arena_menus[];
extern s32 challenge_menu_level;
extern s32 current_challenge_index;
extern s32 current_level;
extern s32 gui_context_current_pal(void);
extern s32 challenge_set_level_get(s32 group);
extern s32 challenge_id_get(s32 level, s32 item);
extern ItemInfo *challenge_def_get(s32 index);
extern void ui_play_sound(s32 sound);
extern void arena_menu_accept(void);
extern const char *text_get(s32 label);
extern void arena_menu_prompt_callback(s32 accepted);
extern void ui_message_box_open(s32 context, const char *text, void (*callback)(s32),
                          s32 buttons, s32 f4, s32 f5, s32 f6, f32 timeout);

/* On confirm, checks the selected challenge: plays the error sound if it is locked, or opens a
   message box if it is on another planet, differs from the active one or is otherwise
   unavailable; starts it when nothing is active. */
void arena_menu_confirm_entry(void)
{
    s32 context = gui_context_current_pal();
    State *state = (State *)((u32)arena_menus + (u32)context * sizeof(State));
    List *list = &state->list;
    Row *row;
    Item *item;
    s32 changed;
    s32 level;
    s32 label;

    if (list->count <= 0) {
        return;
    }
    if (list->selected < 0) {
        row = 0;
    } else {
        row = (Row *)((u32)list->rows + (u32)list->selected * sizeof(Row));
    }
    item = row->item;
    if (!item->disabled) {
        {
            ItemInfo *info = challenge_def_get(challenge_id_get(challenge_set_level_get(challenge_menu_level), item->id));
            changed = current_challenge_index != item->id;
            level = challenge_set_level_get(info->level);
        }
        if (level != current_level % 20) {
            ui_play_sound(7);
            label = 0x3056;
        } else if (changed) {
            if (current_challenge_index == -1) {
                arena_menu_accept();
                return;
            }
            ui_play_sound(7);
            label = 0x3057;
        } else {
            ui_play_sound(7);
            label = 0x305B;
        }
        ui_message_box_open(context, text_get(label), arena_menu_prompt_callback,
                      3, 0, 0, 0, -1.0f);
    } else {
        ui_play_sound(4);
    }
}
