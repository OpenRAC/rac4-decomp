/* cflags: @divpad -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad000[0x460];
    s32 tinted;
    u8 pad464[0x470 - 0x464];
} View;

typedef struct {
    u8 f0;
    u8 f1;
} Pages;

extern u8 D_00100AE0[];
extern s32 D_00171D38[];
extern s32 current_view;
extern s32 game_state;
extern Pages D_0021DE37;
u8 D_0021E3F4 = 0;
extern s32 D_0021E3F8;
u8 D_0021E410 = 0;
extern u8 D_0021E4C8;
extern s32 D_0021FFE4;
extern u8 D_00220000;
extern u8 D_00220001;
extern u8 D_00220002;
extern u8 D_00220003;
extern s32 D_002202B8;
extern s32 D_002202BC;
extern s32 D_002202D8;
extern s32 screen_effect_index;
extern s32 D_00222188;
extern f32 D_00222190;
extern f32 D_002221A0;
extern s32 D_002221D0;
extern s32 D_002221D4;
extern s32 D_002221D8;
extern s32 D_002221DC;
extern s32 D_002221E0;
extern s32 D_002221E4;
extern s32 D_00222224;
extern s32 D_00222228;
extern s32 D_00222250;
extern f32 D_002222CC;
extern s32 D_002222D8;
extern s32 D_00222304;
extern s32 D_00222D80;
extern View mp_players[];
extern vu0_q D_0023C7E0[];
extern u8 D_0023E940[];
extern u8 D_0032A4E0[];
extern u8 D_0032BF00[];
extern vu0_q D_004CB160[];

extern void func_00126E20(s32);
extern void camera_build_view_matrices(void);
extern void func_004472E0(s32);
extern void occlusion_update(void);
extern void func_00448788(void);
extern s32 func_00448A68(s32);
extern void func_00448C68(s32);
extern void func_00448D98(void);
extern void func_00449448(s32 *);
extern void func_00449840(void);
extern void func_00449BF8(s32, s32, s32, s32);
extern void gs_state_cache_begin(void *);
extern void gs_state_cache_end(void *);
extern void gs_set_blend_mode(s32 *, s32, s32, s32);
extern void func_004594C8(s32);
extern void moby_patch_gifs(void);
extern void func_0046D3A0(void);
extern s32 func_0047F550(s32);
extern void func_00490C50(void);
extern void func_00496A78(s32);
extern void tfrag_patch_gif_tags(void);
extern void func_004E2ED0(void);
extern void func_004E4000(void *);
extern void func_004E7450(u8 *);
extern void func_004E7830(s32);
extern void func_004E7990(s32, u64, s32);
extern void func_004E8298(u32);
extern void func_004F9B18(void);
extern void func_004FA8D0(void);
extern void func_004FAAA8(void);
extern void func_004FAFE8(void);
extern void func_004FB860(void);
extern void func_004FB940(void);
extern void func_004FE4A0(void);
extern void func_004FE4D8(void);
extern void func_L00_0059EEA8(void);
extern void func_L00_0059F8E8(s32);
extern void func_L00_005AB748(void);
extern void func_L00_005ADE50(void);
extern void func_L00_005AE498(void);
extern void mark_squares_draw(void);
extern void func_L00_005B0A10(void);
extern void func_L00_005B0C50(void);
extern void func_L00_005B0DE8(u8 *);
extern void func_L00_005B2DB8(void);
extern void func_L00_005C50F8(void);
extern void func_L00_005C95D0(void);
extern void func_L00_0061E2A0(void);
extern void func_L00_0061E2D8(void);
extern void func_L00_00666DF0(void);
extern void func_L00_00666EF8(void);
extern void func_L00_00668B80(void *);
extern void func_L00_006702E0(void);
extern void func_L00_006703A0(void);
extern void func_L00_00674160(void);
extern void func_L00_006794C8(void);
extern void func_L00_0068AC58(s32, s32, s32);
extern void func_L00_0068E1C0(void);

/* Builds and runs one frame of a view: every layer that D_00222188 switches on, the lists of draw
 * callbacks, the menus, the tint and the two fades. Then it takes the time of the frame, waits for each part of the chain and does the
 * work that follows it. */
