/* cflags: @divpad */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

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
extern u8 D_0021EF10;
extern u8 D_0021EE18;
extern s32 D_0021DC84;
extern s32 progressive_scan;
extern Layout D_0023AB00;
extern Table D_001C2040;
extern Options D_00171D38;
extern Hero *hero_list[10];
extern Flags D_00206948;
extern s32 pending_game_state;
extern s32 game_state;
extern s32 D_0021EDC0;
extern s32 D_002212E4;
extern s32 frame_counter;
extern s32 D_0021EDE0;
extern u8 *D_0022130C;
extern u8 D_003D4F00[];
extern char *D_0021DA20[2];
extern s32 D_0021DE80;
extern void *D_0021DD70;
extern s32 level_change_pending;
extern Pad *D_0021DDCC;
extern Pad *D_0021DDD0;
extern u64 D_0021DA00;
extern u8 D_001170D0[];
extern s32 vram_alloc_ptr;
extern s32 D_001DFCF0[];
extern s32 D_0021E2E4;
extern s32 D_0021DAD8;
extern s32 D_0023A800[];
extern f32 D_0021DE04;
extern f32 D_002212E8;
extern Handles D_001D2200;
extern s32 D_002212E0;
s32 D_0021E1F0 = 0;
s32 D_0021E1EC = 0;
u8 *D_0021E1C8 = 0;
u8 *D_0021E1CC = 0;
u8 *D_0021E1D0 = 0;
u8 *D_0021E1D4 = 0;
s32 D_0021E1D8 = 0;
s32 D_0021E2E8 = 0x80000000;

extern void game_boot_init(void);
extern void func_0045FEE0(void);
extern void func_001634A8(s32);
extern u32 func_00163808(s32, void *, u32, u32, u32, s32, s32);
extern void gfx_set_fill_color(s32, s32, s32);
extern void gfx_put_draw_env(void);
extern void func_004594C8(s32);
extern void func_00448788(void);
extern s32 sce_gs_sync_v(s32);
extern void func_00459408(void);
extern s32 func_00489C28(s32);
extern u32 func_00469C40(const void *, void *);
extern void func_00488E80(u8 *, s32);
extern u8 *func_00437E70(s32);
extern void func_00462320(void);
extern void func_00437CD8(u16);
extern void func_0047EFA8(void);
extern void func_004965E8(void);
extern s32 func_00496620(void);
extern void func_00496C30(s32, s32);
extern void func_00460D00(void);
extern void func_00461030(void);
extern void func_00461100(void);
extern void func_004610A8(void);
extern void func_00159A00(s32, s32, u8 *);
extern void func_0045CA60(s32, s32, s32);
extern void func_00460D48(u8 *);
extern void func_00460CA0(u8 *);
extern void func_00453658(void *, u32);
extern void func_00458670(void);
extern void func_004588D0(s32, s32, s32, s32, s32, s32);
extern void func_004E7450(u8 *);
extern void func_004E7708(void);
extern void func_004E7688(void);
extern void func_004596E0(void);
extern void func_004597B8(s32);
extern void func_00490878(void);
extern void func_00438688(void);
extern int func_004E7E58(u8 *, s32, s32, s32);
extern void draw_screen_rect(s32, s32, s32, s32, u64);
extern void func_00446C70(void);
extern void func_00448C68(s32);
extern s32 gui_context_select(s32);
extern void gui_sources_update(void);
extern void func_00496928(s32);
extern void func_00496A08(void);
extern void func_00496A78(s32);
extern void func_00496A40(void);
extern void func_00448D98(void);
extern s32 func_0049B120(s32);
extern int func_0045C850(void *, s32);
extern int popup_queue_show_next(void *);
extern void func_004E5070(s32, s32, s32, s32, s32, s32);
extern void stream_update(void);
extern void func_004E0858(void);
extern void func_001634F0(f32);
extern void memcard_update(void);
extern void func_00464B60(void);
extern void func_004E7830(s32);
extern void func_00448960(void);
extern void func_00158598(s32);
extern void func_004E25E8(void);
extern void func_0045FF50(void);

