/* cflags: -O2 -G8 */
#include "common.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x13];
    u8 f13;
    u8 pad14[0x2C - 0x14];
    u8 f2C;
} Struct_0021DFF0;

typedef struct {
    u8 pad0[0x64];
    f32 f64;
    u8 pad68[0x7C - 0x68];
    s16 f7C;
} HillUpdateVars;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0xAC - 0x21];
    HillUpdateVars *fAC;
    u8 padB0[0xE];
    u8 fBE;
} HillUpdateMoby;

extern Struct_0021DFF0 *match_rules;
extern s32 D_00221960;
typedef struct CallbackNode CallbackNode;
extern CallbackNode *D_0022251C;
extern void func_L41_00444F20(void *);

void func_004F76A0(HillUpdateMoby *);
s32 func_L41_004443E8(HillUpdateMoby *, HillUpdateVars *);
void func_004E3900(s32, s32, s32);
void func_0058F6D0(s32, s32, HillUpdateMoby *);
void func_00502250(HillUpdateMoby *, s32, s32);
void func_L41_00444F00(HillUpdateMoby *);
s32 func_004E3B20(s32, s32, s32, s32);
void func_L41_00444890(HillUpdateMoby *);
void func_004C4650(CallbackNode **, void (*)(void *), void *);
s32 func_005145D8(HillUpdateMoby *, s32, s32);

static inline s32 set_be_flag(HillUpdateMoby *s0) {
    u8 v = s0->fBE;
    if ((v ^ 1) & 1) {
        s0->fBE = v | 1;
        return 1;
    }
    return 0;
}

/* Updates the hill moby: sets it up on first run, raises or lowers its fade value by state,
   plays sounds on change, and queues its wall draw. */
void func_L41_00444170(HillUpdateMoby *moby) {
    HillUpdateVars *vars = moby->fAC;
    if (moby->f20 == 0) {
        if (match_rules->f13 == 0) {
            D_00221960 = 0;
            func_004F76A0(moby);
            return;
        }
        if (func_L41_004443E8(moby, vars) == 0) return;
    }
    vars->f7C = 0xA;
    switch (moby->f20) {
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
            func_004C4650(&D_0022251C, func_L41_00444F20, moby);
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
                func_L41_00444F00(moby);
                if (match_rules->f2C != 0) {
                    func_004E3B20(0x29AF, 0x326, 0x258, 2);
                }
            } else {
                func_L41_00444890(moby);
            }
            if (moby->f20 != 1) {
                func_004C4650(&D_0022251C, func_L41_00444F20, moby);
                func_005145D8(moby, 0x12, (vars->f7C == 0xA) ? -1 : vars->f7C);
            }
            break;
        case 4:
            func_L41_00444890(moby);
            func_004C4650(&D_0022251C, func_L41_00444F20, moby);
            func_005145D8(moby, 0x12, (vars->f7C == 0xA) ? -1 : vars->f7C);
            break;
    }
}
