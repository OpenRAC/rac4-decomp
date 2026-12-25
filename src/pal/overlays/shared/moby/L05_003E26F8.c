#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Vars {
    u8 pad0[4];
    f32 progress;
    u8 pad8[4];
    s16 sound;
    u8 switched_on;
    u8 xF;
} Vars;

extern s32 D_0021DE3C;
extern s32 D_0021EAD8;
extern s32 D_00222998;
extern void func_L05_003E29B0(u8 *);
extern void func_L05_003E2AD0(u8 *);
extern void func_L05_003E2B10(void *);
extern void moby_state_entered_l05(void);
extern void sound_stop_handle(s32);
extern s16 func_004E2EF0(s32, s32, u8 *);
extern s32 func_L00_005A1078(void);
extern void func_00474368(u8 *, s32, s32);
extern void func_00449A28(void *, void (*)(void *), void *);

/* Runs a two-position object with a looping sound: it moves its progress by 0.036 a frame
   between 0 and 1 following a flag, and registers a draw callback each frame. */
void func_L05_003E26F8(u8 *moby) {
    Vars *vars;
    s32 allowed;

    if (moby[0x20] == 0) {
        func_L05_003E29B0(moby);
    }
    vars = *(Vars **)(moby + 0xAC);
    switch (moby[0x20]) {
    case 1:
        if (vars->sound != -1) {
            sound_stop_handle(vars->sound);
            vars->sound = -1;
        }
        if (vars->switched_on == 0) {
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered_l05 != 0 && vars->sound == -1) {
            if (D_0021DE3C == 1 || func_L00_005A1078() != 0) {
                vars->sound = func_004E2EF0(0, 0x114, moby);
            } else {
                vars->sound = func_004E2EF0(0, 4, moby);
            }
        }
        allowed = 1;
        if (func_L00_005A1078() == 0) {
            if (vars->xF == 0) {
                if (D_0021EAD8 == 0) {
                    allowed = 0;
                }
            } else if (vars->xF == 1) {
                if (D_0021EAD8 == 3) {
                    allowed = 0;
                }
            }
        }
        if (allowed) {
            if (vars->switched_on == 1) {
                func_00474368(moby, 4, -1);
            } else {
                vars->progress += 0.036000002f;
                if (1.0f <= vars->progress) {
                    vars->progress = 1.0f;
                    func_00474368(moby, 3, -1);
                }
                func_L05_003E2AD0(moby);
            }
        }
        break;
    case 3:
        if (vars->sound != -1) {
            sound_stop_handle(vars->sound);
            vars->sound = -1;
        }
        if (vars->switched_on == 1) {
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered_l05 != 0 && vars->sound == -1) {
            if (D_0021DE3C == 1 || func_L00_005A1078() != 0) {
                vars->sound = func_004E2EF0(0, 0x114, moby);
            } else {
                vars->sound = func_004E2EF0(0, 4, moby);
            }
        }
        if (vars->switched_on == 0) {
            func_00474368(moby, 2, -1);
        } else {
            vars->progress -= 0.036000002f;
            if (vars->progress <= 0.0f) {
                vars->progress = 0.0f;
                func_00474368(moby, 1, -1);
            }
            func_L05_003E2AD0(moby);
        }
        break;
    }
    func_00449A28(&D_00222998, func_L05_003E2B10, moby);
}
