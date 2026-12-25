/* cflags: @divpad */
#include "common.h"
#include "names/pal/core.h"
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
extern u8 D_0021EF80;
extern u8 D_0021EE88;
extern Layout D_0023A980;
extern Table D_001C20C0;
extern Options D_00171DB8;
extern Hero *D_00336538[10];
extern Flags D_002069D0;
extern s32 D_0021EE34;
extern s32 D_0021DE3C;
extern s32 D_0021EE30;
extern s32 D_00221364;
extern s32 D_0022124C;
extern s32 D_FB_0021EE50;
extern u8 *D_0022138C;
extern u8 D_003D4C80[];
extern char *D_0021DAA0[2];
extern s32 D_0021DF08__pal;
extern void *D_0021DDF8;
extern s32 D_0021EE2C;
extern Pad *D_0021DE54;
extern Pad *D_0021DE58;
extern u64 D_0021DA80;
extern u8 D_001170D0[];
extern s32 vram_alloc_ptr;
extern s32 vram_alloc_base;
extern Slots D_001DFCE0;
extern Port main_pad[8];
extern s32 D_001DFD70[];
extern s32 D_0021E364;
extern s32 D_0021DB58;
extern s32 D_0023A680[];
extern f32 D_0021DE8C;
extern f32 D_00221368;
extern Handles D_001D2280;
extern s32 D_00221360;
s32 D_0021E26C = 0;
u8 *D_0021E248 = 0;
u8 *D_0021E24C = 0;
u8 *D_0021E250 = 0;
u8 *D_0021E254 = 0;
s32 D_0021E258 = 0;
s32 D_0021E368 = 0x80000000;

extern void func_FB_00454358(void);
extern void func_FB_004E3178(void);
extern void func_00163898(void);
extern void func_FB_004E7D48(void);
extern void func_FB_0045F7C0(void);
extern void func_FB_004478F8(void);
extern void func_FB_004E7E60(void);
extern void func_FB_004E8890(void);
extern void func_FB_00464170(void);
extern void func_FB_0045FFC8(void);
extern void func_00163550(s32);
extern u32 func_001638B0(s32, void *, u32, u32, u32, s32, s32);
extern void func_FB_00459498(s32, s32, s32);
extern void func_FB_004594F0(void);
extern void func_FB_00459588(s32);
extern void func_FB_00448670(void);
extern s32 sce_gs_sync_v(s32);
extern void func_FB_004594C8(void);
extern s32 func_FB_00489FA0(s32);
extern u32 func_FB_00469DC0(const void *, void *);
extern void func_FB_004891F8(u8 *, s32);
extern u8 *func_FB_004381B0(s32);
extern void func_FB_00462408(void);
extern void func_FB_00437F58(u16);
extern void func_FB_0047F198(void);
extern void func_FB_00496B00(void);
extern s32 func_FB_00496B38(void);
extern void func_FB_00497148(s32, s32);
extern void func_FB_00460DE8(void);
extern void func_FB_00461118(void);
extern void func_FB_004611E8(void);
extern void func_FB_00461190(void);
extern void func_00159A30(s32, s32, u8 *);
extern void func_FB_0045CB00(s32, s32, s32);
extern void func_FB_00460E30(u8 *);
extern void func_FB_00460D88(u8 *);
extern void func_FB_00453718(void *, u32);
extern void func_FB_004E7C78(u8 *);
extern void func_FB_004E7F30(void);
extern void func_FB_004E7EB0(void);
extern void func_FB_004597A0(void);
extern void func_FB_004380A0(void);
extern void func_FB_00459878(s32);
extern void func_FB_00490C20(void);
extern void func_FB_00438A90(void);
extern int func_FB_004E8680(u8 *, s32, s32, s32);
extern void func_FB_00449DE8(s32, s32, s32, s32, u64);
extern void func_FB_00446B58(void);
extern void func_FB_00448B50(s32);
extern s32 func_FB_00506470(s32);
extern void func_FB_00496E00(void);
extern void func_FB_00496E40(s32);
extern void func_FB_00496F20(void);
extern void func_FB_00496F90(s32);
extern void func_FB_00496F58(void);
extern void func_FB_00448C80(void);
extern s32 func_FB_0049B718(s32);
extern int func_FB_0045C8F0(void *, s32);
extern int func_FB_0045CA30(void *);
extern void func_FB_004E5898(s32, s32, s32, s32, s32, s32);
extern void func_FB_00489AB8(void);
extern void func_FB_004E1078(void);
extern void func_00163598(f32);
extern void func_FB_00466400(void);
extern void func_FB_00464C48(void);
extern void func_FB_004E8058(s32);
extern void func_FB_00448848(void);
extern void func_001585A8(s32);
extern void func_FB_004E2E08(void);
extern void func_FB_00460038(void);

