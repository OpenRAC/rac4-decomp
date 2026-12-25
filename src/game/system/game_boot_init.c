#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    s32 state;
    u8 pad4[0xAF];
    u8 language;
    u8 padB4[9];
    u8 screen;
} Options;

typedef struct {
    u8 pad0[0x2C];
    s32 f2C;
    s32 f30;
    u8 pad34[0xFE - 0x34];
    u8 name[0x260 - 0xFE];
    u8 f260;
    u8 f261;
    u8 pad262;
    u8 f263;
} Profile;

typedef struct {
    s32 f0;
    u8 pad4[0x1C];
    s32 f20;
    u8 pad24[0x1C];
    s32 f40;
    u8 pad44[0x14];
    s32 f58;
    u8 pad5C[0x14];
    s32 f70;
} Slots;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x30 - 0x14];
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
} Vram;

typedef struct {
    u8 pad0[0x64C];
    s32 base;
    u8 pad650[8];
    s32 offset;
    s32 sectors;
} Toc;

extern Options D_00171D38;
extern Profile online_session_state;
extern Slots D_001DFC60;
extern Vram D_001DFCF0;
extern Toc D_001C2040;
extern u8 D_0021DE69;
extern s32 progressive_scan;
extern u8 D_0021DE18;
u8 D_0021EF10 = 1;
extern s32 current_level;
extern u8 D_001599A8[];
extern u8 D_0010F1E0[];
extern u8 D_003D0720[];
extern u8 D_0023AC00[];
extern u8 D_0023A800[];
extern u8 D_01F27658[];
extern u8 D_01E9A000[];

extern void func_00131968(void);
extern s32 sceDmaReset(s32);
extern void func_00458670(void);
extern void func_004698D8(void);
extern void func_00448350(s32);
extern void sceGsSyncVCallback(void *);
extern void func_004E7520(void);
extern void func_0045F700(void);
extern void func_004E7638(void);
extern void gfx_install_dma_handlers(void);
extern void func_00448788(void);
extern void func_001376B0(s32);
extern s32 cd_disk_ready_with_fallback(s32);
extern s32 func_0012CE00(void *);
extern s32 func_0012CDB0(void);
extern void func_00129D90(s32);
extern void disable_interrupts(void);
extern void sce_sif_init_iop_heap(void);
extern void enable_interrupts(void);
extern void sce_lf_reset(void);
extern void func_0045F9F8(void);
extern void func_0012B300(void);
extern void func_00159A00(s32, s32, void *);
extern void func_00126E20(s32);
extern void func_00465F38(void *);
extern void func_004E7450(void *);
extern void func_00159A50(void *);
extern void func_00469C40(void *, s32);
extern void func_00461080(void);
extern void func_00460B00(s32);
extern void func_004E28F0(void);
extern void func_00488EB8(void);
extern s32 text_get(s32);
extern void libc_strcpy(void *, s32);
extern void func_00159C60(void);
extern void func_00468B20(void);
extern void func_00447A10(void);
extern void func_00447BA8(void);
extern void func_00464088(void);
extern s32 scf_get_language(void);
extern s32 func_00155628(void);
extern void fill_words(void *, s32, s32);
extern void func_00138E08(void *, s16, s16, s16, s32, s32, s16, s16);
extern void sceGsExecLoadImage(void *, void *);
extern s32 func_00131A08(s32, s32);
extern void func_004610A8(void);
extern void func_00460D48(s32);
extern void func_00460CA0(s32);
extern void func_00439FB8(void);
extern void func_0045FEB8(s32);
extern void func_0045C768(void *);

static __inline__ void reset_profile(s32 level) {
    online_session_state.f263 = 1;
    online_session_state.f261 = 1;
    online_session_state.name[0] = 0;
    online_session_state.f260 = 0;
    online_session_state.f2C = 0;
    online_session_state.f30 = level % 22;
}

/* Boot initialization: resets the video and IOP, loads the disc table and front end, sets up the
   default profile and video layout and applies the console language and screen type. */
