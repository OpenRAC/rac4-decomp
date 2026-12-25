/* PAL version of func_L00_00676090: frame counts for 50 Hz. */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x250 - 0x14];
    u8 f250;
    u8 pad251[3];
    s32 f254;
    s32 f258;
    u8 pad25C[0x2C4 - 0x25C];
    s32 f2C4;
    u8 pad2C8[0x2D0 - 0x2C8];
    s32 f2D0;
    u8 pad2D4[0x1681 - 0x2D4];
    u8 f1681;
} Unk;

typedef struct {
    u8 pad0[0x11];
    u8 f11;
    u8 pad12[3];
    u8 f15;
} LevelAssetLoad;

typedef struct {
    u8 pad0[0x4];
    void* f4;
} Sub2F28;

typedef struct {
    u8 pad0[0x2EDC];
    u8 f2EDC;
    u8 f2EDD;
    u8 pad2EDE[0x2F00 - 0x2EDE];
    u8* f2F00;
    u8 pad2F04[0x2F28 - 0x2F04];
    Sub2F28* f2F28;
} Obj;

typedef struct {
    u8 f0[0xC0];
} StructC0;

extern s32 D_L00_0021E734;
extern s32 D_L00_0021E738;
extern s32* hero_count_ptr;
extern s32 game_state;
extern s32 frame_counter;
extern s32 D_L00_0022242C;
extern s32 current_level;
extern Unk D_001721E0;
extern s32 D_00171BC0[4];
extern s32 D_L00_0021E7B4;
extern u8 D_00171DBD[16];
extern StructC0 D_00212220[];
extern u8 D_00212570[];
extern void* D_0021E070;
extern LevelAssetLoad level_asset_load;
extern vu0_q* D_L00_0021ED00;
extern s32 split_screen_layout;
extern s32 D_0021E7B0;
extern s32 D_L00_0021E80C;
extern s32 func_L00_00676088(void);
extern Obj* func_00511CC0(s32);
extern void func_L00_006A9550(s32, s32);
extern void func_00453D80(u8*);
extern void func_L00_005F0F58(void);
extern s32 func_0047FEB0(s32, s32, s32, s32, s32);
extern s32 func_L00_00593EC0(void);
extern void func_L00_005F5020(s32);
extern void func_004E64B8(void);
extern void func_00161CF0(void);
extern s32 func_0015ADC8(void);
extern void copy_aligned(void*, void*, s32);
extern void func_0015C750(s32);
extern void func_0015B370(void);
extern void dme_update(void);
extern void func_0015C760(void);
extern void func_004FFA10(void);
extern void func_L00_0067C7B8(void);
extern void func_L00_00603418(void);
extern void func_L00_005DCF70(void);
extern void func_L00_005FEA98(void);
extern void func_L00_0066D760(void);
extern void func_L00_005CB508(void);
extern void func_L00_006A9EF0(void);
extern void func_L00_006EAB20(void);
extern void func_004916B0(void);
extern void camera_update_all(void);
extern void func_L00_0066F8D0(void);
extern void func_004E17B8(void);
extern void point_lights_update(void);
extern void shadow_offset_update(void);
extern s32 func_L00_005A00F8(s32);
extern s32 func_004985B0(s32);
extern s32 func_L00_0061F240(s32);
extern void func_L00_0061E178(void);
extern void func_00497580__pal(s32);
extern void func_L00_005CA238(void);
extern void func_L00_00675FE0(void);

static __inline__ s64 check(void) {
    s32 r = 0;
    if (current_level == 0 || current_level >= 0x28) {
        r = 1;
    }
    return r;
}

static __inline__ s32 min_s32(s32 a, s32 b) {
    return (a < b) ? a : b;
}

/* Runs one frame of the level: hero state, network and host migration, the game subsystems,
   sound and the GUI. */
