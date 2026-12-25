#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x2EF4];
    s32 f2EF4;
    u8 pad2EF8[0x2F4C - 0x2EF8];
    s32 f2F4C;
    s32 f2F50;
    u8 pad2F54[0x31F0 - 0x2F54];
} Player;

typedef struct {
    s16 f0;
    u8 pad2[0x7E];
} Slot;

typedef struct {
    s32 a[64];
    s32 b[64];
    s32 c[8];
    s32 f220;
    s32 f224;
    s32 f228;
} Tab;

typedef struct {
    u8 pad0[0xC];
    void (*fn)(void);
} Handler;

s32 D_0021E968 = 0;
extern u8 *D_0021EA8C;
extern u8 *moby_pool_end;
extern s32 D_002224A4;
extern s32 D_002224A0;
extern s32 is_multiplayer;
extern s32 D_0021E6B8;
extern s32 *hero_count_ptr;
extern Player hero_list[];
extern Slot D_00275838[];
extern u8 D_00275EC0[];
extern s32 D_0021EA94;
extern s32 D_0021EA98;
extern s32 D_0021EA9C;
extern s32 D_0021EAA0;
extern s32 D_0021EAA4;
extern s32 D_00222560;
extern s32 game_frame_count;
extern s32 D_00222340;
extern s32 D_0022255C;
extern s32 D_00222564;
extern s32 current_level;
extern u8 D_004C48C8[];
extern u8 D_004C48F8[];
extern u8 *D_00222184;
extern u8 *D_0021E3F8;
extern u8 D_0021EB94;
extern Tab D_00335B28;
extern s32 D_0021E7D8;
extern s32 D_00222F54;
extern s32 D_00222F64;
extern s32 D_0021EAC4;
extern u8 *moby_array;
extern void func_0015E7A8(void);
extern void camera_update_all(void);
extern void func_00453630(void *, s32);
extern void func_0045D108(void);
extern Handler *class_vtable_get(s32, s32, s32);
extern void func_0047D520(void);
extern void func_0048F7E0(s32);
extern void func_L00_0059EB48(void);
extern void func_L00_005C07C8(void);
extern void func_L00_005CC540(void);
extern void func_L00_005D3B68(u8 *, u8 *);
extern void func_L00_005DB6C8(void);
extern void func_L00_005DEC30(void);
extern void func_L00_005DEDA8(void);
extern void func_L00_005F16A8(void);
extern void func_L00_005F16E8(void);
extern void func_L00_005F1718(void);
extern void func_L00_0067C578(void);
extern void moby_collect_classes_19c4_2f6(void);
extern void func_L00_006EAB90(s32, s32);
extern void func_L00_006F17F0(void);
extern void func_L00_006F68F0(void);

/* Resets game state at level start: moby array end, per-player values, cameras, effects, HUD
   counters and many globals, then runs the hook registered by class 0x208A. */
void func_L00_005D3EB0(void) {
    Handler *h;
    u8 *e;
    s32 i;
    s32 j;
    s32 k;
    s32 m;

    moby_pool_end = D_0021EA8C;
    D_0021EA8C[0x20] = 0xFF;
    D_002224A4 = D_0021E968;
    D_002224A0 = D_0021E968 + 0x20;
    if (is_multiplayer == 0) {
        func_0015E7A8();
        func_L00_006EAB90(0, 0);
        if (is_multiplayer == 0 && D_0021E6B8 == 1) {
            func_L00_006EAB90(1, 0);
        }
        moby_collect_classes_19c4_2f6();
    }
    func_L00_0059EB48();
    camera_update_all();
    func_0048F7E0(0);
    func_L00_005CC540();
    func_L00_005DEC30();
    func_L00_005DEDA8();
    func_L00_0067C578();
    func_L00_005F16A8();
    func_L00_005F16E8();
    func_L00_005F1718();
    if (is_multiplayer != 1) {
        e = (u8 *)hero_list;
        for (i = 0; i < *hero_count_ptr;) {
            if (*(s32 *)(e + 0x2EF4) != 0) {
                *(s32 *)(e + 0x2EF4) = 0;
            }
            *(s32 *)(e + 0x2F4C) = 0;
            *(s32 *)(e + 0x2F50) = 0;
            i++;
            e = (u8 *)&hero_list[i];
        }
    }
    func_L00_006F17F0();
    func_L00_006F68F0();
    func_L00_005C07C8();
    for (j = 9; j >= 0; j--) {
        D_00275838[j].f0 = 0;
    }
    D_0021EA94 = 0xE0;
    D_0021EA98 = 0xE0;
    D_0021EA9C = 0xE0;
    D_0021EAA0 = 0xE0;
    D_0021EAA4 = 0xE0;
    D_00222560 = -1;
    game_frame_count = 0;
    D_00222340 = 0;
    D_0022255C = 0;
    D_00222564 = 0;
    func_00453630(D_00275EC0, 0x200);
    switch (current_level) {
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
        D_00222184 = D_004C48F8;
        break;
    default:
        D_00222184 = D_004C48C8;
        break;
    }
    D_0021E3F8 = D_00222184;
    D_0021EB94 = 0;
    func_0047D520();
    func_L00_005DB6C8();
    func_0045D108();
    D_00335B28.f228 = 5;
    D_0021E7D8 = 0;
    D_00222F54 = 0;
    D_00335B28.f224 = 0;
    D_00335B28.f220 = 0;
    for (k = 0; k < 64; k++) {
        D_00335B28.a[k] = 0;
        D_00335B28.b[k] = 0;
    }
    for (m = 7; m >= 0; m--) {
        D_00335B28.c[m] = 0;
    }
    D_00222F64 = 0;
    D_0021EAC4 = 0;
    h = class_vtable_get(0x208A, 0, 0x14);
    if (h != NULL && h->fn != NULL) {
        h->fn();
    }
    func_L00_005D3B68(moby_array, moby_pool_end);
}
