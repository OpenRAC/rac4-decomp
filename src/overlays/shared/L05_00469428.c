/* cflags: -mvu0-use-vf0-vf2 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"

typedef struct Pad {
    char _p0[0x10C];
    f32 f10C;
    char _p110[0x90];
    s32 f1A0;
} Pad;
typedef struct Player {
    char _p0[0x370];
    s32 f370;
    char _p374[0x46];
    s16 f3BA;
    char _p3BC[0x2210];
    s32 f25CC;
    char _p25D0[0x9D];
    u8 f266D;
    char _p266E[0x892];
    Pad *f2F00;
} Player;
typedef struct Seats {
    char _p0[0x2B8];
    Player *f2B8;
} Seats;
typedef struct Vars {
    char _p0[0x170];
    Seats *f170;
    char _p174[0x87];
    u8 f1FB;
    char _p1FC[0x24];
    s16 f220;
    s16 f222;
    s16 f224;
    s16 f226;
    f32 f228;
    char _p22C[0x40];
    s16 f26C;
    char _p26E[0x32];
    vu0_q f2A0;
    char _p2B0[0x10];
    f32 f2C0;
} Vars;
typedef struct Moby {
    char _p0[0x67];
    u8 f67;
    char _p68[0x44];
    Vars *fAC;
} Moby;
typedef struct Voice {
    char _p0[0x19];
    u8 f19;
} Voice;
typedef struct Sound {
    char _p0[4];
    Voice *f4;
    char _p8[8];
    u8 f10;
    char _p11[0xB];
    Moby *f1C;
} Sound;

extern Sound *func_00453EB0(s16);
extern s32 func_004E1F90(s32, s32, Moby *);
extern void func_004E1AE8(s16);
extern s32 func_L05_004690E8(Moby *);
extern s32 func_L00_0066D6B0(s16, s32);
extern s32 func_L01_00627218(s16, s32);
extern f32 func_00453B10(f32, f32);
extern f32 func_00453940(f32);
extern s32 func_004756A8(s32, s32, f32);

static inline s32 sound_alive(Moby *moby, s16 handle) {
    s32 alive = 0;
    Sound *sound = func_00453EB0(handle);
    if (sound != 0 && moby == sound->f1C) {
        if (sound->f10) {
            alive = 1;
        }
    }
    return alive;
}

static inline f32 length_of(const vu0_q *v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(*v), vu0_ones()), saved));
}

// Updates the sounds of a vehicle: a distant loop while someone else drives it, and an engine, turning and thrust loop for the local driver.
void func_L05_00469428(Moby *moby) {
    Vars *vars = moby->fAC;
    Player *player = vars->f170->f2B8;
    Pad *pad = 0;

    if (player != 0) {
        if (player->f3BA == 0) {
            pad = player->f2F00;
        }
        if (player->f25CC == 0x31 && player->f370 == 0) {
            func_004E1F90(1, 0, moby);
        }
    }
    switch (vars->f1FB) {
    case 2:
        if (moby->f67 != 0xA && moby->f67 != 7 && moby->f67 != 8) {
            vars->f1FB = 1;
        }
        break;
    case 1:
        if (func_L05_004690E8(moby)) {
            func_004E1AE8(vars->f222);
            vars->f1FB = 0;
        } else if (moby->f67 == 0xA) {
            func_004E1AE8(vars->f222);
            func_004E1AE8(vars->f224);
            func_004E1AE8(vars->f220);
            func_004E1AE8(vars->f226);
            func_004E1AE8(vars->f26C);
            func_004E1F90(0, 0, moby);
            vars->f1FB = 2;
        } else if (moby->f67 == 7 || moby->f67 == 8) {
            func_004E1AE8(vars->f222);
            func_004E1AE8(vars->f224);
            func_004E1AE8(vars->f220);
            func_004E1AE8(vars->f226);
            func_004E1AE8(vars->f26C);
            vars->f1FB = 2;
        } else {
            if (!sound_alive(moby, vars->f222)) {
                vars->f222 = func_004E1F90(3, 4, moby);
            }
            func_L00_0066D6B0(vars->f222, 0x300);
        }
        break;
    case 0:
        if (!func_L05_004690E8(moby)) {
            func_004E1AE8(vars->f224);
            func_004E1AE8(vars->f220);
            func_004E1AE8(vars->f226);
            func_004E1AE8(vars->f26C);
            vars->f1FB = 1;
        } else if (moby->f67 == 0xA) {
            func_004E1AE8(vars->f224);
            func_004E1AE8(vars->f220);
            func_004E1AE8(vars->f226);
            func_004E1AE8(vars->f26C);
            func_004E1F90(0, 0, moby);
            vars->f1FB = 2;
        } else {
            f32 speed, wobble, turn, thrust;
            s32 pitch, volume;

            if (!sound_alive(moby, vars->f220)) {
                vars->f220 = func_004E1F90(2, 4, moby);
            }
            speed = length_of(&vars->f2A0);
            vars->f228 = func_00453B10(vars->f228, 0.07853982f);
            wobble = func_00453940(vars->f228);
            pitch = func_004756A8(-0x17D, 0x477, speed);
            func_L01_00627218(vars->f220, pitch + (s32)(wobble * 40.0f));
            func_L00_0066D6B0(vars->f220, 0x300);
            turn = fabs_asm(vars->f2C0);
            if (turn > 0.00001f) {
                if (!sound_alive(moby, vars->f226)) {
                    vars->f226 = func_004E1F90(5, 4, moby);
                }
                turn *= 2.0f;
                turn = turn < 1.0f ? turn : 1.0f;
                turn = turn > 0.0f ? turn : 0.0f;
                volume = func_004756A8(0x258, 0x2EE, turn);
                func_L00_0066D6B0(vars->f226, volume);
                pitch = func_004756A8(0, 0x2FA, turn);
                func_L01_00627218(vars->f226, pitch);
            } else {
                func_004E1AE8(vars->f226);
            }
            thrust = 0.0f;
            if (pad != 0) {
                thrust = pad->f10C;
            }
            if (thrust > 0.0001f) {
                if (!sound_alive(moby, vars->f224)) {
                    vars->f224 = func_004E1F90(4, 4, moby);
                }
                volume = func_004756A8(0, 0x200, thrust);
                pitch = func_004756A8(-0xFE, 0xFE, thrust);
                func_L00_0066D6B0(vars->f224, volume);
                func_L01_00627218(vars->f224, pitch);
            } else {
                func_004E1AE8(vars->f224);
            }
            if (pad != 0 && (pad->f1A0 & 0x200)) {
                if (!sound_alive(moby, vars->f26C)) {
                    if (vars->f170->f2B8->f266D != 0) {
                        Sound *sound;
                        vars->f26C = func_004E1F90(0xB, 0x24, moby);
                        sound = func_00453EB0(vars->f26C);
                        if (sound != 0 && sound->f4 != 0) {
                            sound->f4->f19 |= 0x10;
                        }
                    } else {
                        vars->f26C = func_004E1F90(0xB, 4, moby);
                    }
                }
            } else {
                func_004E1AE8(vars->f26C);
            }
        }
        break;
    }
}