void func_L00_005AECE8(s32 view) {
    f32 scale;
    s32 mode;
    f32 *fade;

    D_00222224 = view;
    D_00222228 = func_00448A68(view);
    func_004594C8(0);
    camera_build_view_matrices();
    occlusion_update();
    func_00448788();
    D_002222D8 = -1;
    D_002202B8 = 0;
    D_002202BC = 0;
    func_004F9B18();
    D_0021FFE4 = 0;
    if (D_00222D80 != 0 && (D_00222188 & 1)) {
        func_L00_005B2DB8();
    }
    if (D_00222188 & 2) {
        func_004E2ED0();
    }
    func_004E8298(0x2010000);
    if (D_00222188 & 4) {
        func_L00_006703A0();
    }
    func_004E8298(0x2020000);
    if ((D_00222188 & 0x20) && D_002221D0 != 0) {
        gs_state_cache_begin(D_0023E940);
        func_00448C68(1);
        func_00449448(&D_002221D0);
        func_00448D98();
        gs_state_cache_end(D_0023E940);
    }
    if (D_00222188 & 8) {
        func_L00_00666EF8();
    }
    func_004E8298(0x2040000);
    if (D_0021E410 != 0) {
        func_L00_005B0DE8(&D_0021E410);
    }
    if ((D_00222188 & 0x20) && D_002221D4 != 0) {
        gs_state_cache_begin(D_0023E940);
        func_00448C68(1);
        func_00449448(&D_002221D4);
        func_00448D98();
        gs_state_cache_end(D_0023E940);
    }
    if (D_00222188 & 0x10) {
        if (game_state == 2) {
            func_L00_005ADE50();
        } else if (D_0021E4C8 != 0) {
            func_L00_005AE498();
        } else {
            func_0046D3A0();
        }
    }
    func_004E8298(0x2080000);
    func_00448C68(0);
    if (D_00222188 & 0x20) {
        gs_state_cache_begin(D_0023E940);
        if (D_002221D8 != 0) {
            func_00449448(&D_002221D8);
        }
        gs_set_blend_mode(&D_00222250, 0, 1, 1);
        func_L00_0059EEA8();
        mark_squares_draw();
        gs_state_cache_end(D_0023E940);
        func_L00_006794C8();
        func_004E7990(8, 5, 0);
        func_004E7990(0x47, 0x53001, 0);
        func_00126E20(0);
        func_004FE4A0();
        func_00490C50();
        func_004FE4D8();
        D_002222D8 = 9;
        func_004E7990(0x47, 0x5360B, 0);
        if (D_002221DC != 0) {
            gs_state_cache_begin(D_0023E940);
            func_00449448(&D_002221DC);
            gs_state_cache_end(D_0023E940);
        }
        func_00448D98();
        func_004FB860();
        if (D_0021DE37.f0 != 0) {
            D_002202B8 |= 1;
        }
        if (D_002202B8 != 0) {
            func_004FA8D0();
            if (D_002202B8 != 0) {
                func_004FAAA8();
            }
        }
        if (D_002202D8 != 0) {
            func_004FAFE8();
            D_002202D8 = 0;
        }
        if (screen_effect_index != 0) {
            func_L00_0068E1C0();
        }
        if (D_0021DE37.f1 == 1) {
            func_L00_0068AC58(0x80, 0x80, 0x80);
        } else if (D_0021DE37.f1 == 2) {
            func_L00_0068AC58(0x80, 0x80, 0x64);
        }
        func_004FB940();
        gs_state_cache_begin(D_0023E940);
        func_00448C68(0);
        if (D_002221E0 != 0) {
            func_00449448(&D_002221E0);
        }
        if (D_002221E4 != 0) {
            func_00449448(&D_002221E4);
        }
        gs_set_blend_mode(&D_00222250, 2, 1, 1);
        func_L00_0059F8E8(view);
        func_00448D98();
        gs_state_cache_end(D_0023E940);
    }
    func_L00_005C50F8();
    func_L00_006794C8();
    if ((D_00222188 & 0x180) && func_0047F550(3) == 0) {
        func_00448C68(0);
        func_004E7990(0x47, 0x33001, 0);
        if (D_00222188 & 0x80) {
            func_L00_0061E2A0();
            func_00496A78(current_view);
            func_L00_0061E2D8();
            func_L00_005C95D0();
            func_L00_005B0A10();
        }
        func_00448D98();
    }
    if (D_00222188 & 0x40) {
        func_004E7990(0x42, 0x8000000044, 0);
        if (((View *)(view * sizeof(View) + (s32)mp_players))->tinted != 0) {
            func_00449BF8(D_00220000, D_00220001, D_00220002, D_00220003);
        }
        fade = &(&D_00222190)[view];
        if (*fade > 0.0f) {
            *fade = *fade < 1.0f ? *fade : 1.0f;
            func_00449BF8(0, 0, 0, *fade * 128.0f);
        }
        fade = &(&D_002221A0)[view];
        if (*fade > 0.0f) {
            *fade = *fade < 1.0f ? *fade : 1.0f;
            func_00449BF8(0xFF, 0xFF, 0xFF, *fade * 128.0f);
        }
        if (D_0021E3F4 != 0 && D_0021E3F8 != 0) {
            func_L00_005B0C50();
        }
    }
    if (game_state == 2) {
        func_00449840();
    }
    func_004E7450(D_00100AE0);
    func_00126E20(0);
    mode = D_00171D38[0];
    if (mode != 1) {
        if (mode != 0) {
            if (mode == 2) {
                scale = 0.000052083334f;
            } else {
                scale = 0.0f;
            }
        } else {
            scale = 0.00010416667f;
        }
    } else {
        scale = 0.000086805556f;
    }
    D_002222CC = *(volatile u32 *)0x10000800 * scale;
    func_004E7830(2);
    if (D_00222188 & 2) {
        func_004FE4A0();
        func_004E4000(D_0032BF00);
        tfrag_patch_gif_tags();
        func_004FE4D8();
    }
    func_004E7830(4);
    if (D_00222188 & 4) {
        vu0_q *from = D_0023C7E0;
        vu0_q *to = D_004CB160;

        to[0] = from[0];
        to[1] = from[-1];
        to[2] = from[2];
        func_004FE4A0();
        func_L00_00674160();
        func_004FE4D8();
        func_L00_006702E0();
    }
    func_004E7830(8);
    if (D_00222188 & 8) {
        func_004FE4A0();
        func_L00_00668B80(D_0032A4E0);
        func_004FE4D8();
        func_L00_00666DF0();
    }
    func_004E7830(0x10);
    if (D_00222188 & 0x10) {
        moby_patch_gifs();
    }
    func_004472E0(view);
    D_00222304 = 0;
    func_L00_005AB748();
}
