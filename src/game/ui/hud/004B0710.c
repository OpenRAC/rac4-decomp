/* cflags: @divpad -ffast-math */
#include "common.h"
#include "pal/menu_context.h"
#include "names/game.h"
#include "names/game_data.h"
extern s32 D_L00_00221718;

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
    s32 f0;
    f32 f4;
    u8 pad8[0x14];
    s32 f1C;
    s32 f20;
    s32 f24[3];
    u8 pad30[4];
} Type1;

typedef struct {
    u8 pad0[0x10];
    s32 f10[3];
} Type2;

extern Type1 team_scoreboard_teams[];
extern Type2 D_003D1AC8[];

extern void func_004B01F0(u8 **arg0, u8 **arg1);
extern u32 func_00498918(s32 row, s32 column);
extern f32 lerp_float(f32 a, f32 b, f32 t);
extern s32 func_00498670(f32 *a, s32 b, f32 x, s32 c);
extern s32 color_mix(s32, s32, f32);
extern s32 gui_element_set_color(s32 handle, u32 value);

/* Sets the colour of the three entries of both players: dim when the entry is empty, a
 * timed blend for the current one (`team_scoreboard_teams`[i].f1C) and a fading highlight for the
 * previous one (`team_scoreboard_teams`[i].f20, cleared to -1 when its fade reaches 0). */
void func_004B0710(void)
{
    u8 *objs[2];
    s32 i;
    s32 j;
    u32 color;
    f32 value;

    func_004B01F0(&objs[0], &objs[1]);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            if (team_scoreboard_teams[i].f24[j] != 0) {
                if (j == team_scoreboard_teams[i].f1C) {
                    u32 target;
                    f32 t;

                    color = func_00498918(*(s32 *)objs[i], 2);
                    target = func_00498918(*(s32 *)objs[i], 3);

                    value = 5.0f;
                    t = (f32)team_scoreboard_teams[i].f0 / value;
                    t = MIN(t, 1.0f);
                    t = MAX(t, 0.0f);
                    color = func_00498670(&team_scoreboard_teams[i].f4, color,
                                          lerp_float(0.2f, 0.02f, t), target);
                } else if (j == team_scoreboard_teams[i].f20) {
                    value = team_scoreboard_teams[i].f4 - 0.02f;
                    team_scoreboard_teams[i].f4 = value;
                    if (value <= 0.0f) {
                        team_scoreboard_teams[i].f4 = 0.0f;
                        team_scoreboard_teams[i].f20 = -1;
                    }
                    color = color_mix(func_00498918(*(s32 *)objs[i], 3), 0x80FFFFFF,
                                          MIN(team_scoreboard_teams[i].f4, 1.0f));
                } else {
                    color = func_00498918(*(s32 *)objs[i], 3);
                }
            } else {
                color = func_00498918(*(s32 *)objs[i], 2);
            }
            gui_element_set_color(ui_id_offset(&D_L00_00221718, D_003D1AC8[i].f10[j]), color);
        }
    }
}