void game_boot_init(void) {
    u32 buffer[512];
    u8 *load_address;

    func_00131968();
    sceDmaReset(1);
    D_0021DE18 = 0xFF;
    if (!D_0021DE69) {
        progressive_scan = 0;
        D_00171D38.language = 0;
    }
    func_00458670();
    func_004698D8();
    func_00448350(1);
    sceGsSyncVCallback(D_001599A8);
    func_004E7520();
    func_0045F700();
    func_004E7520();
    func_004E7638();
    gfx_install_dma_handlers();
    func_00448788();
    func_001376B0(0);
    cd_disk_ready_with_fallback(0);
    while (!func_0012CE00(D_003D0720)) {}
    while (!func_0012CDB0()) {}
    func_00129D90(0);
    disable_interrupts();
    sce_sif_init_iop_heap();
    enable_interrupts();
    sce_lf_reset();
    func_001376B0(0);
    cd_disk_ready_with_fallback(0);
    func_0045F9F8();
    func_0012B300();
    D_00171D38.state = 0;
    func_00159A00(1000, 1, buffer);
    func_00126E20(0);
    func_00465F38(buffer);
    func_004E7450(D_0010F1E0);
    func_00159A50(D_01F27658);
    load_address = D_01E9A000 - (D_001C2040.sectors << 11);
    func_00159A00(D_001C2040.offset + D_001C2040.base, D_001C2040.sectors, load_address);
    func_00469C40(load_address, 0x1000000);
    func_00461080();
    func_00460B00(0x1000000);
    func_004E28F0();
    func_00488EB8();
    reset_profile(1);
    libc_strcpy(online_session_state.name, text_get(0x14BE));
    func_00159C60();
    cd_disk_ready_with_fallback(0);
    D_001DFCF0.f30 = 0;
    D_001DFCF0.f34 = 0x50000;
    D_001DFCF0.f38 = 0xA0000;
    D_001DFCF0.f3C = 0xC0000;
    D_001DFCF0.f40 = 0xE0000;
    D_001DFCF0.f44 = 0x110000;
    D_001DFCF0.f48 = 0x1C0000;
    D_001DFCF0.f4C = 0x1D0000;
    D_001DFCF0.f50 = 0x1E0000;
    D_001DFC60.f0 = -1;
    D_001DFC60.f20 = -1;
    D_001DFC60.f40 = -1;
    D_001DFC60.f58 = -1;
    D_001DFC60.f70 = -1;
    cd_disk_ready_with_fallback(0);
    func_00468B20();
    func_00447A10();
    func_00447BA8();
    func_004E7638();
    cd_disk_ready_with_fallback(0);
    func_00464088();
    if (!D_0021DE69) {
        switch (scf_get_language()) {
        case 2:
            D_00171D38.screen = 2;
            break;
        case 3:
            D_00171D38.screen = 4;
            break;
        case 0:
        case 1:
            D_00171D38.screen = 0;
            break;
        default:
            D_00171D38.screen = 0;
            break;
        }
    }
    if (!D_0021DE69) {
        switch (func_00155628()) {
        case 1:
            D_00171D38.language = 1;
            break;
        case 0:
        case 2:
            D_00171D38.language = 0;
            break;
        }
    }
    fill_words(D_0023AC00, 0x80808080, 0x100);
    func_00138E08(buffer, D_001DFCF0.f10 >> 8, 1, 0, 0, 0, 8, 8);
    func_00126E20(0);
    sceGsExecLoadImage(buffer, D_0023AC00);
    func_00131A08(0, 0);
    if (!D_0021EF10) {
        func_004610A8();
    } else {
        s32 level = current_level;

        if (level - 0x29 < 0xFu || level - 0x3D < 0xFu || level == 0 || level == 0x1A0A || level == 0x25EC) {
            func_00460D48(0x1000000);
        } else {
            func_00460CA0(0x1000000);
        }
    }
    func_00439FB8();
    func_0045FEB8(0);
    *(volatile u32 *)0x10000810 = 0x82;
    *(volatile u32 *)0x10000800 = 0;
    func_0045C768(D_0023A800);
}
