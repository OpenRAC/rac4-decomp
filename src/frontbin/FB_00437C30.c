/* cflags: @divpad */
#include "common.h"
#include "names/core.h"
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
    char _p8[0x1C];
    s32 f24;
    char _p28[0x14];
    s16 f3C;
    char _p3E[2];
    u8 f40;
    u8 f41;
    u8 f42;
    u8 f43;
    s32 f44;
    char _p48[6];
    s16 f4E;
    char _p50[0x1C];
    s32 f6C;
    char _p70[6];
    s16 f76;
    char _p78[0x44];
    s32 fBC;
    char _pC0[6];
    s16 fC6;
} Flags;
typedef struct Slots {
    s32 f0;
    char _p4[0x1C];
    s32 f20;
    char _p24[0x1C];
    s32 f40;
    char _p44[0x14];
    s32 f58;
    char _p5C[0x14];
    s32 f70;
} Slots;
typedef struct Port {
    char _p0[0x56C];
    s32 f56C;
    char _p570[0x50];
} Port;
/* Clears one word of each of the eight ports. */
static __inline__ void clear_ports(Port *ports) {
    s32 *word = &ports->f56C;
    s32 n = 0;

    for (;;) {
        *word = 0;
        n++;
        word += sizeof(Port) / sizeof(*word);
        if (n >= 8) {
            return;
        }
    }
}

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
extern u8 D_0021EF00;
extern u8 D_0021EE08;
extern Layout D_0023A900;
extern Table D_001C2040;
extern Options D_00171D38;
extern Hero *D_003365B8[10];
extern Flags D_00206948;
extern s32 D_0021EDB4;
extern s32 game_state;
extern s32 D_0021EDB0;
extern s32 D_002212E4;
extern s32 D_002211CC;
extern s32 D_0021EDD0;
extern u8 *D_0022130C;
extern u8 D_003D4CC0[];
extern char *D_0021DA20[2];
extern s32 D_0021DE80;
extern void *D_0021DD70;
extern s32 D_0021EDAC;
extern Pad *D_0021DDCC;
extern Pad *D_0021DDD0;
extern u64 D_0021DA00;
extern u8 D_001170D0[];
extern s32 vram_alloc_ptr;
extern s32 vram_alloc_base;
extern Slots D_001DFC60;
extern Port main_pad[8];
extern s32 D_001DFCF0[];
extern s32 D_0021E2E4;
extern s32 D_0021DAD8;
extern s32 D_0023A600[];
extern f32 D_0021DE04;
extern f32 D_002212E8;
extern Handles D_001D2200;
extern s32 D_002212E0;
s32 D_0021E1EC = 0;
u8 *D_0021E1C8 = 0;
u8 *D_0021E1CC = 0;
u8 *D_0021E1D0 = 0;
u8 *D_0021E1D4 = 0;
s32 D_0021E1D8 = 0;
s32 D_0021E2E8 = 0x80000000;

extern void func_FB_00453918(void);
extern void func_FB_004E15E0(void);
extern void func_001637F0(void);
extern void func_FB_004E61B0(void);
extern void func_FB_0045ED80(void);
extern void func_FB_00447090(void);
extern void func_FB_004E62C8(void);
extern void func_FB_004E6CF8(void);
extern void func_FB_00463070(void);
extern void func_FB_0045F080(void);
extern void func_001634A8(s32);
extern u32 func_00163808(s32, void *, u32, u32, u32, s32, s32);
extern void func_FB_00458A58(s32, s32, s32);
extern void func_FB_00458AB0(void);
extern void func_FB_00458B48(s32);
extern void func_FB_00447E08(void);
extern s32 sce_gs_sync_v(s32);
extern void func_FB_00458A88(void);
extern s32 func_FB_00488978(s32);
extern u32 func_FB_00468A00(const void *, void *);
extern void func_FB_00487C40(u8 *, s32);
extern u8 *func_FB_00437BF0(s32);
extern void func_FB_00461308(void);
extern void func_FB_00437A58(u16);
extern void func_FB_0047DD68(void);
extern void func_FB_004952D8(void);
extern s32 func_FB_00495310(void);
extern void func_FB_00495920(s32, s32);
extern void func_FB_0045FD08(void);
extern void func_FB_00460038(void);
extern void func_FB_004600E8(void);
extern void func_FB_00460090(void);
extern void func_00159A00(s32, s32, u8 *);
extern void func_FB_0045C0E0(s32, s32, s32);
extern void func_FB_0045FD50(u8 *);
extern void func_FB_0045FCA8(u8 *);
extern void func_FB_00452CD8(void *, u32);
extern void func_FB_004E60E0(u8 *);
extern void func_FB_004E6398(void);
extern void func_FB_004E6318(void);
extern void func_FB_00458D60(void);
extern void func_FB_00458E38(s32);
extern void func_FB_0048F568(void);
extern void func_FB_004384C0(void);
extern int func_FB_004E6AE8(u8 *, s32, s32, s32);
extern void func_FB_00449518(s32, s32, s32, s32, u64);
extern void func_FB_004462F0(void);
extern void func_FB_004482E8(s32);
extern s32 func_FB_00504768(s32);
extern void func_FB_004955D8(void);
extern void func_FB_00495618(s32);
extern void func_FB_004956F8(void);
extern void func_FB_00495768(s32);
extern void func_FB_00495730(void);
extern void func_FB_00448418(void);
extern s32 func_FB_00499E10(s32);
extern int func_FB_0045BED0(void *, s32);
extern int func_FB_0045C010(void *);
extern void func_FB_004E3D00(s32, s32, s32, s32, s32, s32);
extern void func_FB_00488490(void);
extern void func_FB_004DF548(void);
extern void func_001634F0(f32);
extern void func_FB_00465158(void);
extern void func_FB_00463B48(void);
extern void func_FB_004E64C0(s32);
extern void func_FB_00447FE0(void);
extern void func_00158598(s32);
extern void func_FB_004E12D8(void);
extern void func_FB_0045F0F0(void);

