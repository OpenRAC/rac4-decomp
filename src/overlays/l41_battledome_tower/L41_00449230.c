/* cflags: -O2 -G8 -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x34 - 0x14];
    s32 f34;
    f32 f38;
    f32 f3C;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 f20;
    u8 pad21[0x34 - 0x21];
    u16 modeBits;
    u8 pad36[0xAC - 0x36];
    Vars *vars;
    u8 padB0[0xE];
    u8 fBE;
} Moby;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0x1C - 0x11];
    Moby *f1C;
} Voice;

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0x2F14 - 0xB0];
    s32 team;
    u8 pad2F18[0x31F0 - 0x2F18];
} Player;

extern Player D_00347AA0[];
extern s32 *D_0021DDA4;

extern void func_L41_00448CA0(Moby *);
extern void func_L41_00448DA0(Moby *);
extern void func_L01_006B3D48(Moby *, s32, s32);
extern void func_L41_00449850(Moby *);
extern void func_00473A88(Moby *, s32, s32);
extern s32 func_004E1F90(s32, s32, Moby *);
extern s32 func_004E1978(Moby *, s16);
extern void func_004E1AE8(s32);
extern Voice *func_00453EB0(s16);
extern s32 func_004534D0(s32 *);
extern f32 func_00473C08(f32 start, f32 end, f32 t);
extern s32 func_L41_00448B18(Moby *);
extern void func_L41_004498A0(Moby *);
extern void func_L41_00448F00(Moby *);

static inline s32 first_time(Moby *moby) {
    u8 v = moby->fBE;
    if ((v ^ 1) & 1) {
        moby->fBE = v | 1;
        return 1;
    }
    return 0;
}

static inline s32 other_team_near(Moby *moby, s32 team) {
    s32 found = 0;
    s32 i;
    vu0_q offset[1];
    Player *player = D_00347AA0;

    for (i = 0; i < *D_0021DDA4; i++, player = &D_00347AA0[i]) {
        if (player->team != team) {
            offset[0] = vu0_reduce_xyz(vu0_square(vu0_sub_xyz(player->pos, moby->pos)), vu0_ones());
            if (vu0_read_x(offset[0]) < 25.0f) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* Runs the object's life cycle: rise, wait for a player of another team, stay active, sink. */
void func_L41_00449230(Moby *moby) {
    Vars *vars = moby->vars;

    switch (moby->f20) {
    case 0:
        func_L41_00448CA0(moby);
        func_L41_00448DA0(moby);
        func_L01_006B3D48(moby, -1, 1);
        func_L41_00449850(moby);
        moby->modeBits &= 0xFFBE;
        func_00473A88(moby, 1, -1);
        break;
    case 1:
        if (first_time(moby)) {
            moby->modeBits &= 0xFFBE;
            vars->f34 = 0x1E;
            vars->f38 = 1.0f / 30.0f;
            func_004E1F90(0, 0, moby);
        }
        func_004534D0(&vars->f34);
        vars->f3C = func_00473C08(1.0f, 0.0f, (f32)vars->f34 * vars->f38);
        if (vars->f3C >= 1.0f) {
            func_00473A88(moby, 2, -1);
        }
        break;
    case 2: {
        s32 team;

        if (first_time(moby)) {
            moby->modeBits &= 0xFFBE;
            vars->f34 = 0x3C;
            vars->f3C = 1.0f;
        }
        team = func_L41_00448B18(moby);
        if (other_team_near(moby, team) && team != 10) {
            func_L41_004498A0(moby);
        }
        if (vars->f10 == -1 || func_004E1978(moby, vars->f10) == 0) {
            vars->f10 = func_004E1F90(2, 4, moby);
        }
        func_004534D0(&vars->f34);
        break;
    }
    case 3:
        if (first_time(moby)) {
            vars->f34 = 0x1E;
            vars->f38 = 1.0f / 30.0f;
            if (vars->f10 != -1) {
                Voice *voice = func_00453EB0(vars->f10);
                if (voice != 0 && moby == voice->f1C && voice->f10 != 0) {
                    func_004E1AE8(vars->f10);
                    vars->f10 = -1;
                }
            }
            vars->f10 = -1;
            func_004E1F90(1, 0, moby);
        }
        func_004534D0(&vars->f34);
        vars->f3C = func_00473C08(0.0f, 1.0f, (f32)vars->f34 * vars->f38);
        if (vars->f3C <= 0.0f) {
            func_00473A88(moby, 4, -1);
        }
        break;
    case 4:
        if (first_time(moby)) {
            moby->modeBits |= 0x41;
            vars->f3C = 0;
        }
        break;
    case 5:
        break;
    }
    func_L41_00448F00(moby);
}
