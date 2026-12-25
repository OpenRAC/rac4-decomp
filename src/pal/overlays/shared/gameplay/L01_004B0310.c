#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/resident_data.h"

typedef struct Vars {
    u8 pad0[0x6C];
    s32 group_id;
    s32 default_seconds;
    s32 time_limit_seconds[5];
    s32 default_percent;
    s32 target_percent[5];
    s32 total_count;
    u8 padA4[4];
    s32 count;
    s32 frames_left;
    s32 xB0;
} Vars;

typedef struct Moby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xF];
    u8 update_distance;
    u8 x31;
    u8 pad32[2];
    u16 mode_flags;
    u8 pad36[0x76];
    Vars *vars;
    u8 padB0[0xE];
    u8 entered;
} Moby;

extern s32 D_0021DE3C;
extern s32 game_difficulty;
extern s32 D_0021E8A4;
extern s32 D_0021E8A8;
extern Moby *hero_pointers[10];

extern s32 func_L01_0058A000(void *);
extern s32 func_L01_004B0620(s32);
extern void func_L00_00714A30(void *);
extern s32 func_00453CE8(s32 *);
extern void func_004E2EF0(s32 a, s32 b, Moby *m);
extern s32 func_L01_00589E70(Moby *m);
extern void func_00474368(Moby *m, s32 a, s32 b);
extern s32 func_0045E850(s32 id);
extern void func_L01_005DBFC8(s32 a, s32 b, s32 c, s32 d);
extern void func_L01_005DBFA0(s32 a, s32 b, s32 c);
extern void func_005283E0(Moby *);
extern void func_00528508(Moby *);

/* Updates a timed objective controller: counts down its time limit with beeps, shows the timer
   and the count against a per-difficulty target on the HUD, and when func_L01_00589E70 reports
   the end, removes withheld weapons from the heroes and leaves state 1. */
void func_L01_004B0310(Moby *moby) {
    Vars *vars;
    s32 first;
    s32 i;
    s32 j;
    s32 k;
    s32 target_count;
    Moby *hero;
    Moby *last_hero;

    if (D_0021DE3C == 2) {
        return;
    }
    if (func_L01_0058A000(moby) != 0) {
        return;
    }
    vars = moby->vars;
    switch (moby->state) {
    case 0:
        if ((moby->entered ^ 1) & 1) {
            moby->entered |= 1;
            first = 1;
        } else {
            first = 0;
        }
        if (first != 0) {
        moby->update_distance = 0xFF;
        vars->total_count = func_L01_004B0620(vars->group_id);
        if (vars->time_limit_seconds[0] == 0) {
            for (j = 0; j < 5; j++) {
                vars->time_limit_seconds[j] = vars->default_seconds;
            }
        }
        vars->frames_left = (f32)vars->time_limit_seconds[game_difficulty] * 50.0f;
        func_L00_00714A30(moby);
        if (vars->target_percent[0] == 0) {
            for (k = 0; k < 5; k++) {
                vars->target_percent[k] = vars->default_percent;
            }
        }
        vars->xB0 = 1;
        moby->x31 = 0;
        moby->mode_flags |= 1;
        } else {
            func_00474368(moby, 1, -1);
        }
        break;
    case 1:
        if (func_00453CE8(&vars->frames_left) != 0) {
            func_004E2EF0(1, 0x130, moby);
        } else if ((vars->frames_left < 501 && vars->frames_left % 50 == 0) || vars->frames_left % 3000 == 0) {
            func_004E2EF0(0, 0x130, moby);
        }
        target_count = (f32)vars->total_count * (f32)vars->target_percent[game_difficulty] / 100.0f + 0.5f;
        func_L01_005DBFA0(0, func_0045E850(0x255D), vars->frames_left);
        func_L01_005DBFC8(0, func_0045E850(0x255C), vars->count, target_count);
        if (D_0021E8A4 == 0 && D_0021E8A8 == 1) {
            func_L01_005DBFA0(1, func_0045E850(0x255D), vars->frames_left);
            func_L01_005DBFC8(1, func_0045E850(0x255C), vars->count, target_count);
        }
        if (func_L01_00589E70(moby) != 0) {
            last_hero = NULL;
            for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
                if (hero != NULL) {
                    func_005283E0(hero);
                    last_hero = hero;
                }
            }
            if (last_hero != NULL) {
                func_00528508(last_hero);
            }
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        break;
    }
}