void func_L00_00679700(void) {
    s32 i;
    s32 j;
    s32 k;

    if (func_L00_00676088() != 0) {
        return;
    }
    if (D_L00_0021E734 != 0 || D_L00_0021E738 != 0) {
        for (j = 0; j < *hero_count_ptr; j++) {
            Obj* obj = func_00511CC0(j);
            if (frame_counter >= 8 && (*(u32*)(obj->f2F00 + 0x1A4) & 0x800) && game_state == 0) {
                func_L00_006A9550(j, 1);
                obj->f2EDD = 0xF;
            }
            if (obj->f2EDC != 0) {
                func_00453D80(&obj->f2EDD);
            }
        }
    }
    func_L00_005F0F58();
    if (D_L00_0022242C != 0 && func_0047FEB0(6, 1, 0, 0, 0) == 0) {
        func_L00_005F5020(func_L00_00593EC0() != 0);
        D_L00_0022242C = 0;
        return;
    }
    func_004E64B8();
    if (check()) {
        func_00161CF0();
        func_0015ADC8();
        if (((f32)D_001721E0.f2D0 > 1250.0f || D_001721E0.f1681 != 0) && D_001721E0.f258 == 0) {
            if (D_001721E0.f1681 != 0) {
                D_001721E0.f2C4 = 2;
            }
            if (D_001721E0.f2C4 == 2) {
                goto do_mig;
            }
            if (D_001721E0.f2C4 >= 3) {
                goto do_mig;
            }
            if (D_001721E0.f2C4 != 0) {
            do_mig:
                D_L00_0021E7B4 = 1;
                D_00171DBD[0] = 0;
                for (i = 0; i < *hero_count_ptr; i++) {
                    Obj* obj = func_00511CC0(i);
                    if (obj != NULL && obj->f2F28 != NULL && obj->f2F28->f4 != NULL) {
                        copy_aligned(&D_00212220[i], obj->f2F28->f4, 0xC0);
                    }
                }
                copy_aligned(D_00212570, D_0021E070, 0x1C4);
                D_0021E070 = D_00212570;
                func_0015C750(D_001721E0.f10);
                func_0015B370();
                dme_update();
                func_0015C760();
                {
                    u8* p = (u8*)&D_001721E0;
                    *(s32*)(p + 0x258) = 1;
                    *(u8*)(p + 0x250) = 1;
                    *(s32*)(p + 0x254) = *(s32*)(p + 0x10);
                }
                for (k = 0; k < *hero_count_ptr; k++) {
                    Obj* obj = func_00511CC0(k);
                    if (obj != NULL && obj->f2F28 != NULL) {
                        obj->f2F28->f4 = &D_00212220[k];
                    }
                }
            }
        }
    } else {
        func_0015ADC8();
        func_004FFA10();
    }
    func_L00_0067C7B8();
    func_L00_00603418();
    func_L00_005DCF70();
    func_L00_005FEA98();
    func_L00_0066D760();
    func_L00_005CB508();
    func_L00_006A9EF0();
    if (D_L00_0021E734 == 0 && game_state != 0xB && (level_asset_load.f11 == 0 || level_asset_load.f15 != 0)) {
        func_L00_006EAB20();
    }
    func_004916B0();
    *D_L00_0021ED00 = 0;
    if (split_screen_layout == 0) {
        camera_update_all();
    }
    if (split_screen_layout != 0) {
        if (D_L00_0021E734 == 0 || D_0021E7B0 != 0) {
            func_L00_0066F8D0();
        }
    } else {
        func_004E17B8();
    }
    point_lights_update();
    shadow_offset_update();
    i = 1;
    D_00171BC0[0] = min_s32(0x05F5E0FF, D_00171BC0[0]);
    if (func_L00_005A00F8(D_00171BC0[0]) != 0 && func_004985B0(0) != 3 && func_L00_0061F240(0) != 3) {
        i = 0;
    }
    if (i != 0) {
        func_L00_0061E178();
        for (i = 0; i < *hero_count_ptr; i++) {
            func_00497580__pal(i);
        }
        func_00497580__pal(4);
    }
    func_L00_005CA238();
    func_L00_00675FE0();
    D_L00_0021E80C = (D_L00_0021E80C - 1 >= 0) ? (D_L00_0021E80C - 1) : 0;
}