// Starts the game: loads the start-up data, then runs the title screen's loop until a level is asked for and hands over to it.
void func_00437EB0(void) {
    u8 *data;
    u8 *texts;
    Hero *hero;
    s32 wide;
    s32 n;
    s32 i;
    s32 k;
    s32 h;
    s32 state;

    D_0021EF10 = 0;
    *hero_count_ptr = 1;
    D_0021EE18 = 1;
    *hero_count_ptr = 1;
    if (D_0021DC84 == 1) {
        D_0021E1F0 = 7;
    }
    wide = progressive_scan;
    progressive_scan = 0;
    D_0021E1EC = 1;
    game_boot_init();
    func_0045FEE0();
    D_0021E1C8 = D_0023AB00.f20;
    D_0021E1CC = D_0021E1C8 + 0x400000;
    D_0021E1D0 = D_0021E1CC + 0x300000;
    D_0021E1D4 = D_0021E1D0 + 0x100000;
    func_001634A8(1);
    func_00163808(0, D_0021E1CC, D_001C2040.f688 + D_001C2040.f64C, D_001C2040.f68C, 0, 0, 0);
    gfx_set_fill_color(0, 0, 0);
    gfx_put_draw_env();
    func_004594C8(0);
    func_00448788();
    for (n = 0, hero = hero_list[0]; n < 10; n++, hero = hero_list[n]) {
        if (hero != 0) {
            hero->f2E20 = 1.0f;
        }
    }
    D_00206948.f7 = 0;
    pending_game_state = -2;
    game_state = 0;
    D_0021EDC0 = 0;
    D_002212E4 = 0;
    frame_counter = 0;
    sce_gs_sync_v(0);
    func_00459408();
    frame_counter = 0;
    sce_gs_sync_v(0);
    func_00459408();
    func_00489C28(1);
    data = D_0021E1CC;
    func_00469C40(data + ((Block *)data)->f58[8], D_0023AB00.f20);
    func_00488E80(D_0023AB00.f20, 0);
    D_0021EDE0 = 0x52;
    D_0022130C = D_003D4F00;
    for (i = 0; i < 4; i++) {
        func_00469C40(data + ((Block *)data)->f58[i * 2], func_00437E70(i));
    }
    for (k = 0; k < 6; k++) {
        ((Block *)data)->f28[k * 2] -= 8;
    }
    D_0021DA20[1] = ((Block *)data)->f8;
    func_00462320();
    func_00437CD8(D_00171D38.fBD);
    func_0047EFA8();
    func_004965E8();
    func_00496620();
    func_00496C30(0, 2);
    func_00460D00();
    func_00461030();
    func_00461100();
    func_004610A8();
    texts = D_0021E1D4;
    func_00159A00(D_001C2040.f658 + D_001C2040.f64C, D_001C2040.f65C, texts);
    func_00469C40(texts, D_0021E1D0);
    if (D_0021DE80 == 2) {
        *hero_count_ptr = 1;
        func_0045CA60(0, 1, -1);
        func_00460D00();
        func_00460D48(D_0021E1D0);
    }
    if (D_0021DD70 != 0) {
        func_00453658(D_0021DD70, 0x10000);
    }
    progressive_scan = wide;
    if (wide == 1) {
        func_00458670();
        func_004588D0(0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
    }
    while (level_change_pending == 0) {
        if (D_0021DDCC->f1A0 != 0 || D_0021DDD0->f1A0 != 0) {
            D_0021E1D8 = 0;
        }
        D_0021DA00 += *(volatile u32 *)0x10000800;
        *(volatile u32 *)0x10000800 = 0;
        func_004E7450(D_001170D0);
        func_004E7708();
        func_004E7688();
        func_004596E0();
        func_004597B8(1);
        gfx_put_draw_env();
        func_004594C8(0);
        state = game_state;
        vram_alloc_ptr = D_001DFCF0[11];
        switch (state) {
        case -1:
        case 0:
            if (D_0021E1EC != 0) {
                func_00490878();
                func_00438688();
                break;
            }
            func_004E7E58(func_00437E70(D_0021E2E4) + 0x10, D_001DFCF0[1], 0x200, 0x1A0);
            draw_screen_rect(0, 0x1A0, 0, 0x200, D_0021E2E8);
            func_00490878();
            if (D_0021E2E8 != 0) {
                D_0021E2E8 -= 0x1000000;
            }
            func_00446C70();
            func_00448C68(0);
            func_00446C70();
            gui_context_select(0);
            func_00446C70();
            gui_sources_update();
            func_00446C70();
            func_00496928(0);
            func_00446C70();
            func_00496A08();
            func_00446C70();
            func_00496A78(0);
            func_00446C70();
            func_00496A40();
            func_00446C70();
            func_00448D98();
            func_00446C70();
            if (func_0049B120(0) == 0x20) {
                if (++D_0021E1D8 > 7200) {
                    D_0023A800[0] = 1;
                    D_0021DAD8 = 0;
                    if (D_00171D38.fB3 != 0) {
                        func_0045C850(D_0023A800, 0x17);
                    } else {
                        func_0045C850(D_0023A800, 0x18);
                    }
                    popup_queue_show_next(D_0023A800);
                    D_0021E1D8 = 0;
                }
            }
            break;
        case 1:
            func_004E5070(0, 0, 0, 0, 0, 0);
            break;
        case 3:
        case 4:
        case 16:
            func_00490878();
            func_00489C28(0);
            stream_update();
            break;
        }
        D_002212E4++;
        func_004E0858();
        func_001634F0(D_0021DE04);
        memcard_update();
        func_00464B60();
        func_004E7830(1);
        D_002212E8 = (f32)*(volatile u32 *)0x10000800 /
                     (D_00171D38.f0 != 1 ? D_00171D38.f0 / 2 * 9600.0f + 9600.0f : 11520.0f);
        func_00448960();
        func_0047EFA8();
        if (game_state != state) {
            D_002212E4 = 0;
        }
        frame_counter++;
        sce_gs_sync_v(0);
    }
    for (h = 0; h < 0x84; h++) {
        if (D_001D2200.f90[h] != 0) {
            func_00158598(D_001D2200.f90[h]);
            D_001D2200.f90[h] = 0;
        }
    }
    func_00461100();
    if ((u32)(D_002212E0 - 0x29) < 0xF || (u32)(D_002212E0 - 0x3D) < 0xF || D_002212E0 == 0) {
        func_00460D48(D_0021E1D0);
    } else {
        func_00460CA0(D_0021E1D0);
    }
    func_004E25E8();
    func_0045FF50();
}
