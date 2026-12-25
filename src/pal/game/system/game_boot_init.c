#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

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

extern Options D_00171DB8;
extern Profile D_001721E0;
extern Slots D_001DFCE0;
extern Vram D_001DFD70;
extern Toc D_001C20C0;
extern u8 D_0021DEF1;
extern s32 progressive_scan;
extern u8 D_0021DEA0;
u8 D_0021EF90 = 1;
extern s32 current_level;
extern u8 D_001599D8[];
extern u8 D_0010F1E0[];
extern u8 D_003D0760[];
extern u8 D_L01_00243900[];
extern u8 D_0023A900[];
extern u8 D_01F27658[];
extern u8 D_01E9A000[];

extern void func_00131968(void);
extern s32 sceDmaReset(s32);
extern void func_00458E88(void);
extern void func_0046A198__pal(void);
extern void func_00448990(s32);
extern void sceGsSyncVCallback(void *);
extern void func_004E8448(void);
extern void func_0045FF18(void);
extern void func_004E8560(void);
extern void func_004E8F90(void);
extern void func_00448DC8(void);
extern void func_001376B0(s32);
extern s32 cd_disk_ready_with_fallback(s32);
extern s32 func_0012CE00(void *);
extern s32 func_0012CDB0(void);
extern void func_00129D90(s32);
extern void disable_interrupts(void);
extern void sce_sif_init_iop_heap(void);
extern void enable_interrupts(void);
extern void sce_lf_reset(void);
extern void func_00460210__pal(void);
extern void func_0012B300(void);
extern void func_00159A30(s32, s32, void *);
extern void func_00126E20(s32);
extern void func_00466780(void *);
extern void func_004E8378(void *);
extern void func_00159A80(void *);
extern void func_0046A500(void *, s32);
extern void func_004618C0(void);
extern void func_00461340(s32);
extern void func_004E3818(void);
extern void func_00489970(void);
extern s32 func_0045E850__pal(s32);
extern void libc_strcpy(void *, s32);
extern void func_00159C90(void);
extern void func_004693B0(void);
extern void func_00448050(void);
extern void func_004481E8(void);
extern void func_004648C8(void);
extern s32 scf_get_language(void);
extern s32 func_00155628(void);
extern void fill_words(void *, s32, s32);
extern void func_00138E08(void *, s16, s16, s16, s32, s32, s16, s16);
extern void sceGsExecLoadImage(void *, void *);
extern s32 func_00131A08(s32, s32);
extern void func_004618E8(void);
extern void func_00461588(s32);
extern void func_004614E0(s32);
extern void func_0043A5B0(void);
extern void func_004606F8(s32);
extern void func_0045CF60(void *);

static __inline__ void reset_profile(s32 level) {
    D_001721E0.name[0] = 0;
    D_001721E0.f260 = 0;
    D_001721E0.f263 = 1;
    D_001721E0.f261 = 1;
    D_001721E0.f2C = 0;
    D_001721E0.f30 = level % 22;
}

/* Boot initialization: resets the video and IOP, loads the disc table and front end, sets up the
   default profile and video layout and applies the console language and screen type. */
void game_boot_init(void) {
    u32 buffer[512];
    u8 *load_address;

    func_00131968();
    sceDmaReset(1);
    D_0021DEA0 = 0xFF;
    if (!D_0021DEF1) {
        progressive_scan = 0;
        D_00171DB8.language = 0;
    }
    func_00458E88();
    func_0046A198__pal();
    func_00448990(1);
    sceGsSyncVCallback(D_001599D8);
    func_004E8448();
    func_0045FF18();
    func_004E8448();
    func_004E8560();
    func_004E8F90();
    func_00448DC8();
    func_001376B0(0);
    cd_disk_ready_with_fallback(0);
    while (!func_0012CE00(D_003D0760)) {}
    while (!func_0012CDB0()) {}
    func_00129D90(0);
    disable_interrupts();
    sce_sif_init_iop_heap();
    enable_interrupts();
    sce_lf_reset();
    func_001376B0(0);
    cd_disk_ready_with_fallback(0);
    func_00460210__pal();
    func_0012B300();
    D_00171DB8.state = 1;
    func_00159A30(1000, 1, buffer);
    func_00126E20(0);
    func_00466780(buffer);
    func_004E8378(D_0010F1E0);
    func_00159A80(D_01F27658);
    load_address = D_01E9A000 - (D_001C20C0.sectors << 11);
    func_00159A30(D_001C20C0.offset + D_001C20C0.base, D_001C20C0.sectors, load_address);
    func_0046A500(load_address, 0x1000000);
    func_004618C0();
    func_00461340(0x1000000);
    func_004E3818();
    func_00489970();
    reset_profile(1);
    libc_strcpy(D_001721E0.name, func_0045E850__pal(0x14BE));
    func_00159C90();
    cd_disk_ready_with_fallback(0);
    D_001DFD70.f30 = 0;
    D_001DFD70.f34 = 0x50000;
    D_001DFD70.f38 = 0xA0000;
    D_001DFD70.f3C = 0xC0000;
    D_001DFD70.f40 = 0xE0000;
    D_001DFD70.f44 = 0x110000;
    D_001DFD70.f48 = 0x1C0000;
    D_001DFD70.f4C = 0x1D0000;
    D_001DFD70.f50 = 0x1E0000;
    D_001DFCE0.f0 = -1;
    D_001DFCE0.f20 = -1;
    D_001DFCE0.f40 = -1;
    D_001DFCE0.f58 = -1;
    D_001DFCE0.f70 = -1;
    cd_disk_ready_with_fallback(0);
    func_004693B0();
    func_00448050();
    func_004481E8();
    func_004E8560();
    cd_disk_ready_with_fallback(0);
    func_004648C8();
    if (!D_0021DEF1) {
        switch (scf_get_language()) {
        case 2:
            D_00171DB8.screen = 2;
            break;
        case 3:
            D_00171DB8.screen = 4;
            break;
        case 4:
            D_00171DB8.screen = 3;
            break;
        case 5:
            D_00171DB8.screen = 5;
            break;
        case 1:
        default:
            D_00171DB8.screen = 0;
            break;
        }
    }
    if (!D_0021DEF1) {
        switch (func_00155628()) {
        case 1:
            D_00171DB8.language = 1;
            break;
        case 0:
        case 2:
            D_00171DB8.language = 0;
            break;
        }
    }
    fill_words(D_L01_00243900, 0x80808080, 0x100);
    func_00138E08(buffer, D_001DFD70.f10 >> 8, 1, 0, 0, 0, 8, 8);
    func_00126E20(0);
    sceGsExecLoadImage(buffer, D_L01_00243900);
    func_00131A08(0, 0);
    if (!D_0021EF90) {
        func_004618E8();
    } else {
        s32 level = current_level;

        if (level - 0x29 < 0xFu || level - 0x3D < 0xFu || level == 0 || level == 0x1A0A || level == 0x25EC) {
            func_00461588(0x1000000);
        } else {
            func_004614E0(0x1000000);
        }
    }
    func_0043A5B0();
    func_004606F8(0);
    *(volatile u32 *)0x10000810 = 0x82;
    *(volatile u32 *)0x10000800 = 0;
    func_0045CF60(D_0023A900);
}
