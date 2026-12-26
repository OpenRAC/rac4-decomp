#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct OptionWidget OptionWidget;
typedef struct OptionWidgetVtable {
    char pad0[0xA8];
    s32 (*get_selected)(OptionWidget *);
    char padAC[0xD8 - 0xAC];
    s32 (*fD8)(OptionWidget *);
} OptionWidgetVtable;
struct OptionWidget {
    char pad0[0x58];
    OptionWidgetVtable *vt;
};
typedef struct MpGameOptionsRows {
    char pad0[0xB8];
    OptionWidget *mode_widget;
    OptionWidget *map_widget;
    OptionWidget *fC0;
    OptionWidget *fC4;
    OptionWidget *fC8;
    OptionWidget *fCC;
    OptionWidget *fD0;
    OptionWidget *fD4;
    OptionWidget *fD8;
    OptionWidget *fDC;
    OptionWidget *fE0;
    OptionWidget *fE4;
    OptionWidget *fE8;
    OptionWidget *fEC;
    OptionWidget *fF0;
    OptionWidget *fF4;
    OptionWidget *fF8;
    OptionWidget *fFC;
    OptionWidget *f100;
    OptionWidget *f104;
    OptionWidget *f108;
    OptionWidget *f10C;
    OptionWidget *f110;
    OptionWidget *f114;
    OptionWidget *f118;
    OptionWidget *f11C;
    OptionWidget *f120;
    OptionWidget *f124;
    OptionWidget *f128;
    OptionWidget *f12C;
    char pad130[0x2A0 - 0x130];
    u8 f2A0[0x14];
    u8 f2B4[4];
} MpGameOptionsRows;

extern void net_connect_as_player(s32);
extern void net_connect_game(void);
extern void net_game_settings_apply_preset(s32);
extern s32 mp_eight_toggle_screen_option_count(void);
extern s32 mp_eight_toggle_screen_flag_index_pal(s32);
extern s16 mp_map_level_by_index(s32);
extern s32 *mp_map_info_get(s32);
#include "pal/profile_001721E0.h"
typedef struct NetGameSettings {
    s8 b[0x3C];
    s32 f3C;
} NetGameSettings;
extern NetGameSettings net_game_settings_short;
extern u8 *D_L00_0021E070;

#define GA8(o) ((o)->vt->get_selected(o))
#define GD8(o) ((o)->vt->fD8(o))

/* Copies the values of the game rules screen into the game settings block and records the chosen
   mode and level for the match. */