// Starts the game: loads the start-up data, then runs the title screen's loop until a level is asked for and hands over to it.
void func_FB_00437C30(void) {
    u8 *data;
    u8 *texts;
    Hero *hero;
    s32 n;
    s32 i;
    s32 k;
    s32 h;
    s32 state;

    D_0021EF00 = 0;
    *hero_count_ptr = 1;
    D_0021EE08 = 1;
    *hero_count_ptr = 1;
    D_0021E1EC = 1;
    func_FB_00453918();
    clear_ports(main_pad);
    func_FB_004E15E0();
    func_001637F0();
    func_FB_004E61B0();
    func_FB_0045ED80();
    vram_alloc_ptr = D_001DFCF0[11];
    vram_alloc_base = D_001DFCF0[11];
    D_001DFCF0[13] = 0x50000;
    D_001DFCF0[14] = 0xA0000;
    D_001DFCF0[15] = 0xC0000;
    D_001DFCF0[16] = 0xE0000;
    D_001DFCF0[17] = 0x110000;
    D_001DFCF0[18] = 0x1C0000;
    D_001DFCF0[19] = 0x1D0000;
    D_001DFCF0[12] = 0;
    D_001DFC60.f20 = -1;
    D_001DFC60.f40 = -1;
    D_001DFC60.f58 = -1;
    D_001DFC60.f0 = -1;
    D_001DFC60.f70 = -1;
    D_00206948.f24 = -1;
    D_00206948.f3C = -1;
    D_00206948.f41 = 0;
    D_00206948.f42 = 0;
    D_00206948.f43 = 0;
    D_00206948.f44 = 0;
    D_00206948.f4E = 0;
    D_00206948.f6C = 0;
    D_00206948.f76 = 0;
    D_00206948.fBC = 0;
    D_00206948.fC6 = 0;
    D_001DFCF0[20] = 0x1E0000;
    D_00206948.f40 = 0x20;
    D_00206948.f3C = -1;

    func_FB_00447090();
    func_FB_004E62C8();
    func_FB_004E6CF8();
    func_FB_00463070();
    func_FB_0045F080();
    D_0021E1C8 = D_0023A900.f20;
    D_0021E1CC = D_0021E1C8 + 0x400000;
    D_0021E1D0 = D_0021E1CC + 0x300000;
    D_0021E1D4 = D_0021E1D0 + 0x100000;
    func_001634A8(1);
    func_00163808(0, D_0021E1CC, D_001C2040.f688 + D_001C2040.f64C, D_001C2040.f68C, 0, 0, 0);
    func_FB_00458A58(0, 0, 0);
    func_FB_00458AB0();
    func_FB_00458B48(0);
    func_FB_00447E08();
    for (n = 0, hero = D_003365B8[0]; n < 10; n++, hero = D_003365B8[n]) {
        if (hero != 0) {
            hero->f2E20 = 1.0f;
        }
    }
    D_00206948.f7 = 0;
    D_0021EDB4 = -2;
    game_state = 0;
    D_0021EDB0 = 0;
    D_002212E4 = 0;
    D_002211CC = 0;
    sce_gs_sync_v(0);
    func_FB_00458A88();
    D_002211CC = 0;
    sce_gs_sync_v(0);
    func_FB_00458A88();
    func_FB_00488978(1);
    data = D_0021E1CC;
    func_FB_00468A00(data + ((Block *)data)->f58[8], D_0023A900.f20);
    func_FB_00487C40(D_0023A900.f20, 0);
    D_0021EDD0 = 0x52;
    D_0022130C = D_003D4CC0;
    for (i = 0; i < 4; i++) {
        func_FB_00468A00(data + ((Block *)data)->f58[i * 2], func_FB_00437BF0(i));
    }
    for (k = 0; k < 6; k++) {
        ((Block *)data)->f28[k * 2] -= 8;
    }
    D_0021DA20[1] = ((Block *)data)->f8;
    func_FB_00461308();
    func_FB_00437A58(D_00171D38.fBD);
    func_FB_0047DD68();
    func_FB_004952D8();
    func_FB_00495310();
    func_FB_00495920(0, 2);
    func_FB_0045FD08();
    func_FB_00460038();
    func_FB_004600E8();
    func_FB_00460090();
    texts = D_0021E1D4;
    func_00159A00(D_001C2040.f658 + D_001C2040.f64C, D_001C2040.f65C, texts);
    func_FB_00468A00(texts, D_0021E1D0);
    if (D_0021DE80 == 2) {
        *hero_count_ptr = 1;
        func_FB_0045C0E0(0, 1, -1);
        func_FB_0045FD08();
        func_FB_0045FD50(D_0021E1D0);
    }
    if (D_0021DD70 != 0) {
        func_FB_00452CD8(D_0021DD70, 0x10000);
    }
    while (D_0021EDAC == 0) {
        if (D_0021DDCC->f1A0 != 0 || D_0021DDD0->f1A0 != 0) {
            D_0021E1D8 = 0;
        }
        D_0021DA00 += *(volatile u32 *)0x10000800;
        *(volatile u32 *)0x10000800 = 0;
        func_FB_004E60E0(D_001170D0);
        func_FB_004E6398();
        func_FB_004E6318();
        func_FB_00458D60();
        func_FB_00458E38(1);
        func_FB_00458AB0();
        func_FB_00458B48(0);
        state = game_state;
        vram_alloc_ptr = D_001DFCF0[11];
        switch (state) {
        case -1:
        case 0:
            if (D_0021E1EC != 0) {
                func_FB_0048F568();
                func_FB_004384C0();
                break;
            }
            func_FB_004E6AE8(func_FB_00437BF0(D_0021E2E4) + 0x10, D_001DFCF0[1], 0x200, 0x1A0);
            func_FB_00449518(0, 0x1A0, 0, 0x200, D_0021E2E8);
            func_FB_0048F568();
            if (D_0021E2E8 != 0) {
                D_0021E2E8 -= 0x1000000;
            }
            func_FB_004462F0();
            func_FB_004482E8(0);
            func_FB_004462F0();
            func_FB_00504768(0);
            func_FB_004462F0();
            func_FB_004955D8();
            func_FB_004462F0();
            func_FB_00495618(0);
            func_FB_004462F0();
            func_FB_004956F8();
            func_FB_004462F0();
            func_FB_00495768(0);
            func_FB_004462F0();
            func_FB_00495730();
            func_FB_004462F0();
            func_FB_00448418();
            func_FB_004462F0();
            if (func_FB_00499E10(0) == 0x20) {
                if (++D_0021E1D8 > 7200) {
                    D_0023A600[0] = 1;
                    D_0021DAD8 = 0;
                    if (D_00171D38.fB3 != 0) {
                        func_FB_0045BED0(D_0023A600, 0x17);
                    } else {
                        func_FB_0045BED0(D_0023A600, 0x18);
                    }
                    func_FB_0045C010(D_0023A600);
                    D_0021E1D8 = 0;
                }
            }
            break;
        case 1:
            func_FB_004E3D00(0, 0, 0, 0, 0, 0);
            break;
        case 3:
        case 4:
        case 16:
            func_FB_0048F568();
            func_FB_00488978(0);
            func_FB_00488490();
            break;
        }
        D_002212E4++;
        func_FB_004DF548();
        func_001634F0(D_0021DE04);
        func_FB_00465158();
        func_FB_00463B48();
        func_FB_004E64C0(1);
        D_002212E8 = (f32)*(volatile u32 *)0x10000800 /
                     (D_00171D38.f0 != 1 ? D_00171D38.f0 / 2 * 9600.0f + 9600.0f : 11520.0f);
        func_FB_00447FE0();
        func_FB_0047DD68();
        if (game_state != state) {
            D_002212E4 = 0;
        }
        D_002211CC++;
        sce_gs_sync_v(0);
    }
    for (h = 0; h < 0x84; h++) {
        if (D_001D2200.f90[h] != 0) {
            func_00158598(D_001D2200.f90[h]);
            D_001D2200.f90[h] = 0;
        }
    }
    func_FB_004600E8();
    if ((u32)(D_002212E0 - 0x29) < 0xF || (u32)(D_002212E0 - 0x3D) < 0xF || D_002212E0 == 0) {
        func_FB_0045FD50(D_0021E1D0);
    } else {
        func_FB_0045FCA8(D_0021E1D0);
    }
    func_FB_004E12D8();
    func_FB_0045F0F0();
}
