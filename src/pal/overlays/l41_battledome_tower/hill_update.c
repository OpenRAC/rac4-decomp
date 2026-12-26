#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern u8 *match_rules;
extern s32 D_00221A10;
extern s32 D_0022261C;

extern void moby_delete_pal(u8 *);
extern s32 hill_init(u8 *, u8 *);
extern void sound_play_moby_pal(s32, s32, u8 *);
extern void func_00474368(u8 *, s32, s32);
extern void message_request_once_pal(s32, s32, s32);
extern void hill_apply_glow_color(u8 *);
extern void help_message_show_with_cooldown(s32, s32, s32, s32);
extern void hill_update_occupants(u8 *);
extern void callback_list_append_pal(void *, void (*)(), u8 *);
extern void hill_draw_wall();
extern void font_get_line_metrics_level(u8 *, s32, s32);

static inline s32 once(u8 *moby) {
    if ((moby[0xBE] ^ 1) & 1) {
        moby[0xBE] |= 1;
        return 1;
    }
    return 0;
}

static inline void tail(u8 *moby, u8 *vars) {
    callback_list_append_pal(&D_0022261C, hill_draw_wall, moby);
    font_get_line_metrics_level(moby, 0x12, *(s16 *)(vars + 0x7C) == 10 ? -1 : *(s16 *)(vars + 0x7C));
}

void hill_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    if (moby[0x20] == 0) {
        if (match_rules[0x13] == 0) {
            D_00221A10 = 0;
            moby_delete_pal(moby);
            return;
        }
        if (hill_init(moby, vars) == 0) {
            return;
        }
    }
    *(s16 *)(vars + 0x7C) = 10;
    switch (moby[0x20]) {
    case 1:
        break;
    case 2:
        if (once(moby)) {
            sound_play_moby_pal(2, 0, moby);
        }
        *(f32 *)(vars + 0x64) += 0.010000001f;
        if (1.0f <= *(f32 *)(vars + 0x64)) {
            *(f32 *)(vars + 0x64) = 1.0f;
            func_00474368(moby, 4, -1);
        }
        tail(moby, vars);
        break;
    case 3:
        if (once(moby)) {
            if (match_rules[0x2C] != 0) {
                message_request_once_pal(0x2F6C, 0x64D, 2);
            }
            sound_play_moby_pal(3, 0, moby);
        }
        *(f32 *)(vars + 0x64) -= 0.007f;
        if (*(f32 *)(vars + 0x64) <= 0.0f) {
            *(f32 *)(vars + 0x64) = 0.0f;
            func_00474368(moby, 1, -1);
            hill_apply_glow_color(moby);
            if (match_rules[0x2C] != 0) {
                help_message_show_with_cooldown(0x29AF, 0x326, 0x1F4, 2);
            }
        } else {
            hill_update_occupants(moby);
        }
        if (moby[0x20] == 1) {
            break;
        }
        tail(moby, vars);
        break;
    case 4:
        hill_update_occupants(moby);
        tail(moby, vars);
        break;
    }
}
