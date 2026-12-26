#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 color;
    s32 unk10;
    s32 unk14;
} RewardIcon;

typedef struct {
    s32 unk0;
    s32 challenge_index;
} ArenaListItem;

typedef struct {
    s32 unk0;
    s32 unk4;
    ArenaListItem *unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} ListRow;

typedef struct {
    u8 pad0[0xC];
    s32 name_text_id;
} ChallengeDef;

typedef struct {
    u8 pad0[0x34];
    ListRow *rows;
    u8 pad38[0x18];
    s32 row_count;
    s32 selected;
} ScrollList;

typedef struct {
    s32 id;
    s32 unk4;
    u8 pad8[0x4C0];
    ScrollList unk4C8;
    u8 pad[0x534 - 0x4C8 - 0x58];
} Player;

extern const char *text_get(s32);
extern s32 challenge_experience_reward(s32, s32);
extern s32 challenge_bolt_reward(s32, s32);
extern void text_format_signed_number(char *, s32, s32);
extern void func_004999D0(void *);
extern s32 ui_id_offset_pal(s32 *, s32);
extern s32 mission_rewards_get_pal(RewardIcon *dst, s32 a, s32 b, s32 force);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_element_set_image_index(s32, u32);
extern s32 gui_context_current_pal(void);
extern ChallengeDef *challenge_def_get(s32 arg0);
extern s32 challenge_id_get(s32 arg0, s32 arg1);
extern s32 challenge_set_level_get(s32 group);

extern s32 arena_menu_detail_icon_ids[2];
extern s32 challenge_menu_level;
extern s32 arena_menu_page_pal;
extern char arena_menu_experience_reward_text[];
extern char arena_menu_bolt_reward_text[];
extern Player arena_menus[];

static inline ListRow *current_slot(ScrollList *sub)
{
    if (sub->selected < 0) {
        return NULL;
    }
    return &sub->rows[sub->selected];
}

// If the current player's list has entries and its selected slot holds an object, sets the texts and
// visibility of UI elements 0x30, 0x28, 0x20, 0x31, 0x32 and of the two ids in `arena_menu_detail_icon_ids` from that object;
// always sets bit 4 and clears bit 1 of the player's unk4.
void arena_menu_show_details(void) {
    RewardIcon buf[2];
    Player *menu;
    ScrollList *list;
    ArenaListItem *item;
    s32 planet;
    s32 *icon_elements;
    ChallengeDef *challenge;
    s32 id;
    s32 reward_a;
    s32 reward_b;
    s32 icon_count;
    s32 i;

    menu = &arena_menus[gui_context_current_pal()];
    list = &menu->unk4C8;
    if (list->row_count > 0) {
        item = current_slot(list)->unk8;
        if (item != NULL) {
            planet = challenge_set_level_get(challenge_menu_level);
            challenge = challenge_def_get(challenge_id_get(planet, item->challenge_index));
            gui_element_set_text(ui_id_offset_pal(&arena_menu_page_pal, 0x30), text_get(challenge->name_text_id));
            gui_element_set_visible(ui_id_offset_pal(&arena_menu_page_pal, 0x30), 1);
            reward_a = challenge_experience_reward(planet, item->challenge_index);
            reward_b = challenge_bolt_reward(planet, item->challenge_index);
            text_format_signed_number(arena_menu_experience_reward_text, reward_a, 0);
            text_format_signed_number(arena_menu_bolt_reward_text, reward_b, 0);
            gui_element_set_text(ui_id_offset_pal(&arena_menu_page_pal, 0x28), arena_menu_experience_reward_text);
            gui_element_set_text(ui_id_offset_pal(&arena_menu_page_pal, 0x20), arena_menu_bolt_reward_text);
            id = ui_id_offset_pal(&arena_menu_page_pal, 0x31);
            gui_element_set_text(id, text_get(0x300F));
            id = ui_id_offset_pal(&arena_menu_page_pal, 0x32);
            gui_element_set_text(id, text_get(0x3010));
            gui_element_set_visible(ui_id_offset_pal(&arena_menu_page_pal, 0x28), 1);
            gui_element_set_visible(ui_id_offset_pal(&arena_menu_page_pal, 0x20), 1);
            icon_count = mission_rewards_get_pal(buf, planet, item->challenge_index, 0);
            icon_elements = arena_menu_detail_icon_ids;
            for (i = 0; i < 2; i++) {
                func_004999D0(&buf[i]);
                gui_element_set_visible(ui_id_offset_pal(&arena_menu_page_pal, *icon_elements), i < icon_count);
                gui_element_set_image_index(ui_id_offset_pal(&arena_menu_page_pal, *icon_elements), buf[i].unk8);
                gui_element_set_color(ui_id_offset_pal(&arena_menu_page_pal, *icon_elements++), buf[i].color);
            }
        }
    }
    menu->unk4 = (menu->unk4 | 4) & ~1;
}
