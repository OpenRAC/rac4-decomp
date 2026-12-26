#include "common.h"

#include "pal/table_003982C8.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"

extern s32 color_mix_pal(s32, s32, f32);
extern void pad_store_pulse_color(u8 *, u8 *, s32, s32, f32);

// Mixes two colour pairs from the table at 0x003982C8 (indices +4 and +8 of the object's +0xAC
// block) by the float at +0 (its absolute value when +4 is 10, else mapped to 0..1 and flipped
// when +8 < +4) and passes them to `pad_store_pulse_color`.
void capture_point_update_colors(u8 *arg0) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);
    f32 t = *(f32 *)(vars + 0);
    s32 c;
    s32 c2;

    if (*(s32 *)(vars + 4) != 10) {
        t = (t + 1.0f) * 0.5f;
        if (*(s32 *)(vars + 8) < *(s32 *)(vars + 4)) {
            t = 1.0f - t;
        }
    } else if (t < 0.0f) {
        t = -t;
    }
    c = color_mix_pal(team_colors[*(s32 *)(vars + 4)].a, team_colors[*(s32 *)(vars + 8)].a, t);
    c2 = color_mix_pal(team_colors[*(s32 *)(vars + 4)].b, team_colors[*(s32 *)(vars + 8)].b, t);
    pad_store_pulse_color(arg0, vars + 0x34, c, c2, 0.28274336f);
}
