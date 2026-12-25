/* cflags: @divpad */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    u8 _p8[0x20 - 8];
    s32 f20;
    s32 f24;
    u8 _p28[0x40 - 0x28];
    s32 f40;
    u8 _p44[0x58 - 0x44];
    s32 f58;
    u8 _p5C[0x70 - 0x5C];
    s32 f70;
} Sounds;

typedef struct {
    u8 _p0[0xAC];
    s32 fAC;
    s32 fB0;
    s32 fB4;
} Cues;

typedef struct {
    u8 _p0[0x12];
    s16 f12;
    u8 _p14[0x34 - 0x14];
    s16 f34;
} Settings;

typedef struct {
    u8 _p0[8];
    s16 f8;
    s16 fA;
} Fade;

typedef struct {
    u8 _p0[0x300];
    u8 f300;
    u8 _p301[3];
} Progress;

typedef struct {
    u8 _p0[8];
    s32 f8;
    u8 _pC[0x20 - 0xC];
    s32 f20;
    u8 _p24[0x218 - 0x24];
    s32 f218;
    u8 _p21C[0x250 - 0x21C];
    u8 f250;
    u8 _p251[3];
    s32 f254;
    s32 f258;
    s32 f25C;
    u8 _p260[0x6C9 - 0x260];
    u8 f6C9[0x7CC - 0x6C9];
    s32 f7CC[10];
    s32 f7F4;
    u8 f7F8;
} Net;

typedef struct {
    u8 _p0[0x104];
    u8 f104[10];
    u8 f10E[10];
    u8 _p118[0x19C - 0x118];
    s32 f19C;
    u8 _p1A0[6];
    u8 f1A6;
} Match;

typedef struct {
    u8 _p0[8];
    s16 f8;
    s16 fA;
    u8 _pC[2];
    s16 fE;
    u8 _p10[0xAD0 - 0x10];
} Slot;

typedef struct {
    s32 f0;
    s32 f4;
} Owner;

typedef struct {
    u8 _p0[0x2F10];
    s32 f2F10;
    u8 _p2F14[0x2F28 - 0x2F14];
    Owner *f2F28;
    u8 _p2F2C[0x31F0 - 0x2F2C];
} Hero;

typedef struct {
    u8 _p0[0x468];
    s32 f468;
    u8 _p46C[4];
} Camera;

typedef struct {
    u8 _p0[0x18];
    s32 f18;
} Session;

typedef struct {
    u8 _p0[0x11];
    u8 f11;
} Reset;

typedef struct {
    s32 f0;
    u8 _p4[2];
    u8 f6;
    u8 _p7[0x19];
} Ready;

extern u8 D_001170D0[];
extern Reset level_asset_load;
extern Settings D_00171B40;
extern s32 D_00171D38[];
extern u8 D_00171BA4[];
extern Net online_session_state;
extern Fade D_001DFC40;
extern Sounds D_001DFC60;
extern Progress level_progress[];
extern u64 D_0021DA00;
extern s32 D_0021DBD8;
extern s32 D_0021DD5C;
extern s32 D_0021DD60;
extern s32 D_0021DD94;
extern s32 current_view;
extern s32 D_0021DDA0;
extern s32 *hero_count_ptr;
extern s32 *D_0021DDA8;
extern s32 game_state;
extern s32 current_level;
extern u8 D_0021DE18;
extern s32 progressive_scan;
extern s32 D_0021DE80;
extern s32 font_current;
extern Match *match_setup;
s32 D_0021E1D8 = 0;
s32 D_0021E1DC = 0;
u8 D_0021E1E4 = 0;
s32 D_0021E1E8 = 1500;
extern u8 D_0021E1EC;
extern s32 D_0021E69C;
extern s32 D_0021E6A0;
extern s32 D_0021E6A4;
extern s32 split_screen_layout;
extern s32 D_0021E6AC;
extern s32 D_0021E6B0;
extern s32 is_multiplayer;
extern s32 D_0021E6B8;
extern u8 D_0021E6FA;
extern s32 D_0021EC60;
s32 D_00222080 = 0;
s32 D_00222084 = 0;
extern s32 level_frame_count;
extern f32 D_00222190[2];
extern f32 D_00222198[2];
extern s32 D_002222C0;
extern s32 frame_counter;
extern f32 D_002222C8;
extern s32 D_002222D0;
extern Match D_00223440;
extern Camera mp_players[];
extern Cues D_0023FF00;
extern Hero *hero_by_player[];
extern Session D_00346950;
extern Hero hero_list[];
extern Slot D_01F31380[];

