#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 unk0;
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

typedef struct {
    s32 kind;
    s32 level;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 name_text;
} RewardDisplay;

extern s32 libc_sprintf(char *arg0, char *arg1, ...);
extern s32 text_get(s32);
extern void text_format_signed_number(void *, s32, s32);
extern void mission_rewards_copy(void *);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_text(s32, void *);
extern void gui_element_set_color(s32, u32);

extern PlayerProgress player_progress[];
extern char challenge_menu_player_stat_format[];
extern s32 challenge_menu_widgets;
extern char challenge_menu_player_points_text[];
extern char challenge_menu_player_bolts_text[];
extern RewardDisplay challenge_menu_player_title_record;

char challenge_menu_first_total_text[8] = {0};
char challenge_menu_second_total_text[8] = {0};
char challenge_menu_third_total_text[8] = {0};
char challenge_menu_fourth_total_text[8] = {0};

/* Fills the header texts from the player record at `player_progress`: two formatted totals, a name
   looked up from the halfword at 0x36 and four small counts. */
void challenge_menu_refresh_player_stats(void) {
    s32 widget;

    text_format_signed_number(challenge_menu_player_points_text, player_progress[0].unkC, 0);
    text_format_signed_number(challenge_menu_player_bolts_text, player_progress[0].unk0, 0);
    gui_element_set_text(ui_id_offset(&challenge_menu_widgets, 0x26), challenge_menu_player_points_text);
    gui_element_set_text(ui_id_offset(&challenge_menu_widgets, 0x24), challenge_menu_player_bolts_text);
    gui_element_set_color(ui_id_offset(&challenge_menu_widgets, 0x26), 0x80D0D0D0);
    gui_element_set_color(ui_id_offset(&challenge_menu_widgets, 0x24), 0x80D0D0D0);
    challenge_menu_player_title_record.kind = 5;
    challenge_menu_player_title_record.level = player_progress[0].unk36;
    mission_rewards_copy(&challenge_menu_player_title_record);
    widget = ui_id_offset(&challenge_menu_widgets, 0x2A);
    gui_element_set_text(widget, (void *)text_get(challenge_menu_player_title_record.name_text));
    gui_element_set_color(ui_id_offset(&challenge_menu_widgets, 0x2A), 0x80D0D0D0);
    libc_sprintf(challenge_menu_first_total_text, challenge_menu_player_stat_format, player_progress[0].unk23);
    libc_sprintf(challenge_menu_second_total_text, challenge_menu_player_stat_format, player_progress[0].unk21);
    libc_sprintf(challenge_menu_third_total_text, challenge_menu_player_stat_format, player_progress[0].unk24);
    libc_sprintf(challenge_menu_fourth_total_text, challenge_menu_player_stat_format, player_progress[0].unk25);
    gui_element_set_text(ui_id_offset(&challenge_menu_widgets, 0x18), challenge_menu_first_total_text);
    gui_element_set_text(ui_id_offset(&challenge_menu_widgets, 0x19), challenge_menu_second_total_text);
    gui_element_set_text(ui_id_offset(&challenge_menu_widgets, 0x1A), challenge_menu_third_total_text);
    gui_element_set_text(ui_id_offset(&challenge_menu_widgets, 0x1B), challenge_menu_fourth_total_text);
    gui_element_set_color(ui_id_offset(&challenge_menu_widgets, 0x18), 0x80D0D0D0);
    gui_element_set_color(ui_id_offset(&challenge_menu_widgets, 0x19), 0x80D0D0D0);
    gui_element_set_color(ui_id_offset(&challenge_menu_widgets, 0x1A), 0x80D0D0D0);
    gui_element_set_color(ui_id_offset(&challenge_menu_widgets, 0x1B), 0x80D0D0D0);
}
