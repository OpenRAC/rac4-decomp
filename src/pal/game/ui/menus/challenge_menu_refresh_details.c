#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 f0;
    s32 challenge_index;
} ChallengeRowData;

typedef struct {
    s32 f0;
    s32 f4;
    ChallengeRowData *data;
    s32 fC;
    s32 f10;
    s32 f14;
} UiListRow;

typedef struct {
    u8 pad0[0x34];
    UiListRow *rows;
    u8 pad38[0x18];
    s32 row_count;
    s32 selected_row;
} UiList;

typedef struct {
    u8 pad0[0x10];
    s32 dirty_flags;
    u8 pad14[0xAB4 - 0x14];
    UiList list;
    u8 padB0C[0x20];
    s32 level;
} ChallengeMenu;

typedef struct {
    s32 f0;
    s32 f4;
    s32 image;
    s32 color;
    s32 f10;
    s32 f14;
} RewardDisplay;

extern const char *text_get(s32);
extern s32 challenge_experience_reward(s32, s32);
extern s32 challenge_bolt_reward(s32, s32);
extern void text_format_signed_number(void *, s32, s32);
extern void func_00498C98(void *arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 mission_rewards_get(void *dst, s32 a, s32 b, s32 force);
extern s32 gui_element_set_visible_ntsc(u32, s32);
extern s32 gui_element_set_text_ntsc(s32, u32);
extern s32 gui_element_set_color_ntsc(s32, u32);
extern s32 gui_element_set_image_index_ntsc(u32 id, s32 amount);
extern s32 gui_context_current(void);
extern void *vendor_weapon_level_up(s32 arg0);
extern s32 challenge_id_get_ntsc(s32 arg0, s32 arg1);

extern s32 challenge_menu_detail_icon_ids[2];
extern s32 challenge_menu_widgets;
extern char challenge_menu_reward_experience_text[];
extern char challenge_menu_reward_bolts_text[];
extern ChallengeMenu challenge_menus[];

static inline UiListRow *selectedEntry(UiList *s)
{
    if (s->selected_row < 0)
        return 0;
    return &s->rows[s->selected_row];
}

/* Fills the detail panel for the selected challenge: description, two formatted values and up to
   two reward entries, then clears flag bit 1. */
void challenge_menu_refresh_details(void)
{
    s32 context = gui_context_current();
    ChallengeMenu *menu = &challenge_menus[context];
    RewardDisplay rewards[2];

    UiList *list = &menu->list;

    if (list->row_count > 0) {
        UiListRow *entry;
        ChallengeRowData *data;
        s32 i;
        entry = selectedEntry(list);
        data = entry->data;
        i = 0;
        if (data != 0) {
            s32 *widget_ids = challenge_menu_detail_icon_ids;
            s32 *descriptor;
            s32 a, b, reward_count;
            descriptor = vendor_weapon_level_up(challenge_id_get_ntsc(menu->level, data->challenge_index));
            gui_element_set_text_ntsc(ui_id_offset(&challenge_menu_widgets, 0x30), (u32)text_get(descriptor[3]));
            gui_element_set_visible_ntsc(ui_id_offset(&challenge_menu_widgets, 0x30), 1);
            a = challenge_experience_reward(menu->level, data->challenge_index);
            b = challenge_bolt_reward(menu->level, data->challenge_index);
            text_format_signed_number(challenge_menu_reward_experience_text, a, 0);
            text_format_signed_number(challenge_menu_reward_bolts_text, b, 0);
            gui_element_set_text_ntsc(ui_id_offset(&challenge_menu_widgets, 0x28), (u32)challenge_menu_reward_experience_text);
            gui_element_set_text_ntsc(ui_id_offset(&challenge_menu_widgets, 0x20), (u32)challenge_menu_reward_bolts_text);
            gui_element_set_text_ntsc(ui_id_offset(&challenge_menu_widgets, 0x31), (u32)text_get(0x300F));
            gui_element_set_text_ntsc(ui_id_offset(&challenge_menu_widgets, 0x32), (u32)text_get(0x3010));
            gui_element_set_visible_ntsc(ui_id_offset(&challenge_menu_widgets, 0x28), 1);
            gui_element_set_visible_ntsc(ui_id_offset(&challenge_menu_widgets, 0x20), 1);
            reward_count = mission_rewards_get(rewards, menu->level, data->challenge_index, 0);
            for (i = 0; i < 2; i++) {
                func_00498C98(&rewards[i]);
                gui_element_set_visible_ntsc(ui_id_offset(&challenge_menu_widgets, *widget_ids), i < reward_count);
                gui_element_set_image_index_ntsc(ui_id_offset(&challenge_menu_widgets, *widget_ids), rewards[i].image);
                gui_element_set_color_ntsc(ui_id_offset(&challenge_menu_widgets, *widget_ids), rewards[i].color);
                widget_ids++;
            }
        }
    }
    challenge_menus[context].dirty_flags &= ~2;
}
