#include "common.h"

#include "vu0.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x2C];
    void (*f2C)(void *, s32, void *, void *, s32);
} HeroMethods;

typedef struct {
    u8 pad0[0x551];
    u8 f551;
    u8 pad552[0x1A];
    void *encode_callback;
    void *encode_buffer;
    u8 pad574[0x4C];
} PadNetHooks;

typedef struct {
    u8 pad0[0x470];
} S_470;

typedef struct {
    u8 pad0[0x31F0];
} Player;

typedef struct {
    s32 a[3][4];
    s32 b[3][4];
    s32 c[3][4];
} CameraOptionTables;

typedef struct {
    u8 pad0[0xA8];
    u8 control_layouts[16];
} GameSettings;

typedef struct {
    u8 pad0[0x10];
    s16 f10;
} PlayerProgress;

extern s32 net_make_unique_id(s32 arg0);
extern void net_create_player(s32, void *, void *, u8, s32, s32, s32, void *, f32);
extern void hero_init_defaults(void *);
extern s32 func_L00_006CB868(void *, s32);
extern void func_L00_006D1630(void *, u8);
extern void *hero_construct_base(void *arg0);
extern void net_pad_encode_delta();

extern s32 is_multiplayer;
extern s32 is_offline_arena_level;
s32 hero_saved_weapon_ids[2] = { 0 };
extern S_470 mp_players[];
extern u8 *hero_by_player[];
extern Player hero_list[];
extern HeroMethods hero_vtable[];
extern u8 hero_type_settings[];
extern s32 control_layout_short[];
extern PlayerProgress player_progress_short[];
extern GameSettings game_settings_short[];
extern CameraOptionTables player_control_options_short[];
extern s32 camera_invert_pitch_short[3][10];
extern s32 camera_invert_yaw_short[3][10];
extern s32 camera_turn_speed_setting_short[3][10];
extern PadNetHooks main_pad_short[];

/* Sets up the hero record of one player slot. */
static __inline__ void init_player(u8 *s0, s32 arg0) {
    PadNetHooks *a1;
    s32 i;
    s32 val;
    f32 fval;
    s32 idx4;
    vu0_q v;

    hero_construct_base(s0);
    s0[0x2FEA] = arg0;
    *(HeroMethods **)(s0 + 0x14) = hero_vtable;
    (*(HeroMethods **)(s0 + 0x14))->f2C(s0, 0, s0 + 0xA0, s0 + 0xB0, arg0);

    s0[0x2FEA] = arg0;
    *(s32 *)(s0 + 0x2F10) = arg0;
    *(S_470 **)(s0 + 0x2EFC) = &mp_players[arg0];
    idx4 = arg0 * 4;
    a1 = &main_pad_short[idx4];
    *(PadNetHooks **)(s0 + 0x2F00) = a1;

    if (is_multiplayer == 0 && is_offline_arena_level == 1 && arg0 == 1 && a1->f551 != 0) {
        *(PadNetHooks **)(s0 + 0x2F00) = &main_pad_short[1];
    }

    *(void **)(s0 + 0x2EEC) = hero_type_settings;
    (*(PadNetHooks **)(s0 + 0x2F00))->encode_callback = (void *)net_pad_encode_delta;
    (*(PadNetHooks **)(s0 + 0x2F00))->encode_buffer = s0 + 0x2FEC;

    v = *(vu0_q *)(s0 + 0xA0);
    *(f32 *)(s0 + 0x2F04) = vec_x(v);
    *(f32 *)(s0 + 0x2F08) = vec_y(v);
    *(f32 *)(s0 + 0x2F0C) = vec_z(v);
    net_create_player(*(s32 *)(s0 + 0x2F10), s0 + 0xA0, s0 + 0xB0, s0[0x2EE4],
                  *(s32 *)(s0 + 0x2F14), *(s32 *)(s0 + 0x2318), idx4,
                  s0 + 0x2F28, *(f32 *)(s0 + 0x2E20));

    *(s32 *)(*(u8 **)(*(u8 **)(s0 + 0x2F28) + 4) + 0x38) = arg0;
    *(s32 *)(s0 + 0x0) = arg0;

    for (i = 0; i < 3; i++) {
        camera_invert_pitch_short[i][s0[0x2FEA]] = player_control_options_short->a[i][s0[0x2FEA]];
        camera_invert_yaw_short[i][s0[0x2FEA]] = player_control_options_short->b[i][s0[0x2FEA]];
        camera_turn_speed_setting_short[i][s0[0x2FEA]] = player_control_options_short->c[i][s0[0x2FEA]];
    }

    if (game_settings_short->control_layouts[s0[0x2FEA]] != control_layout_short[s0[0x2FEA]]) {
        game_settings_short->control_layouts[s0[0x2FEA]] = control_layout_short[s0[0x2FEA]];
        func_L00_006D1630(s0, game_settings_short->control_layouts[s0[0x2FEA]]);
        *(s32 *)(s0 + 0x1AE0) = 0;
    }

    *(s32 *)(s0 + 0x0) = net_make_unique_id(0);
    val = player_progress_short->f10;
    if (val == 0) {
        val = 0x32;
    }
    fval = (f32)val;
    *(f32 *)(s0 + 0x2E20) = fval;
    *(f32 *)(s0 + 0x2F24) = fval;
    *(void **)(*(u8 **)(*(u8 **)(s0 + 0x2EF0) + 0xAC) + 0xE0) = s0;
    hero_init_defaults(s0);

    if (is_multiplayer == 0 && is_offline_arena_level == 1 && arg0 == 1) {
        *(s16 *)(*(u8 **)(s0 + 0x2EF0) + 0x74) = arg0;
        *(s32 *)(s0 + 0x2F14) = 0;
        *(u16 *)(*(u8 **)(s0 + 0x2EF0) + 0x36) |= 0x8000;
        *(u16 *)(*(u8 **)(s0 + 0x2EF0) + 0x36) &= 0x87FF;
        func_L00_006CB868(s0, 3);
    }

    if (hero_saved_weapon_ids[arg0] != 0) {
        func_L00_006CB868(s0, hero_saved_weapon_ids[arg0]);
    }
    hero_by_player[arg0] = s0;
}

/* Initializes the hero in slot arg0: links its camera, pad and tables, sets position and health,
   copies the saved tables and registers it in the hero list. */
/* Initializes the player slot at `hero_list`[player], links its sub-structs, copies tables, and registers it in `hero_by_player`. */
void hero_init_slot(s32 player) {
    init_player((u8 *)&hero_list[player], player);
}
