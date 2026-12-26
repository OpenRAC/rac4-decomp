/* cflags: @divpad -ffast-math */
#include "common.h"
#include "pal/menu_context.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
    s32 f0;
    f32 blend;
    u8 pad8[0x14];
    s32 current_entry;
    s32 previous_entry;
    s32 entry_filled[3];
    u8 pad30[4];
} TeamScoreboardTeam;

typedef struct {
    u8 pad0[0x10];
    s32 element_ids[3];
} Type2;

extern TeamScoreboardTeam team_scoreboard_teams[];
extern Type2 team_scoreboard_team_elements[];

extern void team_scoreboard_get_teams(u8 **arg0, u8 **arg1);
extern u32 ui_palette_get_color(s32 row, s32 column);
extern f32 lerp_float(f32 a, f32 b, f32 t);
extern s32 ui_color_pulse_pal(f32 *a, s32 b, f32 x, s32 c);
extern s32 color_mix_pal(s32, s32, f32);
extern s32 gui_element_set_color_ntsc(s32 handle, u32 value);

/* Sets the colour of the three entries of both players: dim when the entry is empty, a
 * timed blend for the current one (`team_scoreboard_teams`[i].f1C) and a fading highlight for the
 * previous one (`team_scoreboard_teams`[i].f20, cleared to -1 when its fade reaches 0). */
void team_scoreboard_update_icon_colors(void)
{
    u8 *objs[2];
    s32 i;
    s32 j;
    u32 color;
    f32 value;

    team_scoreboard_get_teams(&objs[0], &objs[1]);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            if (team_scoreboard_teams[i].entry_filled[j] != 0) {
                if (j == team_scoreboard_teams[i].current_entry) {
                    u32 target;
                    f32 t;

                    color = ui_palette_get_color(*(s32 *)objs[i], 2);
                    target = ui_palette_get_color(*(s32 *)objs[i], 3);

                    value = 5.0f;
                    t = (f32)team_scoreboard_teams[i].f0 / value;
                    t = MIN(t, 1.0f);
                    t = MAX(t, 0.0f);
                    color = ui_color_pulse_pal(&team_scoreboard_teams[i].blend, color,
                                          lerp_float(0.2f, 0.02f, t), target);
                } else if (j == team_scoreboard_teams[i].previous_entry) {
                    value = team_scoreboard_teams[i].blend - 0.02f;
                    team_scoreboard_teams[i].blend = value;
                    if (value <= 0.0f) {
                        team_scoreboard_teams[i].blend = 0.0f;
                        team_scoreboard_teams[i].previous_entry = -1;
                    }
                    color = color_mix_pal(ui_palette_get_color(*(s32 *)objs[i], 3), 0x80FFFFFF,
                                          MIN(team_scoreboard_teams[i].blend, 1.0f));
                } else {
                    color = ui_palette_get_color(*(s32 *)objs[i], 3);
                }
            } else {
                color = ui_palette_get_color(*(s32 *)objs[i], 2);
            }
            gui_element_set_color_ntsc(ui_id_offset(&D_L00_002228A8, team_scoreboard_team_elements[i].element_ids[j]), color);
        }
    }
}