void mp_game_options_apply(MpGameOptionsRows *menu) {
    s32 mode;
    s32 v;
    s16 level_id;
    s32 *p;
    s32 i;
    s32 any_team_weapon;
    s32 weapon_flags;
    s32 j;
    s32 k;
    s32 m;
    s32 n;
    u8 on[4];
    s32 c;
    s32 *t;

    mode = 2;
    if (GA8(menu->mode_widget) == 0) {
        net_game_settings_apply_preset(0);
        mode = 0;
        net_game_settings_short.b[0x29] = GD8(menu->fDC);
        net_game_settings_short.b[0x1B] = GD8(menu->fE0) / 10;
        net_game_settings_short.b[0x26] = GD8(menu->fE4);
        net_game_settings_short.b[0x24] = GD8(menu->fE8);
        net_game_settings_short.b[0x2A] = GA8(menu->fEC) != 1;
        net_game_settings_short.b[0x16] = GA8(menu->fF0) != 0;
        net_game_settings_short.b[0x23] = GA8(menu->fF0) == 1;
        net_game_settings_short.b[0xA] = GA8(menu->fF0) == 2;
        net_game_settings_short.b[0x18] = 0;
    } else if (GA8(menu->mode_widget) == 1) {
        net_game_settings_apply_preset(3);
        mode = 3;
        net_game_settings_short.b[0x1D] = GD8(menu->f110) / 30;
        net_game_settings_short.b[0x2C] = GD8(menu->f114);
        net_game_settings_short.b[0x22] = GA8(menu->f118);
        net_game_settings_short.b[0x2D] = GA8(menu->f11C);
        net_game_settings_short.b[0x2E] = GD8(menu->f120);
        net_game_settings_short.b[0x18] = GD8(menu->fC0);
    } else if (GA8(menu->mode_widget) == 2) {
        net_game_settings_apply_preset(4);
        net_game_settings_short.b[0x19] = GD8(menu->f124);
        net_game_settings_short.b[0x18] = GD8(menu->fC0);
        switch (GA8(menu->f128)) {
        case 0:
            net_game_settings_short.b[0x34] = 0;
            net_game_settings_short.b[0x35] = 0;
            break;
        case 1:
            net_game_settings_short.b[0x34] = 1;
            net_game_settings_short.b[0x35] = 1;
            break;
        case 2:
            net_game_settings_short.b[0x34] = 1;
            net_game_settings_short.b[0x35] = 0;
            break;
        }
        switch (GA8(menu->f12C)) {
        case 0:
            net_game_settings_short.b[0x33] = 0;
            break;
        case 1:
            net_game_settings_short.b[0x33] = 2;
            break;
        case 2:
            net_game_settings_short.b[0x33] = 4;
            break;
        case 3:
            net_game_settings_short.b[0x33] = 6;
            break;
        }
        mode = 4;
    } else if (GA8(menu->mode_widget) == 3) {
        net_game_settings_apply_preset(1);
        mode = 1;
        net_game_settings_short.b[0x1A] = GD8(menu->f100);
        net_game_settings_short.b[0x37] = GA8(menu->f104) == 0;
        net_game_settings_short.b[0x39] = GA8(menu->f108);
        net_game_settings_short.b[0x3A] = GA8(menu->f10C);
        net_game_settings_short.b[0x18] = GD8(menu->fC0);
    } else if (GA8(menu->mode_widget) == 4) {
        net_game_settings_apply_preset(2);
        v = GA8(menu->fF8);
        if (v == 1) {
            net_game_settings_short.b[0x24] = -1;
            net_game_settings_short.b[0x1E] = v;
            net_game_settings_short.b[0x19] = 0;
        } else {
            v = GD8(menu->fF4);
            net_game_settings_short.b[0x24] = 6;
            net_game_settings_short.b[0x19] = v;
            net_game_settings_short.b[0x1E] = 0;
        }
        mode = 2;
        net_game_settings_short.b[0x22] = GA8(menu->fFC);
        net_game_settings_short.b[0x18] = GD8(menu->fC0);
    }

    level_id = mp_map_level_by_index(GA8(menu->map_widget));
    m = GA8(menu->fC4);
    if (m == 0) {
        net_game_settings_short.b[0x31] = 0;
    } else if (m == 1) {
        net_game_settings_short.b[0x31] = m;
    } else if (m == 2) {
        net_game_settings_short.b[0x31] = m;
    }
    net_game_settings_short.b[0x2F] = GA8(menu->fCC) != 0;
    net_game_settings_short.b[0x30] = GA8(menu->fCC) == 2;
    net_game_settings_short.b[0x1F] = GA8(menu->fD0) == 1;
    net_game_settings_short.b[0x21] = GA8(menu->fD4) != 0;
    net_game_settings_short.b[0x20] = GA8(menu->fD8) != 0;

    t = mp_map_info_get(GA8(menu->map_widget));
    for (c = 0; c < 4; c++) {
        on[c] = menu->f2B4[c];
    }
    p = t;
    for (i = 0; i < 4; i++, p++) {
        if (*p == 0 || GA8(menu->fC8) == 0) {
            on[i] = 0;
        }
    }
    any_team_weapon = 0;
    for (j = 0; j < 4; j++) {
        if (on[j] == 1) {
            any_team_weapon = 1;
        }
    }
    net_game_settings_short.b[0xD] = any_team_weapon;
    net_game_settings_short.b[0x2] = on[0];
    net_game_settings_short.b[0x0] = on[1];
    net_game_settings_short.b[0x1] = on[2];
    net_game_settings_short.b[0x3] = on[3];
    net_game_settings_short.b[0x4] = GA8(menu->fC8);
    net_game_settings_short.b[0x5] = GA8(menu->fC8);
    weapon_flags = 0x46002;
    if (GA8(menu->fD0) != 2) {
        weapon_flags = 0x66002;
    }
    for (k = 0; k < mp_eight_toggle_screen_option_count(); k++) {
        n = mp_eight_toggle_screen_flag_index_pal(k);
        weapon_flags |= menu->f2A0[n] << n;
    }
    net_game_settings_short.f3C = weapon_flags;
    online_session_state_pal.f258 = 1;
    online_session_state_pal.f25C = 1;
    online_session_state_pal.f1C = 1;
    online_session_state_pal.f228 = 0;
    online_session_state_pal.f6C9[0] = 0;
    net_connect_as_player(0);
    net_connect_game();
    online_session_state_pal.f260 = 0;
    D_L00_0021E070[0x1A9] = mode;
    *(s16 *)(D_L00_0021E070 + 0x1A4) = level_id;
}
