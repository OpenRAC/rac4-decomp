/* cflags: @divpad */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Layout {
    char _p0[0x20];
    u8 *f20;
} Layout;
typedef struct Table {
    char _p0[0x64C];
    s32 f64C;
    char _p650[8];
    s32 f658;
    s32 f65C;
    char _p660[0x28];
    s32 f688;
    s32 f68C;
} Table;
typedef struct Options {
    s32 f0;
    char _p4[0xAF];
    u8 fB3;
    char _pB4[9];
    u8 fBD;
} Options;
typedef struct Pad {
    char _p0[0x1A0];
    s32 f1A0;
} Pad;
typedef struct Flags {
    char _p0[7];
    u8 f7;
    char _p8[0x20];
} Flags;
typedef struct Hero {
    char _p0[0x2E20];
    f32 f2E20;
} Hero;
typedef struct Block {
    char _p0[8];
    char f8[0x20];
    s32 f28[12];
    s32 f58[10];
} Block;
typedef struct Handles {
    char _p0[0x90];
    s32 f90[0x84];
} Handles;

extern s32 *hero_count_ptr;
extern u8 D_0021EF90;
extern u8 D_0021EE98;
extern s32 D_0021DD04;
extern s32 progressive_scan;
extern Layout D_0023AC00;
extern Table D_001C2040;
extern Options D_00171DB8;
extern Hero *hero_list[10];
extern Flags D_002069D0;
extern s32 pending_game_state;
extern s32 D_0021DE3C;
extern s32 D_0021EE40;
extern s32 D_002213E4;
extern s32 frame_counter;
extern s32 D_0021EE60;
extern u8 *D_0022140C;
extern u8 D_003D4F40[];
extern char *D_0021DAA0[2];
extern s32 D_0021DF08__pal;
extern void *D_0021DDF8;
extern s32 level_change_pending;
extern Pad *D_0021DE54;
extern Pad *D_0021DE58;
extern u64 D_0021DA80;
extern u8 D_001170D0[];
extern s32 D_0021DA30;
extern s32 D_001DFCF0[];
extern s32 D_0021E364;
extern s32 D_0021DB58;
extern s32 D_0023A900[];
extern f32 D_0021DE8C;
extern f32 D_002213E8;
extern s32 D_0021DD08;
extern Handles D_001D2280;
extern s32 D_002213E0;
s32 D_0021E270 = 0;
s32 D_0021E26C = 0;
u8 *D_0021E248 = 0;
u8 *D_0021E24C = 0;
u8 *D_0021E250 = 0;
u8 *D_0021E254 = 0;
s32 D_0021E258 = 0;
s32 D_0021E368 = 0x80000000;

extern void game_boot_init(void);
extern void func_00460720(void);
extern void func_00163550(s32);
extern u32 func_001638B0(s32, void *, u32, u32, u32, s32, s32);
extern void gfx_set_fill_color(s32, s32, s32);
extern void gfx_put_draw_env(void);
extern void func_00438320(void);
extern void func_00459CE0(s32);
extern void func_00448DC8(void);
extern s32 sce_gs_sync_v(s32);
extern void func_00459C20(void);
extern s32 func_0048A6E0(s32);
extern u32 func_0046A500(const void *, void *);
extern void func_00489938(u8 *, s32);
extern u8 *func_00438430(s32);
extern void func_00462B60(void);
extern void func_004381D8(u16);
extern void func_0047F8D8(void);
extern void func_00497240(void);
extern s32 func_00497278(void);
extern void func_00497888(s32, s32);
extern void func_00461540(void);
extern void func_00461870(void);
extern void func_00461940(void);
extern void func_004618E8(void);
extern void func_00159A30(s32, s32, u8 *);
extern void func_0045D258(s32, s32, s32);
extern void func_00461588(u8 *);
extern void func_004614E0(u8 *);
extern void func_00453E70(void *, u32);
extern void func_00458E88(void);
extern void func_004590E8(s32, s32, s32, s32, s32, s32);
extern void func_004E8378(u8 *);
extern void func_004E8630(void);
extern void func_004E85B0(void);
extern void func_00459EF8(void);
extern void func_00459FD0(s32);
extern void func_00491360(void);
extern void func_00438C68(void);
extern int func_004E8D80(u8 *, s32, s32, s32);
extern void func_0044A540(s32, s32, s32, s32, u64);
extern void func_004472B0(void);
extern void func_004492A8(s32);
extern s32 func_00506B70(s32);
extern void gui_sources_update(void);
extern void func_00497580(s32);
extern void func_00497660(void);
extern void func_004976D0(s32);
extern void func_00497698(void);
extern void func_004493D8(void);
extern s32 func_0049BE58(s32);
extern int func_0045D048(void *, s32);
extern int func_0045D188(void *);
extern void func_004E5F98(s32, s32, s32, s32, s32, s32);
extern void stream_update(void);
extern void func_004E17B8(void);
extern void func_00163598(f32);
extern void memcard_update(void);
extern void func_004653A0(void);
extern void func_004E8758(s32);
extern void func_00448FA0(void);
extern void func_001585A8(s32);
extern void func_004E3548(void);
extern void func_00460790(void);

