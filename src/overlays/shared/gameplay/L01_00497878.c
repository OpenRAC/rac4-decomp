#include "common.h"
#include "names/resident_data.h"

extern s32 current_level;
extern s32 D_171BA8[];
extern void *func_006658C0();
extern void func_L01_00591BD8(void *a, s32 b, s32 c);

typedef struct {
    s32 objective_id;
    s32 count;
    f32 start_health_p1;
    f32 start_health_p2;
    s32 counts_kills;
    s32 required_count;
    s32 pad18[2];
    s16 f20;
    u8 pad22[5];
    u8 f27;
    u8 pad28[4];
    u8 f2C;
    u8 pad2D[3];
    s32 f30;
    s32 pad34[7];
    s32 f50;
    s32 pad54[3];
    s32 f60;
    s32 pad64[11];
    s32 f90;
    s32 pad94;
    u8 f98;
    u8 pad99[7];
    s32 hit_frames[64];
    s32 hit_keys[64];
} ObjectiveTrackerVars;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x13];
    u16 f34;
    u8 pad36[0x76];
    ObjectiveTrackerVars *vars;
    u8 padB0[0xE];
    u8 fBE;
} Type1;

/* Sets bit 0 of a flag byte and returns 1 if it was clear, otherwise returns 0. */
static inline s32 func_set_once(u8 *p) {
    if ((*p ^ 1) & 1) {
        *p |= 1;
        return 1;
    }
    return 0;
}

/* Sets up an objective tracker moby: state 2 when its objective bit is already set for the level
   or its conditions conflict, otherwise clears its counters, records both players' health and
   enters state 1. Returns 0 if already set up. */
s32 func_L01_00497878(Type1 *moby) {
    ObjectiveTrackerVars *vars;
    s32 level_row;
    s32 conflict;
    s32 i;

    if (moby->state != 0) {
        return 0;
    }
    vars = moby->vars;
    level_row = (current_level - 1) % 20;
    if ((D_171BA8[level_row] >> (vars->objective_id - level_row * 30)) & 1) {
        goto set2;
    }
    if (func_set_once(&moby->fBE)) {
        return 1;
    }
    for (i = 0; i < 64; i++) {
        vars->hit_frames[i] = -1;
        vars->hit_keys[i] = 0;
    }
    vars->count = 0;
    vars->f98 = 0;
    vars->start_health_p1 = *(f32 *)((u8 *)func_006658C0(0) + 0x2E20);
    vars->start_health_p2 = *(f32 *)((u8 *)func_006658C0(1) + 0x2E20);
    vars->f90 = 0;
    conflict = 0;
    if (vars->counts_kills && (vars->f30 || vars->f50 || vars->f60)) conflict = 1;
    if (vars->f30 && (vars->counts_kills || vars->f50 || vars->f60)) conflict = 1;
    if (vars->f50 && (vars->counts_kills || vars->f30 || vars->f60)) conflict = 1;
    if (vars->f60 && (vars->counts_kills || vars->f30 || vars->f50)) conflict = 1;
    if (vars->counts_kills) {
        if (vars->f20 && vars->required_count > 0x40) conflict = 1;
        if (vars->f27 && !vars->f2C && vars->f20) conflict = 1;
    }
    if (conflict) goto set2;
    func_L01_00591BD8(moby, 1, -1);
    return 1;
set2:
    moby->f34 |= 2;
    func_L01_00591BD8(moby, 2, -1);
    return 1;
}