extern s32 sce_gs_sync_v(s32);
extern s32 func_00157F98(void);
extern void func_00159120(void);
extern s32 func_0015ADA8(void);
extern void func_0015EF00(void *);
extern void func_00161CF0(void);
extern void camera_update_all(void);
extern void func_00448960(void);
extern void func_004494E8(s32, s32);
extern s32 timer_tick(s32 *);
extern void func_00454298(void);
extern void func_00454350(s32);
extern void func_00454A70(f32, f32, f32, f32, u64, const char *, s32, s32, s32, u64, f32, f32);
extern void func_00458670(void);
extern void func_004588D0(s32, s32, s32, s32, s32, s32);
extern void gfx_put_draw_env(void);
extern void func_004596E0(void);
extern void func_004597B8(s32);
extern void overlay_update(void);
extern const char *text_get(s32);
extern void func_0045FEE0(void);
extern void func_0045FF50(void);
extern s32 func_00462080(s32);
extern void func_00462160(s32);
extern void func_00462240(s32);
extern void func_00464B60(void);
extern void func_004965E8(void);
extern s32 func_00496620(void);
extern void memcard_update(void);
extern void joint_pool_compact(void);
extern void func_0047EFA8(void);
extern s32 func_0047F568(s32, s32, s32, s32, s32);
extern s32 func_0047F870(void);
extern void func_00489458(s32);
extern void func_00489478(void);
extern void func_00490878(void);
extern void func_00496A78(s32);
extern void func_004D3E28(void);
extern void func_004E0858(void);
extern void func_004E25E8(void);
extern void func_004E49D0(void);
extern void func_004E5070(s32, s32, s32, s32, s32, s32);
extern void func_004E7450(u8 *);
extern void func_004E7638(void);
extern void func_004E7688(void);
extern void func_004E7708(void);
extern void func_004E7830(s32);
extern s32 level_is_current_21_to_35(void);
extern s32 dme_send_app(s32, s32, s32, s32, s32, void *);
extern void func_FB_004E15E0(void);
extern void func_L00_00593EC8(void);
extern void func_L00_005940A0(void);
extern void level_bss_clear(void);
extern void func_L00_005956D0(void);
extern void func_L00_00595720(void);
extern void func_L00_00595A20(void);
extern void func_L00_00595D38(void);
extern void func_L00_00595DB8(s32);
extern void func_L00_005962F8(void);
extern void moby_update_step_mp(void);
extern void func_L00_005969E8(void);
extern void func_L00_00596A08(void);
extern void func_L00_005999D0(void);
extern void func_L00_0059A0B0(void);
extern void func_L00_005AB748(void);
extern void func_L00_005AF528(void);
extern void func_L00_005AF550(void);
extern void func_L00_005AF578(void);
extern void func_L00_005AF630(void);
extern void func_L00_005AF6F8(void);
extern void func_L00_005AF738(void);
extern void func_L00_005B0A10(void);
extern void func_L00_005B2BD0(void);
extern void func_L00_005B2E18(void);
extern void func_L00_005C63F8(void);
extern void func_L00_005CB880(void);
extern void menu_texture_bank_load(s32, s32);
extern void func_L00_005CFDA0(s32, s32);
extern void func_L00_005DB6B8(void);
extern void func_L00_005E0ED0(void);
extern void block_list_merge_free(void);
extern void func_L00_005F5028(void);
extern void func_L00_005FED90(s32, s32, s32);
extern void func_L00_0061DAA8(void);
extern void func_L00_0061E1B0(void);
extern void func_L00_0061E2A0(void);
extern void func_L00_0061E2D8(void);
extern void func_L00_0065B4F8(void);
extern void func_L00_00670668(void);
extern void func_L00_00675FE0(void);
extern void func_L00_00676090(void);
extern void func_L00_00676588(void);
extern void func_L00_006772A0(void);
extern void func_L00_0067FAE0(void);
extern void func_L00_0067FB70(s32);
extern void screen_effects_init_forward(void);
extern void func_L00_00696418(void);
extern void func_L00_006A9470(void);
extern void func_L00_006A9588(void);
extern void func_L00_006A95F8(void);
extern void func_L00_006A98C0(void);
extern void func_L00_00702E10(void);
extern void func_L00_00707778(void);
extern void func_L00_00707EA8(void);
extern void func_L00_00707F28(void);

