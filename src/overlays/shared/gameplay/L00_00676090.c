#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef unsigned int u128 __attribute__((mode(TI)));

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
} NetState;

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
    u8* pad;
    u8 pad2F04[0x2F28 - 0x2F04];
    Sub2F28* f2F28;
} Hero;

typedef struct {
    u8 f0[0xC0];
} StructC0;

extern s32 is_multiplayer;
extern s32 D_0021E6B8;
extern s32* hero_count_ptr;
extern s32 game_state;
extern s32 frame_counter;
extern s32 D_0022232C;
extern s32 current_level;
extern NetState online_session_state;
extern s32 D_00171B40[4];
extern s32 D_0021E734;
extern u8 D_00171D3D[16];
extern StructC0 D_002121A0[];
extern u8 D_002124F0[];
extern void* match_setup;
extern LevelAssetLoad level_asset_load;
extern u128* D_0021EC80;
extern s32 split_screen_layout;
extern s32 D_0021E730;
extern s32 D_0021E78C;

extern s32 func_L00_00676088(void);
extern Hero* func_L00_006A9160(s32);
extern void func_L00_006A9550(s32, s32);
extern void func_L00_005BCA18(u8*);
extern void func_L00_005F0F58(void);
extern s32 func_L00_005F5068(s32, s32, s32, s32, s32);
extern s32 func_L00_00593EC0(void);
extern void func_L00_005F5048(s32);
extern void func_L00_00675FB8(void);
extern void func_00161CF0(void);
extern s32 func_0015ADA8(void);
extern void func_L00_005BCBF0(void*, void*, s32);
extern void func_0015C750(s32);
extern void func_0015B370(void);
extern void dme_update(void);
extern void func_0015C760(void);
extern void func_L00_00696160(void);
extern void func_L00_0067C7B8(void);
extern void func_L00_00603418(void);
extern void func_L00_005DCF70(void);
extern void func_L00_005FEA98(void);
extern void func_L00_0066D760(void);
extern void func_L00_005CB508(void);
extern void func_L00_006A9EF0(void);
extern void func_L00_006EAB20(void);
extern void func_L00_00607B68(void);
extern void func_L00_0059E6D8(void);
extern void func_L00_0066C2C8(void);
extern void func_L00_0066B1A8(void);
extern void point_lights_update(void);
extern void shadow_offset_update(void);
extern s32 func_L00_005A00F8(s32);
extern s32 func_L00_0061F220(s32);
extern s32 func_L00_0061F240(s32);
extern void func_L00_0061E178(void);
extern void func_L00_0061E1C0(s32);
extern void func_L00_005C8F90(void);
extern void func_L00_00675FE0(void);

static __inline__ s64 check_21DE10(void) {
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
void func_L00_00676090(void) {
    s32 i;
    s32 j;
    s32 k;

    if (func_L00_00676088() != 0) {
        return;
    }
    if (is_multiplayer != 0 || D_0021E6B8 != 0) {
        for (j = 0; j < *hero_count_ptr; j++) {
            Hero* obj = func_L00_006A9160(j);
            if (frame_counter >= 8 && (*(u32*)(obj->pad + 0x1A4) & 0x800) && game_state == 0) {
                func_L00_006A9550(j, 1);
                obj->f2EDD = 0xF;
            }
            if (obj->f2EDC != 0) {
                func_L00_005BCA18(&obj->f2EDD);
            }
        }
    }
    func_L00_005F0F58();
    if (D_0022232C != 0 && func_L00_005F5068(6, 1, 0, 0, 0) == 0) {
        func_L00_005F5048(func_L00_00593EC0() != 0);
        D_0022232C = 0;
        return;
    }
    func_L00_00675FB8();
    if (check_21DE10()) {
        func_00161CF0();
        func_0015ADA8();
        if (((f32)online_session_state.f2D0 > 1500.0f || online_session_state.f1681 != 0) && online_session_state.f258 == 0) {
            if (online_session_state.f1681 != 0) {
                online_session_state.f2C4 = 2;
            }
            if (online_session_state.f2C4 == 2) {
                goto do_mig;
            }
            if (online_session_state.f2C4 >= 3) {
                goto do_mig;
            }
            if (online_session_state.f2C4 != 0) {
            do_mig:
                D_0021E734 = 1;
                D_00171D3D[0] = 0;
                for (i = 0; i < *hero_count_ptr; i++) {
                    Hero* obj = func_L00_006A9160(i);
                    if (obj != NULL && obj->f2F28 != NULL && obj->f2F28->f4 != NULL) {
                        func_L00_005BCBF0(&D_002121A0[i], obj->f2F28->f4, 0xC0);
                    }
                }
                func_L00_005BCBF0(D_002124F0, match_setup, 0x1C4);
                match_setup = D_002124F0;
                func_0015C750(online_session_state.f10);
                func_0015B370();
                dme_update();
                func_0015C760();
                {
                    u8* p = (u8*)&online_session_state;
                    *(s32*)(p + 0x258) = 1;
                    *(u8*)(p + 0x250) = 1;
                    *(s32*)(p + 0x254) = *(s32*)(p + 0x10);
                }
                for (k = 0; k < *hero_count_ptr; k++) {
                    Hero* obj = func_L00_006A9160(k);
                    if (obj != NULL && obj->f2F28 != NULL) {
                        obj->f2F28->f4 = &D_002121A0[k];
                    }
                }
            }
        }
    } else {
        func_0015ADA8();
        func_L00_00696160();
    }
    func_L00_0067C7B8();
    func_L00_00603418();
    func_L00_005DCF70();
    func_L00_005FEA98();
    func_L00_0066D760();
    func_L00_005CB508();
    func_L00_006A9EF0();
    if (is_multiplayer == 0 && game_state != 0xB && (level_asset_load.f11 == 0 || level_asset_load.f15 != 0)) {
        func_L00_006EAB20();
    }
    func_L00_00607B68();
    *D_0021EC80 = 0;
    if (split_screen_layout == 0) {
        func_L00_0059E6D8();
    }
    if (split_screen_layout != 0) {
        if (is_multiplayer == 0 || D_0021E730 != 0) {
            func_L00_0066C2C8();
        }
    } else {
        func_L00_0066B1A8();
    }
    point_lights_update();
    shadow_offset_update();
    i = 1;
    D_00171B40[0] = min_s32(0x05F5E0FF, D_00171B40[0]);
    if (func_L00_005A00F8(D_00171B40[0]) != 0 && func_L00_0061F220(0) != 3 && func_L00_0061F240(0) != 3) {
        i = 0;
    }
    if (i != 0) {
        func_L00_0061E178();
        for (i = 0; i < *hero_count_ptr; i++) {
            func_L00_0061E1C0(i);
        }
        func_L00_0061E1C0(4);
    }
    func_L00_005C8F90();
    func_L00_00675FE0();
    D_0021E78C = (D_0021E78C - 1 >= 0) ? (D_0021E78C - 1) : 0;
}
