/* cflags: @divpad */
/* PAL counterpart of func_L00_00594458. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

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
extern Settings D_00171BC0;
extern s32 D_00171DB8[];
extern u8 D_00171C24[];
extern Net D_001721E0;
extern Fade D_001DFCC0;
extern Sounds D_001DFCE0;
extern Progress level_progress[];
extern u64 D_0021DA80;
extern s32 D_0021DC58;
extern s32 D_0021DDE4;
extern s32 D_0021DDE8;
extern s32 D_0021DE1C;
extern s32 current_view;
extern s32 D_0021DE28;
extern s32 *hero_count_ptr;
extern s32 *D_0021DE30;
extern s32 D_0021DE3C;
extern s32 current_level;
extern u8 D_0021DEA0;
extern s32 progressive_scan;
extern s32 D_0021DF08__pal;
extern s32 font_current;
extern Match *D_0021E070;
s32 D_0021E258 = 0;
s32 D_0021E25C = 0;
u8 D_0021E264 = 0;
s32 D_0021E268 = 1500;
extern u8 D_0021E26C;
extern s32 D_L00_0021E71C;
extern s32 D_L00_0021E720;
extern s32 D_L00_0021E724;
extern s32 D_L00_0021E738;
extern s32 split_screen_layout;
extern s32 D_L00_0021E72C;
extern s32 D_L00_0021E730;
extern s32 D_L00_0021E734;
extern u8 D_0021E77A;
extern s32 D_0021ECE0;
s32 D_00222184 = 0;
s32 D_00222188 = 0;
extern s32 D_L00_0022228C;
extern f32 D_L00_00222290[2];
extern f32 D_L00_00222298[2];
extern s32 D_L00_002223C0;
extern s32 frame_counter;
extern f32 D_L00_002223C8;
extern s32 D_L00_002223D0;
extern Match D_L00_00223540;
extern Camera D_L00_0022CB80[];
extern Cues D_L00_00240000;
extern Hero *D_L00_00343E78[];
extern Session D_L00_00346950;
extern Hero D_L00_00346BE0[];
extern Slot D_01F31380[];
extern s32 sce_gs_sync_v(s32);
extern s32 func_00157F98(void);
extern void func_00159120(void);
extern s32 func_0015ADC8(void);
extern void func_0015EF00(void *);
extern void func_00161CF0(void);
extern void camera_update_all(void);
extern void func_00448FA0(void);
extern void func_00449B28(s32, s32);
extern s32 func_00453CE8(s32 *);
extern void func_00454AB0(void);
extern void func_00454B68(s32);
extern void func_00455288(f32, f32, f32, f32, u64, const char *, s32, s32, s32, u64, f32, f32);
extern void func_00458E88(void);
extern void func_004590E8(s32, s32, s32, s32, s32, s32);
extern void gfx_put_draw_env(void);
extern void func_00459EF8(void);
extern void func_00459FD0(s32);
extern void overlay_update(void);
extern const char *func_0045E850(s32);
extern void func_00460720(void);
extern void func_00460790(void);
extern s32 func_004628C0(s32);
extern void func_004629A0(s32);
extern void func_00462A80(s32);
extern void func_004653A0(void);
extern void func_00497240(void);
extern s32 func_00497278(void);
extern void memcard_update(void);
extern void joint_pool_compact(void);
extern void func_0047F8D8(void);
extern s32 func_0047FEB0(s32, s32, s32, s32, s32);
extern s32 func_004801B8(void);
extern void func_00489F10(s32);
extern void func_00489F30__pal(void);
extern void func_00491360(void);
extern void func_004976D0(s32);
extern void func_004D4D38(void);
extern void func_004E17B8(void);
extern void func_004E3548(void);
extern void func_L00_006704C8(void);
extern void func_004E5F98(s32, s32, s32, s32, s32, s32);
extern void func_004E8378(u8 *);
extern void func_004E8560(void);
extern void func_004E85B0(void);
extern void func_004E8630(void);
extern void func_004E8758(s32);
extern s32 level_is_current_21_to_35(void);
extern s32 dme_send_app(s32, s32, s32, s32, s32, void *);
extern void func_L00_0066E0B8(void);
extern void func_L00_00593EC8(void);
extern void func_L00_005940A0(void);
extern void level_bss_clear(void);
extern void func_L00_005956D0(void);
extern void func_L00_00596148(void);
extern void func_L00_00596608(void);
extern void func_L00_00595D38(void);
extern void func_L00_00595DB8(s32);
extern void func_L00_005962F8(void);
extern void moby_update_step_mp(void);
extern void func_L00_005969E8(void);
extern void func_L00_00596A08(void);
extern void func_L00_005999D0(void);
extern void func_L00_0059ACB0(void);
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
extern void func_L00_005C76A0(void);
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
extern void func_L00_0065E8D0(void);
extern void func_L00_00670668(void);
extern void func_L00_00675FE0(void);
extern void func_L00_00679700(void);
extern void func_L00_00676588(void);
extern void func_L00_0067A910(void);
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
    D_0021DA80 += *(volatile u32 *)0x10000800;
    *(volatile u32 *)0x10000800 = 0;
}

/* Services the network and the voices in a menu or an online level. */
static inline void serve_online(void) {
    if (D_L00_0021E734 == 1) {
        func_00161CF0();
        func_0015ADC8();
    }
}