/* Whether a level is the menu or one of the online levels. */
static inline u8 is_online_level(s32 level) {
    s32 online = 0;

    if (level == 0 || level >= 40) {
        online = 1;
    }
    return online;
}

/* Whether a level is one of the online levels. */
static inline s32 is_arena(s32 level) {
    return level >= 40;
}

/* Adds the hardware timer to the running time and starts it again. */
static inline void add_time(void) {
    D_0021DA00 += *(volatile u32 *)0x10000800;
    *(volatile u32 *)0x10000800 = 0;
}

/* Services the network and the voices in a menu or an online level. */
static inline void serve_online(void) {
    if (is_multiplayer == 1) {
        func_00161CF0();
        func_0015ADA8();
    }
}

/* The level's main loop: sets up the level and its first game mode, then reads input, updates and draws each frame as
 * the mode asks until the level is left, and tears it down. Mode 15 counts the players that are ready and tells the
 * others when an online match can start. */
void func_L00_00594458(void) {
    Ready ready;
    s32 previous;
    s32 redraw;
    s32 fade;

    if (current_level == 0 || (current_level >= 41 && current_level <= 79)) {
        is_multiplayer = 1;
    }
    func_L00_00702E10();
    level_bss_clear();
    func_0045FEE0();
    func_00454298();
    if (is_online_level(current_level)) {
        func_00161CF0();
        func_0015ADA8();
        is_multiplayer = 1;
        split_screen_layout = *hero_count_ptr - 1;
        screen_effects_init_forward();
        D_0021EC60 = 0;
    } else {
        is_multiplayer = 0;
        if (level_is_current_21_to_35()) {
            *hero_count_ptr = 2;
            split_screen_layout = 1;
            D_0021E6B8 = 1;
            screen_effects_init_forward();
        } else {
            *hero_count_ptr = 1;
            split_screen_layout = 0;
            D_0021E6B8 = 0;
        }
        online_session_state.f20 = *hero_count_ptr;
        match_setup = &D_00223440;
    }
    if (*hero_count_ptr >= 2) {
        func_L00_00593EC8();
    }
    if (current_level != 0) {
        if (is_arena(current_level) && online_session_state.f25C == 0) {
            func_L00_006A9588();
        } else {
            func_L00_006A95F8();
        }
    }
    func_FB_004E15E0();
    if (current_level == 0) {
        if (D_0021DE80 == 4 || (D_0021DE80 == 5 || D_0021DE80 == 1) || D_0021DE80 == 2) {
            D_0021E6A0 = -2;
            D_0021E6A4 = 10;
            game_state = 0;
        } else {
            game_state = 0;
            D_0021E6A4 = 10;
            D_0021E6A0 = 0;
            D_0021DE80 = 0;
        }
    } else {
        game_state = 15;
        D_0021E6A0 = 15;
        D_0021E6A4 = 15;
    }
    if (is_multiplayer == 0) {
        game_state = 0;
        D_0021E6A4 = -2;
        D_0021E6A0 = 0;
    }
    frame_counter = 0;
    func_L00_005CB880();
    serve_online();
    if (is_multiplayer == 0) {
        D_001DFC60.f4 = D_0023FF00.fB0;
        if (D_001DFC60.f0 != D_00171B40.f12) {
            menu_texture_bank_load(D_00171B40.f12, 0);
        }
        if (is_multiplayer == 0 && D_0021E6B8 == 1) {
            D_001DFC60.f24 = D_0023FF00.fB4;
            if (D_001DFC60.f20 != 5) {
                menu_texture_bank_load(D_00171B40.f34, 1);
            }
        } else {
            D_001DFC60.f20 = -1;
            D_0023FF00.fAC = D_0023FF00.fB0;
            D_001DFC60.f24 = 0;
        }
        if (D_001DFC60.f40 != D_00171BA4[0]) {
            func_00462080(D_00171BA4[0]);
        }
        if (D_001DFC60.f58 != D_0021DD60) {
            func_00462160(D_0021DD60);
        }
        if (D_001DFC60.f70 != D_0021DD5C) {
            func_00462240(D_0021DD5C);
        }
    } else {
        D_001DFC60.f0 = -1;
        D_001DFC60.f20 = -1;
        D_001DFC60.f4 = 0;
        D_001DFC60.f24 = 0;
    }
    func_004965E8();
    func_00496620();
    func_L00_005CFDA0(1, 0);
    if (is_multiplayer == 1) {
        func_00161CF0();
        func_0015ADA8();
        if (current_level == 0) {
            func_L00_00707778();
        }
    }
    func_L00_005DB6B8();
    func_L00_005999D0();
    if ((is_multiplayer == 0 && D_0021E6B8 == 1) || *hero_count_ptr >= 2 ||
        (is_multiplayer == 1 && (current_level == 45 || current_level == 42))) {
        func_L00_00670668();
    }
    moby_update_step_mp();
    serve_online();
    D_001DFC40.fA = 1;
    if (D_001DFC40.f8 != 0) {
        D_001DFC40.f8 = 0;
    }
    D_0021DD94 = 0;
    {
        Progress *progress = &level_progress[(current_level - 1) % 20];

        progress->f300 |= 4;
    }
    if (is_online_level(current_level) && current_level != 0) {
        func_L00_006A9470();
        game_state = 15;
    }
    level_frame_count = 0;
    if (current_level == 0) {
        func_L00_005FED90(0, 0, 0x400);
    } else if (is_multiplayer == 1) {
        func_L00_005FED90(4, 13, 0x400);
    }
    func_00489458(0);
    func_00159120();
    func_0047EFA8();
    if (game_state == 0 || game_state == 15 || game_state == 10) {
        func_00489478();
    }

    while (D_0021E69C == 0) {
        redraw = 0;
        fade = 0;
        add_time();
        D_002222D0 = 0;
        previous = game_state;
        func_L00_005B2BD0();
        func_004E7450(D_001170D0);
        func_004E7708();
        func_004E7688();
        func_004596E0();
        switch (game_state) {
        case 0:
        case 2:
            func_004597B8(1);
            break;
        default:
            func_004597B8(1);
            break;
        }
        gfx_put_draw_env();
        func_00157F98();
        if (D_00222084 == 0) {
            D_00222084 = 1;
            D_00222080 = progressive_scan;
        }
        switch (game_state) {
        case -1:
        case 0:
            switch (split_screen_layout) {
            case -1:
                break;
            case 0:
                D_0021DDA0 = 0;
                current_view = 0;
                func_00490878();
                func_00161CF0();
                func_L00_00676090();
                func_00161CF0();
                if (D_0021E1D8 == 1) {
                    add_time();
                    func_00490878();
                    func_L00_00676090();
                    func_00161CF0();
                }
                func_L00_005AF528();
                func_L00_005940A0();
                func_00161CF0();
                break;
            case 1 ... 3:
                func_L00_005962F8();
                if (D_0021E6AC != -1) {
                    D_0021E6B0 = split_screen_layout;
                    split_screen_layout = D_0021E6AC;
                    D_0021E6AC = -1;
                }
                break;
            }
            break;
        case 8:
            func_00490878();
            func_L00_0067FB70(0);
            func_L00_0067FAE0();
            break;
        case 12:
            func_00490878();
            func_L00_00676090();
            func_L00_005AF550();
            break;
        case 16:
            if (func_0047F870() == 10) {
                func_0015ADA8();
            }
            func_004E0858();
            func_004D3E28();
            break;
        case 10:
            func_00490878();
            func_L00_00707EA8();
            if (D_0021E69C == 0) {
                func_L00_00707F28();
            } else {
                func_L00_0061E2A0();
                func_00496A78(0);
                func_L00_0061E2D8();
            }
            func_L00_005AB748();
            break;
        case 7:
            func_00490878();
            func_L00_00676588();
            func_L00_005AF6F8();
            break;
        case 15: {
            s32 all;

            D_00222190[0] = D_00222190[1] = D_00222198[0] = D_00222198[1] = 1.0f;
            online_session_state.f7F4 = online_session_state.f218;
            all = 0;
            func_00161CF0();
            func_0015ADA8();
            if (online_session_state.f258 != 0) {
                if (D_0021E1EC != 0) {
                    D_0021E1E8 = 1500;
                    func_0047F568(0, 2, 0, 0, 0);
                    break;
                } else {
                    func_004494E8(1, 0);
                    func_L00_005B2E18();
                    D_0021E1EC = 1;
                }
            } else if (online_session_state.f250 != 0) {
                if (match_setup->f10E[0] != 8) {
                    s32 count = 0;
                    s32 i;

                    for (i = *hero_count_ptr + *D_0021DDA8; i < 10; i++) {
                        if (match_setup->f104[i] != 0xFF && match_setup->f10E[i] == 8) {
                            count++;
                        }
                    }
                    all = count == match_setup->f1A6 - *hero_count_ptr - *D_0021DDA8;
                }
            }
            if (online_session_state.f258 == 0) {
                s32 i;

                for (i = 0; i < 10; i++) {
                    Slot *slot = &D_01F31380[i];

                    if (slot->fA != 0 && slot->fE == 0 && slot->f8 == 0) {
                        func_0015EF00(slot);
                    }
                }
                if ((online_session_state.f250 == 0 && D_0021E1E4 == 0) || all) {
                    s32 count = 0;
                    s32 k;
                    Hero *hero;

                    for (k = 0, hero = hero_by_player[0]; k < 10; k++, hero = hero_by_player[k]) {
                        if (hero != 0 && hero->f2F28 != 0 && hero->f2F28->f4 != 0) {
                            count++;
                            online_session_state.f7CC[online_session_state.f6C9[hero->f2F28->f0]] = online_session_state.f218;
                        }
                    }
                    if (count == match_setup->f1A6 + *D_0021DDA8) {
                        s32 j;
                        Hero *hero;
                        D_0021E1E4 = 1;
                        for (j = 0, hero = &hero_list[0]; j < *hero_count_ptr; j++, hero = &hero_list[j]) {
                            if (online_session_state.f250 != 0) {
                                match_setup->f10E[hero->f2F10] = 8;
                                match_setup->f19C = online_session_state.f218 - 550;
                            } else {
                                s32 failed = 0;

                                ready.f6 = 8;
                                ready.f0 = hero->f2F10;
                                if (online_session_state.f258 == 0) {
                                    failed = dme_send_app(online_session_state.f7F8 | 0x40, online_session_state.f8, online_session_state.f254,
                                                           D_0021DBD8, 0x20, &ready);
                                }
                                if (failed != 0) {
                                    D_0021E1E4 = 0;
                                }
                            }
                        }
                    }
                }
                if (timer_tick(&D_0021E1E8)) {
                    match_setup->f10E[0] = 8;
                    match_setup->f19C = online_session_state.f218;
                    D_0021E1E8 = 1500;
                }
                if (match_setup->f10E[0] == 8) {
                    if (D_0021E1EC != 0) {
                        s32 j;

                        D_0021E1E4 = 0;
                        D_0021E1E8 = 1500;
                        func_0047F568(0, 2, 0, 0, 0);
                        for (j = 0; j < *hero_count_ptr; j++) {
                            mp_players[j].f468 = 2;
                        }
                    } else {
                        D_0021E1EC = 1;
                    }
                } else {
                    func_L00_005B2E18();
                }
            }
            func_L00_00675FE0();
            camera_update_all();
            func_L00_005AF528();
            if (frame_counter > 500) {
                s32 saved = font_current;
                const char *text;

                func_00454350(0);
                text = text_get(0x1DB2);
                func_00454A70(256.0f, 150.0f, 1.5f, 1.5f, 0x80808080, text, -1, 4, 0, 0x80000000, 0.0f,
                              0.0f);
                func_00454350(saved);
            }
            break;
        }
        case 1:
            func_004E5070(0, 0, 0, 0, 0, 0);
            break;
        case 2:
            func_00490878();
            func_L00_006772A0();
            func_L00_005AF578();
            func_L00_005B0A10();
            break;
        case 3:
            func_00490878();
            func_L00_0065B4F8();
            func_L00_005AF738();
            break;
        case 4:
            if (func_0047F870() == 10 || func_0047F870() == 16) {
                func_0015ADA8();
            }
            func_00490878();
            overlay_update();
            func_L00_005AF630();
            func_L00_005940A0();
            func_L00_005C63F8();
            break;
        case 5:
        case 6:
            func_00490878();
            break;
        case 9:
            func_00490878();
            func_L00_005969E8();
            func_L00_00596A08();
            break;
        case -2:
        case 18:
        default:
            break;
        }
        frame_counter++;
        func_004E7450(D_001170D0);
        func_L00_0061E1B0();
        func_L00_005F5028();
        if (game_state == 0) {
            func_L00_0059A0B0();
        }
        memcard_update();
        func_00464B60();
        if (is_multiplayer == 0 && D_0021E6B8 == 1) {
            func_L00_005956D0();
        }
        func_L00_00595720();
        joint_pool_compact();
        func_L00_005E0ED0();
        block_list_merge_free();
        func_004E7830(1);
        D_002222C8 = (f32)*(volatile u32 *)0x10000800 / (D_00171D38[0] == 1 ? 11520.0f : D_00171D38[0] == 0 ? 9600.0f : D_00171D38[0] == 2 ? 19200.0f : 0.0f);
        if (D_00346950.f18 == 0 && D_002222D0 == 0) {
            if (game_state == 0) {
                func_L00_00595A20();
                func_L00_0061DAA8();
            } else if (game_state == 2) {
                func_L00_00595D38();
                func_L00_0061DAA8();
            } else {
                sce_gs_sync_v(0);
                D_0021E1D8 = 0;
                D_0021E1DC = 0;
                level_frame_count++;
                func_L00_0061DAA8();
            }
            if (game_state != 3) {
                D_0021E6FA = 0;
            }
        }
        func_00448960();
        if (game_state == 0 && D_00346950.f18 != 0) {
            redraw = 1;
            fade = 1;
        }
        if (D_0021E6AC != -1) {
            s32 split = split_screen_layout == 0 && D_0021E6AC != 0;

            D_0021E6B0 = split_screen_layout;
            split_screen_layout = D_0021E6AC;
            D_0021E6AC = -1;
            if (split) {
                func_004E49D0();
            }
        }
        func_L00_00696418();
        if (level_asset_load.f11 != 0) {
            level_asset_load.f11 = 0;
            redraw = 1;
        }
        if (redraw) {
            func_L00_00595DB8(fade);
        } else {
            func_0047EFA8();
            if (game_state != previous) {
                frame_counter = 0;
            }
            if (D_002222D0 != 0) {
                func_004E7638();
            }
        }
        if (D_00222080 != progressive_scan) {
            D_00222080 = progressive_scan;
            func_00458670();
            if (progressive_scan != 0) {
                func_004588D0(0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
            } else {
                func_004588D0(0x200, 0x1A0, 0x200, 0x1C0, 0, 0);
            }
            screen_effects_init_forward();
        }
    }
    if (D_002222C0 != current_level) {
        D_0021DE18 = current_level;
    }
    func_L00_006A98C0();
    serve_online();
    func_004E25E8();
    func_0045FF50();
}
