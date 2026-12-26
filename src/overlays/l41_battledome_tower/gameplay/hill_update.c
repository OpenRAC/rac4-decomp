/* cflags: -O2 -G8 */
#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x13];
    u8 f13;
    u8 pad14[0x2C - 0x14];
    u8 f2C;
} MatchRules;

typedef struct {
    u8 pad0[0x64];
    f32 f64;
    u8 pad68[0x7C - 0x68];
    s16 f7C;
} HillVars;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    HillVars *vars;
    u8 padB0[0xE];
    u8 fBE;
} Moby;

extern MatchRules *match_rules;
extern s32 hill_moby;
typedef struct CallbackNode CallbackNode;
extern CallbackNode *draw_callbacks;
extern void hill_draw_wall(void *);

void func_004F76A0(Moby *);
s32 hill_init(Moby *, HillVars *);
void func_004E3900(s32, s32, s32);
void func_0058F6D0(s32, s32, Moby *);
void func_00502250(Moby *, s32, s32);
void hill_apply_glow_color(Moby *);
s32 func_004E3B20(s32, s32, s32, s32);
void hill_update_occupants(Moby *);
void func_004C4650(CallbackNode **, void (*)(void *), void *);
s32 func_005145D8(Moby *, s32, s32);

static inline s32 set_be_flag(Moby *s0) {
    u8 v = s0->fBE;
    if ((v ^ 1) & 1) {
        s0->fBE = v | 1;
        return 1;
    }
    return 0;
}

/* Updates the hill moby: sets it up on first run, raises or lowers its fade value by state,
   plays sounds on change, and queues its wall draw. */
void hill_update(Moby *moby) {
    HillVars *vars = moby->vars;
    if (moby->state == 0) {
        if (match_rules->f13 == 0) {
            hill_moby = 0;
            func_004F76A0(moby);
            return;
        }
        if (hill_init(moby, vars) == 0) return;
    }
    vars->f7C = 0xA;
    switch (moby->state) {
        case 1:
            break;
        case 2:
            if (set_be_flag(moby)) {
                func_0058F6D0(2, 0, moby);
            }
            vars->f64 += 1.0f / 120.0f;
            if (vars->f64 >= 1.0f) {
                vars->f64 = 1.0f;
                func_00502250(moby, 4, -1);
            }
            func_004C4650(&draw_callbacks, hill_draw_wall, moby);
            func_005145D8(moby, 0x12, (vars->f7C == 0xA) ? -1 : vars->f7C);
            break;
        case 3:
            if (set_be_flag(moby)) {
                if (match_rules->f2C != 0) {
                    func_004E3900(0x2F6C, 0x64D, 2);
                }
                func_0058F6D0(3, 0, moby);
            }
            vars->f64 -= 0.0058333334f;
            if (vars->f64 <= 0.0f) {
                vars->f64 = 0.0f;
                func_00502250(moby, 1, -1);
                hill_apply_glow_color(moby);
                if (match_rules->f2C != 0) {
                    func_004E3B20(0x29AF, 0x326, 0x258, 2);
                }
            } else {
                hill_update_occupants(moby);
            }
            if (moby->state != 1) {
                func_004C4650(&draw_callbacks, hill_draw_wall, moby);
                func_005145D8(moby, 0x12, (vars->f7C == 0xA) ? -1 : vars->f7C);
            }
            break;
        case 4:
            hill_update_occupants(moby);
            func_004C4650(&draw_callbacks, hill_draw_wall, moby);
            func_005145D8(moby, 0x12, (vars->f7C == 0xA) ? -1 : vars->f7C);
            break;
    }
}
