#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s16 x0;
    u8 pad02[0x7E];
} Slot005D6558;

typedef struct {
    u8 pad0000[0x2EF4];
    s32 x2EF4;
    u8 pad2EF8[0x2F4C - 0x2EF8];
    s32 x2F4C;
    s32 x2F50;
    u8 pad2F54[0x31F0 - 0x2F54];
} Pl005D6558;

typedef struct {
    s32 a[0x40];
    s32 b[0x40];
    s32 c[8];
    s32 x220;
    s32 x224;
    s32 x228;
} Tab005D6558;

typedef struct {
    u8 pad[0xC];
    void (*fn)(void);
} Ent005D6558;

extern u8 *D_0021EB0C;
extern u8 *D_0022256C;
u8 *D_0021E9E8 = 0;
extern u8 *D_002225A4;
extern u8 *D_002225A0;
extern s32 D_0021E734;
extern s32 D_0021E738;
extern s32 *hero_count_ptr;
extern Pl005D6558 D_00346BE0[];
extern Slot005D6558 D_00275938[];
extern u8 D_00275FC0[];
extern s32 D_0021EB24;
extern s32 D_00222660;
extern s32 D_0021EB14;
extern s32 D_0021EB18;
extern s32 D_0021EB1C;
extern s32 D_0021EB20;
extern s32 game_frame_count;
extern s32 D_00222440;
extern s32 D_0022265C;
extern s32 D_00222664;
extern s32 current_level;
extern u8 D_004C4A38[];
extern u8 D_004C4A08[];
extern u8 *D_00222284;
extern u8 *D_0021E478;
extern u8 D_0021EC14;
extern Tab005D6558 D_00335B28;
extern s32 D_0021E858;
extern s32 D_00223054;
extern s32 D_00223064;
extern s32 D_0021EB44;
extern void *moby_array;

extern void func_0015E7B8(void);
extern void func_L00_006EE750(s32, s32);
extern void moby_collect_classes_19c4_2f6(void);
extern void func_L00_0059FAC8(void);
extern void camera_update_all(void);
extern void func_00490298(s32);
extern void func_L00_005CEBE0(void);
extern void func_L00_005E15D0(void);
extern void func_L00_005E1748(void);
extern void func_L00_0067FBF0(void);
extern void func_L00_005F40B8(void);
extern void func_L00_005F40F8(void);
extern void func_L00_005F4128(void);
extern void func_L00_006F5408(void);
extern void func_L00_006FA508(void);
extern void func_L00_005C19A0(void);
extern void func_00453E48(void *, s32);
extern void func_0047DE58(void);
extern void func_L00_005DE048(void);
extern void func_0045D908(void);
extern Ent005D6558 *func_0046DD08(s32, s32, s32);
extern void func_L00_005D6210(void *, void *);

/* Resets game state at level start: moby array end, per-player values, cameras, effects, HUD
   counters and many globals, then runs the hook registered by class 0x208A. */
void func_L00_005D6558(void) {
    u8 *e;
    Ent005D6558 *r;
    s32 i;
    s32 j;
    s32 k;
    s32 n;

    D_0022256C = D_0021EB0C;
    D_0021EB0C[0x20] = 0xFF;
    D_002225A4 = D_0021E9E8;
    D_002225A0 = D_0021E9E8 + 0x20;
    if (D_0021E734 == 0) {
        func_0015E7B8();
        func_L00_006EE750(0, 0);
        if (D_0021E734 == 0 && D_0021E738 == 1) {
            func_L00_006EE750(1, 0);
        }
        moby_collect_classes_19c4_2f6();
    }
    func_L00_0059FAC8();
    camera_update_all();
    func_00490298(0);
    func_L00_005CEBE0();
    func_L00_005E15D0();
    func_L00_005E1748();
    func_L00_0067FBF0();
    func_L00_005F40B8();
    func_L00_005F40F8();
    func_L00_005F4128();
    if (D_0021E734 != 1) {
        e = (u8 *)D_00346BE0;
        for (j = 0; j < *hero_count_ptr;) {
            if (*(s32 *)(e + 0x2EF4) != 0) {
                *(s32 *)(e + 0x2EF4) = 0;
            }
            *(s32 *)(e + 0x2F4C) = 0;
            *(s32 *)(e + 0x2F50) = 0;
            j++;
            e = (u8 *)&D_00346BE0[j];
        }
    }
    func_L00_006F5408();
    func_L00_006FA508();
    func_L00_005C19A0();
    for (i = 9; i >= 0; i--) {
        D_00275938[i].x0 = 0;
    }
    D_0021EB14 = 0xE0;
    D_0021EB18 = 0xE0;
    D_0021EB1C = 0xE0;
    D_0021EB20 = 0xE0;
    D_0021EB24 = 0xE0;
    D_00222660 = -1;
    game_frame_count = 0;
    D_00222440 = 0;
    D_0022265C = 0;
    D_00222664 = 0;
    func_00453E48(D_00275FC0, 0x200);
    switch (current_level) {
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
        D_00222284 = D_004C4A38;
        break;
    default:
        D_00222284 = D_004C4A08;
        break;
    }
    D_0021E478 = D_00222284;
    D_0021EC14 = 0;
    func_0047DE58();
    func_L00_005DE048();
    func_0045D908();
    D_00335B28.x228 = 5;
    D_0021E858 = 0;
    D_00223054 = 0;
    D_00335B28.x224 = 0;
    D_00335B28.x220 = 0;
    for (k = 0; k < 0x40; k++) {
        D_00335B28.a[k] = 0;
        D_00335B28.b[k] = 0;
    }
    for (n = 7; n >= 0; n--) {
        D_00335B28.c[n] = 0;
    }
    D_00223064 = 0;
    D_0021EB44 = 0;
    r = func_0046DD08(0x208A, 0, 0x14);
    if (r != NULL && r->fn != NULL) {
        r->fn();
    }
    func_L00_005D6210(moby_array, D_0022256C);
}
