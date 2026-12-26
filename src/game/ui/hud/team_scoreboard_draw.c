#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 id;
    u8 ready;
    u8 pad05[3];
    s32 score;
} Player;

typedef struct {
    s32 f0, frame, value, fC, slots[3];
} Panel;

typedef struct {
    s32 name, icon;
} Labels;

typedef struct {
    s32 f0;
    Labels labels;
} Row;

typedef struct {
    u8 pad00[8];
    char text[0x1C];
    s32 slots[3];
    s32 count;
} Team;

typedef struct {
    u8 pad00[0xC];
    s32 rows;
} Board;

typedef struct {
    u8 pad00[0xA];
    u8 fA;
} Menu;

extern s32 team_scoreboard_widgets;
extern char team_scoreboard_score_format[];
extern Menu *match_rules;
extern Panel team_scoreboard_team_elements[];
extern Row team_scoreboard_mark_elements[];
extern Team team_scoreboard_teams[];
extern Board team_scoreboard_state;
extern void team_scoreboard_get_teams(Player **, Player **);
extern u32 ui_palette_get_color(s32, s32);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_corner_colors(s32, u32, u32, u32, u32);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_image_index(s32, s32);
extern s32 libc_sprintf(char *, const char *, ...);

static __inline__ void draw_row(s32 i, u32 main, u32 light, u32 shade) {
    gui_element_set_corner_colors(ui_id_offset(&team_scoreboard_widgets, team_scoreboard_mark_elements[i].labels.icon), shade, main, main, light);
    gui_element_set_color(ui_id_offset(&team_scoreboard_widgets, team_scoreboard_mark_elements[i].labels.name), light);
}

typedef struct {
    u8 on;
} Flag;

static __inline__ s32 shown(const Player *player) {
    Flag flag;

    flag.on = 0;
    if (player->ready) {
        flag.on = match_rules->fA == 0;
    }
    return flag.on;
}

/* Draws the two team panels of the scoreboard: colored rows for each player, each team's score,
   a winner marker and three icons per team. */
void team_scoreboard_draw(void) {
    Player *players[2];
    u32 main_color, shade_color, light_color;
    s32 row_end;
    s32 i, j;

    team_scoreboard_get_teams(&players[0], &players[1]);
    main_color = ui_palette_get_color(players[0]->id, 0);
    light_color = ui_palette_get_color(players[0]->id, 2);
    shade_color = ui_palette_get_color(players[0]->id, 1);
    row_end = team_scoreboard_teams[0].count;
    gui_element_set_corner_colors(ui_id_offset(&team_scoreboard_widgets, team_scoreboard_team_elements[0].frame), light_color, main_color, main_color, shade_color);
    for (i = 0; i < row_end; i++) {
        draw_row(i, main_color, light_color, shade_color);
    }
    main_color = ui_palette_get_color(10, 0);
    light_color = ui_palette_get_color(10, 2);
    shade_color = ui_palette_get_color(10, 1);
    row_end = team_scoreboard_state.rows - team_scoreboard_teams[1].count;
    for (; i < row_end; i++) {
        draw_row(i, main_color, light_color, shade_color);
    }
    main_color = ui_palette_get_color(players[1]->id, 0);
    light_color = ui_palette_get_color(players[1]->id, 2);
    shade_color = ui_palette_get_color(players[1]->id, 1);
    row_end = team_scoreboard_state.rows;
    gui_element_set_corner_colors(ui_id_offset(&team_scoreboard_widgets, team_scoreboard_team_elements[1].frame), light_color, main_color, main_color, shade_color);
    for (; i < row_end; i++) {
        draw_row(i, main_color, light_color, shade_color);
    }
    for (i = 0; i < 2; i++) {
        if (players[i]->score >= 1000) {
            gui_element_set_size(ui_id_offset(&team_scoreboard_widgets, team_scoreboard_team_elements[i].value), 0.8f, 0.8f);
        }
        libc_sprintf(team_scoreboard_teams[i].text, team_scoreboard_score_format, players[i]->score);
        gui_element_set_visible(ui_id_offset(&team_scoreboard_widgets, team_scoreboard_team_elements[i].f0), shown(players[i]));
        for (j = 0; j < 3; j++) {
            if (team_scoreboard_teams[i].slots[j] != 0) {
                gui_element_set_image_index(ui_id_offset(&team_scoreboard_widgets, team_scoreboard_team_elements[i].slots[j]), team_scoreboard_teams[i].slots[j]);
            } else {
                gui_element_set_image_index(ui_id_offset(&team_scoreboard_widgets, team_scoreboard_team_elements[i].slots[j]), 0x754B);
            }
        }
    }
}
