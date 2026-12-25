#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Rec24;

typedef struct {
    s32 unk0;
    s32 unk4;
} Obj;

typedef struct {
    s32 unk0;
    s32 unk4;
    Obj *unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Slot;

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
} Info;

typedef struct {
    u8 pad0[0x34];
    Slot *unk34;
    u8 pad38[0x18];
    s32 unk50;
    s32 unk54;
} Sub;

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[0x4C0];
    Sub unk4C8;
    u8 pad[0x534 - 0x4C8 - 0x58];
} Player;

extern const char *text_get(s32);
extern s32 func_0046B330(s32, s32);
extern s32 func_0046B3B8(s32, s32);
extern void text_format_signed_number(char *, s32, s32);
extern void func_00498C98(void *);
extern s32 ui_id_offset(s32 *, s32);
extern s32 func_004FBFD0(Rec24 *dst, s32 a, s32 b, s32 force);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_element_set_image_index(s32, u32);
extern s32 gui_context_current(void);
extern Info *func_0054A998(s32 arg0);
extern s32 func_0054AB08(s32 arg0, s32 arg1);
extern s32 func_0054AB78(s32 group);

extern s32 D_0021F920[2];
extern s32 challenge_menu_level;
extern s32 arena_menu_page;
extern char D_0030A690[];
extern char D_0030A6C0[];
extern Player D_0030A6F0[];

static inline Slot *current_slot(Sub *sub)
{
    if (sub->unk54 < 0) {
        return NULL;
    }
    return &sub->unk34[sub->unk54];
}

// If the current player's list has entries and its selected slot holds an object, sets the texts and
// visibility of UI elements 0x30, 0x28, 0x20, 0x31, 0x32 and of the two ids in D_0021F920 from that object;
// always sets bit 4 and clears bit 1 of the player's unk4.
void func_004BD128(void) {
    Rec24 buf[2];
    Player *menu;
    Sub *list;
    Obj *item;
    s32 planet;
    s32 *icon_elements;
    Info *challenge;
    s32 id;
    s32 reward_a;
    s32 reward_b;
    s32 icon_count;
    s32 i;

    menu = &D_0030A6F0[gui_context_current()];
    list = &menu->unk4C8;
    if (list->unk50 > 0) {
        item = current_slot(list)->unk8;
        if (item != NULL) {
            planet = func_0054AB78(challenge_menu_level);
            challenge = func_0054A998(func_0054AB08(planet, item->unk4));
            gui_element_set_text(ui_id_offset(&arena_menu_page, 0x30), text_get(challenge->unkC));
            gui_element_set_visible(ui_id_offset(&arena_menu_page, 0x30), 1);
            reward_a = func_0046B330(planet, item->unk4);
            reward_b = func_0046B3B8(planet, item->unk4);
            text_format_signed_number(D_0030A690, reward_a, 0);
            text_format_signed_number(D_0030A6C0, reward_b, 0);
            gui_element_set_text(ui_id_offset(&arena_menu_page, 0x28), D_0030A690);
            gui_element_set_text(ui_id_offset(&arena_menu_page, 0x20), D_0030A6C0);
            id = ui_id_offset(&arena_menu_page, 0x31);
            gui_element_set_text(id, text_get(0x300F));
            id = ui_id_offset(&arena_menu_page, 0x32);
            gui_element_set_text(id, text_get(0x3010));
            gui_element_set_visible(ui_id_offset(&arena_menu_page, 0x28), 1);
            gui_element_set_visible(ui_id_offset(&arena_menu_page, 0x20), 1);
            icon_count = func_004FBFD0(buf, planet, item->unk4, 0);
            icon_elements = D_0021F920;
            for (i = 0; i < 2; i++) {
                func_00498C98(&buf[i]);
                gui_element_set_visible(ui_id_offset(&arena_menu_page, *icon_elements), i < icon_count);
                gui_element_set_image_index(ui_id_offset(&arena_menu_page, *icon_elements), buf[i].unk8);
                gui_element_set_color(ui_id_offset(&arena_menu_page, *icon_elements++), buf[i].unkC);
            }
        }
    }
    menu->unk4 = (menu->unk4 | 4) & ~1;
}
