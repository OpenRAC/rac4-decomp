/* cflags: -fno-gcse */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0x10];
    u8 frames;
} Sequence;

typedef struct {
    u8 pad00[0x4C];
    Sequence *f4C;
} MobyClass;

typedef struct {
    u8 f00;
    u8 f01;
    s16 pad02;
    s32 pad04[15];
} Seat;

typedef struct {
    u8 pad000[0x250];
    vu0_q f250;
    u8 pad260[0x2E8 - 0x260];
    f32 f2E8;
    f32 f2EC;
    f32 f2F0;
} Body;

typedef struct {
    u8 pad000[0x54];
    s32 f54;
    u8 pad058[0x170 - 0x58];
    Body *f170;
    s32 f174;
    f32 f178;
    f32 f17C;
    u8 pad180[0x1E8 - 0x180];
    s32 f1E8, f1EC;
    u8 f1F0, f1F1, f1F2, f1F3, f1F4, f1F5, f1F6, f1F7, f1F8, f1F9, f1FA, f1FB;
    s32 f1FC;
    u8 pad200[8];
    s32 f208, f20C, f210, f214, f218, f21C;
    u8 pad220[0xC];
    f32 f22C;
    u8 pad230[0x34];
    u8 f264;
    u8 pad265[0x2A0 - 0x265];
    vu0_q f2A0, f2B0, f2C0, f2D0;
    Seat f2E0[2];
    Seat f360[2];
    Seat f3E0[2];
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q f10;
    u8 pad20[4];
    MobyClass *f24;
    u8 pad28[0x2C];
    u8 f54;
    u8 pad55[0xAC - 0x55];
    Vars *vars;
} Moby;

extern s32 func_0046C718(Moby *, s32, Seat *);
extern s32 rand_below(s32);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern void moby_set_state(Moby *, s32, s32);

/* Sets a vehicle to its first state: no speed, default handling, its joints attached and its idle animation at a random frame. */
void func_L05_00465258(Moby *moby) {
    Vars *vars = moby->vars;
    s32 i;

    vars->f2A0 = 0;
    vars->f2B0 = 0;
    vars->f2C0 = 0;
    vars->f174 = 0;
    vars->f17C = vu0_lane_z(moby->f10);
    vars->f178 = 1.0f;
    vars->f2D0 = 0;
    vars->f22C = -1.0f;
    vars->f264 = 0x40;
    vars->f1F4 = 8;
    vars->f1F5 = 30;
    vars->f1F6 = 6;
    vars->f1F7 = 60;
    vars->f1FC = 0;
    vars->f208 = 0;
    vars->f210 = 0;
    vars->f20C = 0;
    vars->f214 = 0;
    vars->f1E8 = 0;
    vars->f1EC = 0;
    vars->f218 = 0;
    vars->f21C = 0;
    vars->f1F1 = 0;
    vars->f1F3 = 0;
    vars->f1F0 = 0;
    vars->f1F8 = 0;
    vars->f1F9 = 0;
    vars->f1FA = 0;
    vars->f170->f250 = 0;
    vars->f170->f2EC = vars->f54;
    vars->f170->f2E8 = vars->f170->f2EC;
    vars->f170->f2F0 = 0.0f;
    for (i = 0; i < 2; i++) {
        if (vars->f2E0[i].f01 == 0) {
            func_0046C718(moby, i + 2, &vars->f2E0[i]);
        }
        if (vars->f360[i].f01 == 0) {
            func_0046C718(moby, i + 4, &vars->f360[i]);
        }
        if (vars->f3E0[i].f01 == 0) {
            func_0046C718(moby, i, &vars->f3E0[i]);
        }
    }
    if (moby->f54 != 1) {
        moby_set_anim(moby, 1, 0, rand_below(moby->f24->f4C->frames));
    }
    moby_set_state(moby, 1, -1);
}