// Starts the game: loads the start-up data, then runs the title screen's loop until a level is asked for and hands over to it.
void func_00438470(void) {
    u8 *data;
    u8 *texts;
    Hero *hero;
    s32 wide;
    s32 n;
    s32 i;
    s32 k;
    s32 h;
    s32 state;

    D_0021EF90 = 0;
    *hero_count_ptr = 1;
    D_0021EE98 = 1;
    *hero_count_ptr = 1;
    if (D_0021DD04 == 1 && D_0021DD08 != 1) {
        D_0021E270 = 7;
    }
    wide = progressive_scan;
    progressive_scan = 0;
    D_0021E26C = 1;
    game_boot_init();
    func_00460720();
    D_0021E248 = D_0023AC00.f20;
    D_0021E24C = D_0021E248 + 0x400000;
    D_0021E250 = D_0021E24C + 0x300000;
    D_0021E254 = D_0021E250 + 0x100000;
    func_00163550(1);
    func_001638B0(0, D_0021E24C, D_001C2040.f688 + D_001C2040.f64C, D_001C2040.f68C, 0, 0, 0);
    gfx_set_fill_color(0, 0, 0);
    gfx_put_draw_env();
    func_00459CE0(0);
    func_00448DC8();
    for (n = 0, hero = hero_list[0]; n < 10; n++, hero = hero_list[n]) {
        if (hero != 0) {
            hero->f2E20 = 1.0f;
        }
    }
    D_002069D0.f7 = 0;
    pending_game_state = -2;
    D_0021DE3C = 0;
    D_0021EE40 = 0;
    D_002213E4 = 0;
    frame_counter = 0;
    sce_gs_sync_v(0);
    func_00459C20();
    frame_counter = 0;
    sce_gs_sync_v(0);
    func_00459C20();
    func_0048A6E0(1);
    data = D_0021E24C;
    func_0046A500(data + ((Block *)data)->f58[8], D_0023AC00.f20);
    func_00489938(D_0023AC00.f20, 0);
    D_0021EE60 = 0x52;
    D_0022140C = D_003D4F40;
    for (i = 0; i < 4; i++) {
        func_0046A500(data + ((Block *)data)->f58[i * 2], func_00438430(i));
    }
    for (k = 0; k < 6; k++) {
        ((Block *)data)->f28[k * 2] -= 8;
    }
    D_0021DAA0[1] = ((Block *)data)->f8;
    func_00462B60();
    func_004381D8(D_00171DB8.fBD);
    func_0047F8D8();
    func_00497240();
    func_00497278();
    func_00497888(0, 2);
    func_00461540();
    func_00461870();
    func_00461940();
    func_004618E8();
    texts = D_0021E254;
    func_00159A30(D_001C2040.f658 + D_001C2040.f64C, D_001C2040.f65C, texts);
    func_0046A500(texts, D_0021E250);
    if (D_0021DDF8 != 0) {
        func_00453E70(D_0021DDF8, 0x10000);
    }
    progressive_scan = wide;
    if (wide == 1) {
        func_00458E88();
        func_004590E8(0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
    }
    while (level_change_pending == 0) {
        if (D_0021DE54->f1A0 != 0 || D_0021DE58->f1A0 != 0) {
            D_0021E258 = 0;
        }
        D_0021DA80 += *(volatile u32 *)0x10000800;
        *(volatile u32 *)0x10000800 = 0;
        func_004E8378(D_001170D0);
        func_004E8630();
        func_004E85B0();
        func_00459EF8();
        func_00459FD0(1);
        func_00438320();
        gfx_put_draw_env();
        func_00459CE0(0);
        state = D_0021DE3C;
        D_0021DA30 = D_001DFCF0[11];
        switch (state) {
        case -1:
        case 0:
            if (D_0021E26C != 0) {
                func_00491360();
                func_00438C68();
                break;
            }
            func_004E8D80(func_00438430(D_0021E364) + 0x10, D_001DFCF0[1], 0x200, 0x1A0);
            func_0044A540(0, 0x1A0, 0, 0x200, D_0021E368);
            func_00491360();
            if (D_0021E368 != 0) {
                D_0021E368 -= 0x1000000;
            }
            if (D_0021DF08__pal == 2) {
                *hero_count_ptr = 1;
                func_0045D258(0, 1, -1);
                func_00461540();
                func_00461588(D_0021E250);
                break;
            }
            func_004472B0();
            func_004492A8(0);
            func_004472B0();
            func_00506B70(0);
            func_004472B0();
            gui_sources_update();
            func_004472B0();
            func_00497580(0);
            func_004472B0();
            func_00497660();
            func_004472B0();
            func_004976D0(0);
            func_004472B0();
            func_00497698();
            func_004472B0();
            func_004493D8();
            func_004472B0();
            if (func_0049BE58(0) == 0x20) {
                if (++D_0021E258 > 6000) {
                    D_0023A900[0] = 1;
                    D_0021DB58 = 0;
                    if (D_00171DB8.fB3 != 0) {
                        func_0045D048(D_0023A900, 0x17);
                    } else {
                        func_0045D048(D_0023A900, 0x18);
                    }
                    func_0045D188(D_0023A900);
                    D_0021E258 = 0;
                }
            }
            break;
        case 1:
            func_004E5F98(0, 0, 0, 0, 0, 0);
            break;
        case 3:
        case 4:
        case 16:
            func_00491360();
            func_0048A6E0(0);
            stream_update();
            break;
        }
        D_002213E4++;
        func_004E17B8();
        func_00163598(D_0021DE8C);
        memcard_update();
        func_004653A0();
        func_004E8758(1);
        D_002213E8 = (f32)*(volatile u32 *)0x10000800 /
                     (D_00171DB8.f0 != 1 ? D_00171DB8.f0 / 2 * 9600.0f + 9600.0f : 11520.0f);
        func_00448FA0();
        func_0047F8D8();
        if (D_0021DE3C != state) {
            D_002213E4 = 0;
        }
        frame_counter++;
        sce_gs_sync_v(0);
    }
    for (h = 0; h < 0x84; h++) {
        if (D_001D2280.f90[h] != 0) {
            func_001585A8(D_001D2280.f90[h]);
            D_001D2280.f90[h] = 0;
        }
    }
    func_00461940();
    if ((u32)(D_002213E0 - 0x29) < 0xF || (u32)(D_002213E0 - 0x3D) < 0xF || D_002213E0 == 0) {
        func_00461588(D_0021E250);
    } else {
        func_004614E0(D_0021E250);
    }
    func_004E3548();
    func_00460790();
}
