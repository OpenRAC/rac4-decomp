#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 bolts;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 pad10[0x11];
    u8 unk21;
    u8 unk22;
    u8 unk23;
    u8 unk24;
    u8 unk25;
    u8 pad26[0x10];
    s16 unk36;
} PlayerProgress;

extern s32 libc_sprintf(char *arg0, char *arg1, ...);
extern s32 text_get(s32);
extern void text_format_signed_number(void *, s32, s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void *mission_rewards_find(s32, s32);
extern s32 gui_element_set_text(s32, void *);
extern void gui_element_set_color(s32, u32);

extern PlayerProgress player_progress[];
extern char arena_menu_total_format[];
extern s32 arena_menu_page;
extern char arena_menu_first_points_text[];
extern char arena_menu_second_points_text[];

char arena_menu_first_total_text[8] = {0};
char arena_menu_second_total_text[8] = {0};
char arena_menu_third_total_text[8] = {0};
char arena_menu_fourth_total_text[8] = {0};

/* Writes the player's two point totals, the selected item's name and four counts into the header
   of the challenge screen. */
void arena_menu_show_totals(void) {
    s32 name_text;
    s32 element;

    text_format_signed_number(arena_menu_first_points_text, player_progress[0].unkC, 0);
    text_format_signed_number(arena_menu_second_points_text, player_progress[0].bolts, 0);
    gui_element_set_text(ui_id_offset(&arena_menu_page, 0x26), arena_menu_first_points_text);
    gui_element_set_text(ui_id_offset(&arena_menu_page, 0x24), arena_menu_second_points_text);
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x26), 0x80808080);
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x24), 0x80808080);
    name_text = *(s32 *)((char *)mission_rewards_find(5, player_progress[0].unk36) + 0x14);
    element = ui_id_offset(&arena_menu_page, 0x2A);
    gui_element_set_text(element, (void *)text_get(name_text));
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x2A), 0x80808080);
    libc_sprintf(arena_menu_first_total_text, arena_menu_total_format, player_progress[0].unk23);
    libc_sprintf(arena_menu_second_total_text, arena_menu_total_format, player_progress[0].unk21);
    libc_sprintf(arena_menu_third_total_text, arena_menu_total_format, player_progress[0].unk24);
    libc_sprintf(arena_menu_fourth_total_text, arena_menu_total_format, player_progress[0].unk25);
    gui_element_set_text(ui_id_offset(&arena_menu_page, 0x18), arena_menu_first_total_text);
    gui_element_set_text(ui_id_offset(&arena_menu_page, 0x19), arena_menu_second_total_text);
    gui_element_set_text(ui_id_offset(&arena_menu_page, 0x1A), arena_menu_third_total_text);
    gui_element_set_text(ui_id_offset(&arena_menu_page, 0x1B), arena_menu_fourth_total_text);
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x18), 0x80D0D0D0);
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x19), 0x80D0D0D0);
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x1A), 0x80D0D0D0);
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x1B), 0x80D0D0D0);
}
