/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Tick;

typedef struct {
    u8 pad0[0xC];
    s32 count;
} Scale;

extern s32 ui_id_offset(s32 *, s32);
extern s32 func_00504840(u32, f32, f32, f32, f32);
extern s32 gui_element_get_rect(s32, f32 *, f32 *, f32 *, f32 *);

extern s32 D_00221718[2];
extern Scale team_scoreboard_state;
extern Tick D_003D1B00[];

/* Spreads the pairs of marks of a bar evenly over its length. */
void func_004B0AE8(void) {
    f32 left, y, right, x2, y2;
    f32 step, start, end;
    s32 i;
    s32 *mark, *twin;

    gui_element_get_rect(ui_id_offset(D_00221718, 3), &left, &y, &right, &y);
    step = (right - left - (team_scoreboard_state.count - 1) * 0.0078125f) / team_scoreboard_state.count;
    for (i = 0; i < team_scoreboard_state.count; i++) {
        Tick *ticks = D_003D1B00;

        mark = &ticks->f4 + i * 3;
        gui_element_get_rect(ui_id_offset(D_00221718, *mark), &y, &x2, &y, &y2);
        start = left + step * i + i * 0.0078125f + -0.001f;
        end = start + step + -0.001f;
        func_00504840(ui_id_offset(D_00221718, *mark), start, x2, end, y2);
        twin = &D_003D1B00[i].f8;
        gui_element_get_rect(ui_id_offset(D_00221718, *twin), &y, &x2, &y, &y2);
        start += 0.0029062498f;
        end -= 0.00490625f;
        func_00504840(ui_id_offset(D_00221718, *twin), start, x2, end, y2);
    }
}