/* The level's main loop: sets up the level and its first game mode, then reads input, updates and draws each frame as
 * the mode asks until the level is left, and tears it down. Mode 15 counts the players that are ready and tells the
 * others when an online match can start. */
void func_L00_00594E80(void) {
    Ready ready;
    s32 previous;
    s32 redraw;
    s32 fade;

    if (current_level == 0 || (current_level >= 41 && current_level <= 79)) {
        D_L00_0021E734 = 1;
    }
    func_L00_00702E10();
    level_bss_clear();
    func_00460720();
    func_00454AB0();
    if (is_online_level(current_level)) {
        func_00161CF0();
        func_0015ADC8();
        D_L00_0021E734 = 1;
        split_screen_layout = *hero_count_ptr - 1;
        screen_effects_init_forward();
        D_0021ECE0 = 0;
    } else {
        D_L00_0021E734 = 0;
        if (level_is_current_21_to_35()) {
            *hero_count_ptr = 2;
            split_screen_layout = 1;
            D_L00_0021E738 = 1;
            screen_effects_init_forward();
        } else {
            *hero_count_ptr = 1;
            split_screen_layout = 0;
            D_L00_0021E738 = 0;
        }
        D_001721E0.f20 = *hero_count_ptr;
        D_0021E070 = &D_L00_00223540;
    }
    if (*hero_count_ptr >= 2) {
        func_L00_00593EC8();
    }
    if (current_level != 0) {
        if (is_arena(current_level) && D_001721E0.f25C == 0) {
            func_L00_006A9588();
        } else {
            func_L00_006A95F8();
        }
    }
    func_L00_0066E0B8();
    if (current_level == 0) {
        if (D_0021DF08__pal == 4 || (D_0021DF08__pal == 5 || D_0021DF08__pal == 1) || D_0021DF08__pal == 2) {
            D_L00_0021E720 = -2;
            D_L00_0021E724 = 10;
            D_0021DE3C = 0;
        } else {
            D_0021DE3C = 0;
            D_L00_0021E724 = 10;
            D_L00_0021E720 = 0;
            D_0021DF08__pal = 0;
        }
    } else {
        D_0021DE3C = 15;
        D_L00_0021E720 = 15;
        D_L00_0021E724 = 15;
    }
    if (D_L00_0021E734 == 0) {
        D_0021DE3C = 0;
        D_L00_0021E724 = -2;
        D_L00_0021E720 = 0;
    }
    frame_counter = 0;
    func_L00_005CB880();
    serve_online();
    if (D_L00_0021E734 == 0) {
        D_001DFCE0.f4 = D_L00_00240000.fB0;
        if (D_001DFCE0.f0 != D_00171BC0.f12) {
            menu_texture_bank_load(D_00171BC0.f12, 0);
        }
        if (D_L00_0021E734 == 0 && D_L00_0021E738 == 1) {
            D_001DFCE0.f24 = D_L00_00240000.fB4;
            if (D_001DFCE0.f20 != 5) {
                menu_texture_bank_load(D_00171BC0.f34, 1);
            }
        } else {
            D_001DFCE0.f20 = -1;
            D_L00_00240000.fAC = D_L00_00240000.fB0;
            D_001DFCE0.f24 = 0;
        }
        if (D_001DFCE0.f40 != D_00171C24[0]) {
            func_004628C0(D_00171C24[0]);
        }
        if (D_001DFCE0.f58 != D_0021DDE8) {
            func_004629A0(D_0021DDE8);
        }
        if (D_001DFCE0.f70 != D_0021DDE4) {
            func_00462A80(D_0021DDE4);
        }
    } else {
        D_001DFCE0.f0 = -1;
        D_001DFCE0.f20 = -1;
        D_001DFCE0.f4 = 0;
        D_001DFCE0.f24 = 0;
    }
    func_00497240();
    func_00497278();
    func_L00_005CFDA0(1, 0);
    if (D_L00_0021E734 == 1) {
        func_00161CF0();
        func_0015ADC8();
        if (current_level == 0) {
            func_L00_00707778();
        }
    }
    func_L00_005DB6B8();
    func_L00_005999D0();
    if ((D_L00_0021E734 == 0 && D_L00_0021E738 == 1) || *hero_count_ptr >= 2 ||
        (D_L00_0021E734 == 1 && (current_level == 45 || current_level == 42))) {
        func_L00_00670668();
    }
    moby_update_step_mp();
    serve_online();
    D_001DFCC0.fA = 1;
    if (D_001DFCC0.f8 != 0) {
        D_001DFCC0.f8 = 0;
    }
    D_0021DE1C = 0;
    {
        Progress *progress = &level_progress[(current_level - 1) % 20];

        progress->f300 |= 4;
    }
    if (is_online_level(current_level) && current_level != 0) {
        func_L00_006A9470();
        D_0021DE3C = 15;
    }
    D_L00_0022228C = 0;
    if (current_level == 0) {
        func_L00_005FED90(0, 0, 0x400);
    } else if (D_L00_0021E734 == 1) {
        func_L00_005FED90(4, 13, 0x400);
    }
    func_00489F10(0);
    func_00159120();
    func_0047F8D8();
    if (D_0021DE3C == 0 || D_0021DE3C == 15 || D_0021DE3C == 10) {
        func_00489F30__pal();
    }

    while (D_L00_0021E71C == 0) {
        redraw = 0;
        fade = 0;
        add_time();
        D_L00_002223D0 = 0;
        previous = D_0021DE3C;
        func_L00_005B2BD0();
        func_004E8378(D_001170D0);
        func_004E8630();
        func_004E85B0();
        func_00459EF8();
        switch (D_0021DE3C) {
        case 0:
        case 2:
            func_00459FD0(1);
            break;
        default:
            func_00459FD0(1);
            break;
        }
        gfx_put_draw_env();
        func_00157F98();
        if (D_00222188 == 0) {
            D_00222188 = 1;
            D_00222184 = progressive_scan;
        }
        switch (D_0021DE3C) {
        case -1:
        case 0:
            switch (split_screen_layout) {
            case -1:
                break;
            case 0:
                D_0021DE28 = 0;
                current_view = 0;
                func_00491360();
                func_00161CF0();
                func_L00_00679700();
                func_00161CF0();
                if (D_0021E258 == 1) {
                    add_time();
                    func_00491360();
                    func_L00_00679700();
                    func_00161CF0();
                }
                func_L00_005AF528();
                func_L00_005940A0();
                func_00161CF0();
                break;
            case 1 ... 3:
                func_L00_005962F8();
                if (D_L00_0021E72C != -1) {
                    D_L00_0021E730 = split_screen_layout;
                    split_screen_layout = D_L00_0021E72C;
                    D_L00_0021E72C = -1;
                }
                break;
            }
            break;
        case 8:
            func_00491360();
            func_L00_0067FB70(0);
            func_L00_0067FAE0();
            break;
        case 12:
            func_00491360();
            func_L00_00679700();
            func_L00_005AF550();
            break;
        case 16:
            if (func_004801B8() == 10) {
                func_0015ADC8();
            }
            func_004E17B8();
            func_004D4D38();
            break;
        case 10:
            func_00491360();
            func_L00_00707EA8();
            if (D_L00_0021E71C == 0) {
                func_L00_00707F28();
            } else {
                func_L00_0061E2A0();
                func_004976D0(0);
                func_L00_0061E2D8();
            }
            func_L00_005AB748();
            break;
        case 7:
            func_00491360();
            func_L00_00676588();
            func_L00_005AF6F8();
            break;
        case 15: {
            s32 all;

            D_L00_00222290[0] = D_L00_00222290[1] = D_L00_00222298[0] = D_L00_00222298[1] = 1.0f;
            D_001721E0.f7F4 = D_001721E0.f218;
            all = 0;
            func_00161CF0();
            func_0015ADC8();
            if (D_001721E0.f258 != 0) {
                if (D_0021E26C != 0) {
                    D_0021E268 = 1500;
                    func_0047FEB0(0, 2, 0, 0, 0);
                    break;
                } else {
                    func_00449B28(1, 0);
                    func_L00_005B2E18();
                    D_0021E26C = 1;
                }
            } else if (D_001721E0.f250 != 0) {
                if (D_0021E070->f10E[0] != 8) {
                    s32 count = 0;
                    s32 i;

                    for (i = *hero_count_ptr + *D_0021DE30; i < 10; i++) {
                        if (D_0021E070->f104[i] != 0xFF && D_0021E070->f10E[i] == 8) {
                            count++;
                        }
                    }
                    all = count == D_0021E070->f1A6 - *hero_count_ptr - *D_0021DE30;
                }
            }
            if (D_001721E0.f258 == 0) {
                s32 i;

                for (i = 0; i < 10; i++) {
                    Slot *slot = &D_01F31380[i];

                    if (slot->fA != 0 && slot->fE == 0 && slot->f8 == 0) {
                        func_0015EF00(slot);
                    }
                }
                if ((D_001721E0.f250 == 0 && D_0021E264 == 0) || all) {
                    s32 count = 0;
                    s32 k;
                    Hero *hero;

                    for (k = 0, hero = D_L00_00343E78[0]; k < 10; k++, hero = D_L00_00343E78[k]) {
                        if (hero != 0 && hero->f2F28 != 0 && hero->f2F28->f4 != 0) {
                            count++;
                            D_001721E0.f7CC[D_001721E0.f6C9[hero->f2F28->f0]] = D_001721E0.f218;
                        }
                    }
                    if (count == D_0021E070->f1A6 + *D_0021DE30) {
                        s32 j;
                        Hero *hero;
                        D_0021E264 = 1;
                        for (j = 0, hero = &D_L00_00346BE0[0]; j < *hero_count_ptr; j++, hero = &D_L00_00346BE0[j]) {
                            if (D_001721E0.f250 != 0) {
                                D_0021E070->f10E[hero->f2F10] = 8;
                                D_0021E070->f19C = D_001721E0.f218 - 550;
                            } else {
                                s32 failed = 0;

                                ready.f6 = 8;
                                ready.f0 = hero->f2F10;
                                if (D_001721E0.f258 == 0) {
                                    failed = dme_send_app(D_001721E0.f7F8 | 0x40, D_001721E0.f8, D_001721E0.f254,
                                                           D_0021DC58, 0x20, &ready);
                                }
                                if (failed != 0) {
                                    D_0021E264 = 0;
                                }
                            }
                        }
                    }
                }
                if (func_00453CE8(&D_0021E268)) {
                    D_0021E070->f10E[0] = 8;
                    D_0021E070->f19C = D_001721E0.f218;
                    D_0021E268 = 1500;
                }
                if (D_0021E070->f10E[0] == 8) {
                    if (D_0021E26C != 0) {
                        s32 j;

                        D_0021E264 = 0;
                        D_0021E268 = 1500;
                        func_0047FEB0(0, 2, 0, 0, 0);
                        for (j = 0; j < *hero_count_ptr; j++) {
                            D_L00_0022CB80[j].f468 = 2;
                        }
                    } else {
                        D_0021E26C = 1;
                    }
                } else {
                    func_L00_005B2E18();
                }
            }
            func_L00_00675FE0();
            camera_update_all();
            func_L00_005AF528();
            if (frame_counter > 417) {
                s32 saved = font_current;
                const char *text;

                func_00454B68(0);
                text = func_0045E850(0x1DB2);
                func_00455288(256.0f, 150.0f, 1.5f, 1.5f, 0x80808080, text, -1, 4, 0, 0x80000000, 0.0f,
                              0.0f);
                func_00454B68(saved);
            }
            break;
        }
        case 1:
            func_004E5F98(0, 0, 0, 0, 0, 0);
            break;
        case 2:
            func_00491360();
            func_L00_0067A910();
            func_L00_005AF578();
            func_L00_005B0A10();
            break;
        case 3:
            func_00491360();
            func_L00_0065E8D0();
            func_L00_005AF738();
            break;
        case 4:
            if (func_004801B8() == 10 || func_004801B8() == 16) {
                func_0015ADC8();
            }
            func_00491360();
            overlay_update();
            func_L00_005AF630();
            func_L00_005940A0();
            func_L00_005C76A0();
            break;
        case 5:
        case 6:
            func_00491360();
            break;
        case 9:
            func_00491360();
            func_L00_005969E8();
            func_L00_00596A08();
            break;
        case -2:
        case 18:
        default:
            break;
        }
        frame_counter++;
        func_004E8378(D_001170D0);
        func_L00_0061E1B0();
        func_L00_005F5028();
        if (D_0021DE3C == 0) {
            func_L00_0059ACB0();
        }
        memcard_update();
        func_004653A0();
        if (D_L00_0021E734 == 0 && D_L00_0021E738 == 1) {
            func_L00_005956D0();
        }
        func_L00_00596148();
        joint_pool_compact();
        func_L00_005E0ED0();
        block_list_merge_free();
        func_004E8758(1);
        D_L00_002223C8 = (f32)*(volatile u32 *)0x10000800 / (D_00171DB8[0] == 1 ? 11520.0f : D_00171DB8[0] == 0 ? 9600.0f : D_00171DB8[0] == 2 ? 19200.0f : 0.0f);
        if (D_L00_00346950.f18 == 0 && D_L00_002223D0 == 0) {
            if (D_0021DE3C == 0) {
                func_L00_00596608();
                func_L00_0061DAA8();
            } else if (D_0021DE3C == 2) {
                func_L00_00595D38();
                func_L00_0061DAA8();
            } else {
                sce_gs_sync_v(0);
                D_0021E258 = 0;
                D_0021E25C = 0;
                D_L00_0022228C++;
                func_L00_0061DAA8();
            }
            if (D_0021DE3C != 3) {
                D_0021E77A = 0;
            }
        }
        func_00448FA0();
        if (D_0021DE3C == 0 && D_L00_00346950.f18 != 0) {
            redraw = 1;
            fade = 1;
        }
        if (D_L00_0021E72C != -1) {
            s32 split = split_screen_layout == 0 && D_L00_0021E72C != 0;

            D_L00_0021E730 = split_screen_layout;
            split_screen_layout = D_L00_0021E72C;
            D_L00_0021E72C = -1;
            if (split) {
                func_L00_006704C8();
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
            func_0047F8D8();
            if (D_0021DE3C != previous) {
                frame_counter = 0;
            }
            if (D_L00_002223D0 != 0) {
                func_004E8560();
            }
        }
        if (D_00222184 != progressive_scan) {
            D_00222184 = progressive_scan;
            func_00458E88();
            if (progressive_scan != 0) {
                func_004590E8(0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
            } else {
                func_004590E8(0x200, 0x1A0, 0x200, 0x1C0, 0, 0);
            }
            screen_effects_init_forward();
        }
    }
    if (D_L00_002223C0 != current_level) {
        D_0021DEA0 = current_level;
    }
    func_L00_006A98C0();
    serve_online();
    func_004E3548();
    func_00460790();
}