// Starts the game: loads the start-up data, then runs the title screen's loop until a level is asked for and hands over to it.
void func_FB_004381F0(void) {
    u8 *data;
    u8 *texts;
    Hero *hero;
    s32 n;
    s32 i;
    s32 k;
    s32 h;
    s32 state;

    D_0021EF80 = 0;
    *hero_count_ptr = 1;
    D_0021EE88 = 1;
    *hero_count_ptr = 1;
    D_0021E26C = 1;
    func_FB_00454358();
    clear_ports(main_pad);
    func_FB_004E3178();
    func_00163898();
    func_FB_004E7D48();
    func_FB_0045F7C0();
    vram_alloc_ptr = D_001DFD70[11];
    vram_alloc_base = D_001DFD70[11];
    D_001DFD70[13] = 0x50000;
    D_001DFD70[14] = 0xA0000;
    D_001DFD70[15] = 0xC0000;
    D_001DFD70[16] = 0xE0000;
    D_001DFD70[17] = 0x110000;
    D_001DFD70[18] = 0x1C0000;
    D_001DFD70[19] = 0x1D0000;
    D_001DFD70[12] = 0;
    D_001DFCE0.f20 = -1;
    D_001DFCE0.f40 = -1;
    D_001DFCE0.f58 = -1;
    D_001DFCE0.f0 = -1;
    D_001DFCE0.f70 = -1;
    D_002069D0.f24 = -1;
    D_002069D0.f3C = -1;
    D_002069D0.f41 = 0;
    D_002069D0.f42 = 0;
    D_002069D0.f43 = 0;
    D_002069D0.f44 = 0;
    D_002069D0.f4E = 0;
    D_002069D0.f6C = 0;
    D_002069D0.f76 = 0;
    D_002069D0.fBC = 0;
    D_002069D0.fC6 = 0;
    D_001DFD70[20] = 0x1E0000;
    D_002069D0.f40 = 0x20;
    D_002069D0.f3C = -1;

    func_FB_004478F8();
    func_FB_004E7E60();
    func_FB_004E8890();
    func_FB_00464170();
    func_FB_0045FFC8();
    D_0021E248 = D_0023A980.f20;
    D_0021E24C = D_0021E248 + 0x400000;
    D_0021E250 = D_0021E24C + 0x300000;
    D_0021E254 = D_0021E250 + 0x100000;
    func_00163550(1);
    func_001638B0(0, D_0021E24C, D_001C20C0.f688 + D_001C20C0.f64C, D_001C20C0.f68C, 0, 0, 0);
    func_FB_00459498(0, 0, 0);
    func_FB_004594F0();
    func_FB_00459588(0);
    func_FB_00448670();
    for (n = 0, hero = D_00336538[0]; n < 10; n++, hero = D_00336538[n]) {
        if (hero != 0) {
            hero->f2E20 = 1.0f;
        }
    }
    D_002069D0.f7 = 0;
    D_0021EE34 = -2;
    D_0021DE3C = 0;
    D_0021EE30 = 0;
    D_00221364 = 0;
    D_0022124C = 0;
    sce_gs_sync_v(0);
    func_FB_004594C8();
    D_0022124C = 0;
    sce_gs_sync_v(0);
    func_FB_004594C8();
    func_FB_00489FA0(1);
    data = D_0021E24C;
    func_FB_00469DC0(data + ((Block *)data)->f58[8], D_0023A980.f20);
    func_FB_004891F8(D_0023A980.f20, 0);
    D_FB_0021EE50 = 0x52;
    D_0022138C = D_003D4C80;
    for (i = 0; i < 4; i++) {
        func_FB_00469DC0(data + ((Block *)data)->f58[i * 2], func_FB_004381B0(i));
    }
    for (k = 0; k < 6; k++) {
        ((Block *)data)->f28[k * 2] -= 8;
    }
    D_0021DAA0[1] = ((Block *)data)->f8;
    func_FB_00462408();
    func_FB_00437F58(D_00171DB8.fBD);
    func_FB_0047F198();
    func_FB_00496B00();
    func_FB_00496B38();
    func_FB_00497148(0, 2);
    func_FB_00460DE8();
    func_FB_00461118();
    func_FB_004611E8();
    func_FB_00461190();
    texts = D_0021E254;
    func_00159A30(D_001C20C0.f658 + D_001C20C0.f64C, D_001C20C0.f65C, texts);
    func_FB_00469DC0(texts, D_0021E250);
    if (D_0021DDF8 != 0) {
        func_FB_00453718(D_0021DDF8, 0x10000);
    }
    while (D_0021EE2C == 0) {
        if (D_0021DE54->f1A0 != 0 || D_0021DE58->f1A0 != 0) {
            D_0021E258 = 0;
        }
        D_0021DA80 += *(volatile u32 *)0x10000800;
        *(volatile u32 *)0x10000800 = 0;
        func_FB_004E7C78(D_001170D0);
        func_FB_004E7F30();
        func_FB_004E7EB0();
        func_FB_004597A0();
        func_FB_00459878(1);
        func_FB_004380A0();
        func_FB_004594F0();
        func_FB_00459588(0);
        state = D_0021DE3C;
        vram_alloc_ptr = D_001DFD70[11];
        switch (state) {
        case -1:
        case 0:
            if (D_0021E26C != 0) {
                func_FB_00490C20();
                func_FB_00438A90();
                break;
            }
            func_FB_004E8680(func_FB_004381B0(D_0021E364) + 0x10, D_001DFD70[1], 0x200, 0x1A0);
            func_FB_00449DE8(0, 0x1A0, 0, 0x200, D_0021E368);
            func_FB_00490C20();
            if (D_0021E368 != 0) {
                D_0021E368 -= 0x1000000;
            }
            if (D_0021DF08__pal == 2) {
                *hero_count_ptr = 1;
                func_FB_0045CB00(0, 1, -1);
                func_FB_00460DE8();
                func_FB_00460E30(D_0021E250);
                break;
            }
            func_FB_00446B58();
            func_FB_00448B50(0);
            func_FB_00446B58();
            func_FB_00506470(0);
            func_FB_00446B58();
            func_FB_00496E00();
            func_FB_00446B58();
            func_FB_00496E40(0);
            func_FB_00446B58();
            func_FB_00496F20();
            func_FB_00446B58();
            func_FB_00496F90(0);
            func_FB_00446B58();
            func_FB_00496F58();
            func_FB_00446B58();
            func_FB_00448C80();
            func_FB_00446B58();
            if (func_FB_0049B718(0) == 0x20) {
                if (++D_0021E258 > 6000) {
                    D_0023A680[0] = 1;
                    D_0021DB58 = 0;
                    if (D_00171DB8.fB3 != 0) {
                        func_FB_0045C8F0(D_0023A680, 0x17);
                    } else {
                        func_FB_0045C8F0(D_0023A680, 0x18);
                    }
                    func_FB_0045CA30(D_0023A680);
                    D_0021E258 = 0;
                }
            }
            break;
        case 1:
            func_FB_004E5898(0, 0, 0, 0, 0, 0);
            break;
        case 3:
        case 4:
        case 16:
            func_FB_00490C20();
            func_FB_00489FA0(0);
            func_FB_00489AB8();
            break;
        }
        D_00221364++;
        func_FB_004E1078();
        func_00163598(D_0021DE8C);
        func_FB_00466400();
        func_FB_00464C48();
        func_FB_004E8058(1);
        D_00221368 = (f32)*(volatile u32 *)0x10000800 /
                     (D_00171DB8.f0 != 1 ? D_00171DB8.f0 / 2 * 9600.0f + 9600.0f : 11520.0f);
        func_FB_00448848();
        func_FB_0047F198();
        if (D_0021DE3C != state) {
            D_00221364 = 0;
        }
        D_0022124C++;
        sce_gs_sync_v(0);
    }
    for (h = 0; h < 0x84; h++) {
        if (D_001D2280.f90[h] != 0) {
            func_001585A8(D_001D2280.f90[h]);
            D_001D2280.f90[h] = 0;
        }
    }
    func_FB_004611E8();
    if ((u32)(D_00221360 - 0x29) < 0xF || (u32)(D_00221360 - 0x3D) < 0xF || D_00221360 == 0) {
        func_FB_00460E30(D_0021E250);
    } else {
        func_FB_00460D88(D_0021E250);
    }
    func_FB_004E2E08();
    func_FB_00460038();
}
