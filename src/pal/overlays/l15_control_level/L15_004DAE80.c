/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Vars Vars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x10];
    u8 f30;
    u8 pad31;
    s16 f32;
    u8 pad34[2];
    u16 f36;
    u64 f38;
    u8 pad40[0x34];
    s16 f74;
    u8 pad76[0xAC - 0x76];
    Vars *vars;
    u8 padB0[8];
    struct Moby *owner;
} Moby;

typedef struct Timer {
    s32 start;
    s32 level;
} Timer;

struct Vars {
    u8 pad0[0x50];
    f32 f50;
    s32 f54;
    u8 pad58[0x64 - 0x58];
    f32 f64;
    u8 pad68[0x80 - 0x68];
    s8 f80;
    u8 pad81;
    s8 f82;
    u8 pad83[3];
    s8 f86;
    u8 pad87[5];
    s8 f8C;
    u8 pad8D[7];
    s8 f94;
    u8 pad95[0xE0 - 0x95];
    s8 fE0;
    u8 padE1[3];
    f32 fE4;
    s32 fE8;
    u8 padEC[0x104 - 0xEC];
    Moby *parts[3];
    u8 pad110[0x1B8 - 0x110];
    f32 f1B8;
    s32 f1BC;
    f32 f1C0;
    u8 pad1C4[0x1E0 - 0x1C4];
    s32 f1E0;
    s32 f1E4;
    s32 f1E8;
    u8 pad1EC[0x214 - 0x1EC];
    s32 f214;
    s32 f218;
    s32 f21C;
    Timer timers[6];
    s32 f250;
    s32 f254;
    u8 pad258[0x384 - 0x258];
    s32 f384;
    u8 pad388[0x3C4 - 0x388];
    s32 f3C4;
};

extern void func_0047C570(Moby *, s32);
extern s32 func_00472E70(s32, s32);
extern Moby *func_0046C1F0(s32, s32);
extern void func_00474260(Moby *, s32, s32, s32, f32);
extern void func_L00_006263E8__pal(f32);
extern void func_L00_00626408(s32);
extern void func_0049B3A8(s32, s32, s32);
extern void control_boss_update_parts(void *);
extern void func_00474368(void *, s32, s32);
extern s32 game_frame_count;
extern s32 game_difficulty[1];
extern s16 D_002221B8[4];
extern s32 D_002237A0[2];
extern s32 D_0039FE50[];
s16 D_002221C6 = 0;
s32 D_002221D4 = 0;
s8 D_002221D8 = 0;
s32 D_002221DC = 0;
s32 beam_gun_frame = 0;

/* The factor on the starting health for the difficulty (`game_difficulty`) and the count in D_002221D4. */
static __inline__ f32 health_share(void) {
    f32 share = 1.0f;

    if (game_difficulty[0] == 0) {
        if (D_002221D4 >= 2) {
            if (D_002221D4 >= 10) {
                share = 0.5f;
            } else {
                switch (D_002221D4) {
                case 2: case 3: case 4: share = 1.0f; break;
                case 5: case 6: share = 0.9f; break;
                case 7: share = 0.8f; break;
                case 8: share = 0.7f; break;
                case 9: share = 0.6f; break;
                }
            }
        }
    } else if (game_difficulty[0] == 1) {
        if (D_002221D4 >= 2) {
            if (D_002221D4 >= 10) {
                share = 0.5f;
            } else {
                switch (D_002221D4) {
                case 2: case 3: case 4: share = 1.0f; break;
                case 5: case 6: share = 0.9f; break;
                case 7: share = 0.8f; break;
                case 8: share = 0.7f; break;
                case 9: share = 0.6f; break;
                }
            }
        }
    } else if (game_difficulty[0] == 2) {
        if (D_002221D4 >= 2) {
            if (D_002221D4 >= 10) {
                share = 0.6f;
            } else {
                switch (D_002221D4) {
                case 2: case 3: case 4: share = 1.0f; break;
                case 5: case 6: case 7: share = 0.9f; break;
                case 8: case 9: share = 0.7f; break;
                }
            }
        }
    } else if (game_difficulty[0] == 3) {
        if (D_002221D4 >= 2) {
            if (D_002221D4 >= 10) {
                share = 0.7f;
            } else {
                switch (D_002221D4) {
                case 2: case 3: case 4: share = 1.0f; break;
                case 5: case 6: case 7: case 8: share = 0.9f; break;
                case 9: share = 0.8f; break;
                }
            }
        }
    } else if (game_difficulty[0] == 4) {
        if (D_002221D4 >= 2) {
            if (D_002221D4 < 10) {
                switch (D_002221D4) {
                case 2: share = 1.0f; break;
                case 3: share = 1.0f; break;
                case 4: share = 1.0f; break;
                case 5: share = 1.0f; break;
                case 6: share = 1.0f; break;
                case 7: share = 1.0f; break;
                case 8: share = 1.0f; break;
                case 9: share = 1.0f; break;
                }
            }
        }
    }
    return share;
}

/* Starts one of the six timers at a random moment of the past, so that they do not all run out together. */
static __inline__ void start_timer(Vars *vars, s32 i, s32 range) {
    vars->timers[i].start = game_frame_count - func_00472E70(0, range);
    vars->timers[i].level = -1;
}

/* Gives a part that hangs on another its owner's looks and place. */
static __inline__ void place_part(Moby *moby, Vars *vars, s32 i, s32 health) {
    vars->parts[i]->f30 = moby->f30;
    vars->parts[i]->f32 = moby->f32;
    vars->parts[i]->owner = moby;
    vars->parts[i]->f38 = moby->f38;
    vars->parts[i]->f74 = health;
    vars->parts[i]->pos = moby->pos;
}

/* Sets up the control level's large enemy: its limits, health, timers and the three parts that hang on it. */
void func_L15_004DAE80(Moby *moby) {
    Vars *vars = moby->vars;
    f32 share;
    s32 i;
    s32 j;

    *(vu0_q *)D_002237A0 = vu0_pack(vu0_pair_const(0x442F0000, 0x442F0000), vu0_pair_const(0x43FA4000, 0x3F800000));
    for (i = 6; i >= 0; i--) {
        D_002221B8[i] = 0;
    }
    D_002221C6 = 0;
    D_002221D8 = 0;
    share = (f32)(D_002221DC - 30000) / 90000.0f;
    vars->f1C0 = fmax_asm(fmin_asm(share, 1.0f), 0.0f);
    if (game_difficulty[0] >= 3) {
        vars->f1C0 = 1.0f;
    }
    moby->f30 = 0xFF;
    moby->f36 |= 0x10;
    moby->f32 = 0xFF;
    moby->f74 = 0x7F;
    vars->fE0 = 0;
    vars->fE8 = 2;
    vars->fE4 = 64.0f;
    vars->f80 = 0x14;
    vars->f82 = 0xE;
    vars->f64 = 1.0f;
    vars->f86 = 0;
    vars->f8C = 1;
    vars->f94 = 1;
    vars->f50 = vars->f54 * health_share();
    vars->f54 = vars->f50;
    func_0047C570(moby, 8);
    vars->f1BC = 0;
    vars->f1E0 = 0;
    vars->f384 = -1;
    vars->f3C4 = -1;
    vars->f214 = -1;
    vars->f1E4 = -1;
    vars->f1E8 = 0;
    vars->f218 = -1;
    vars->f1B8 = 500.5f;
    vars->f21C = -750;
    start_timer(vars, 0, 3000);
    start_timer(vars, 1, 3000);
    start_timer(vars, 2, 1500);
    start_timer(vars, 3, 1500);
    start_timer(vars, 4, 4500);
    start_timer(vars, 5, 15000);
    vars->f250 = 0;
    vars->f254 = -1;
    vars->parts[0] = func_0046C1F0(0x263D, 0);
    if (vars->parts[0] != 0) {
        place_part(moby, vars, 0, 0);
        func_00474260(vars->parts[0], 0, 0, 0, 0.0f);
    }
    vars->parts[1] = func_0046C1F0(0x260B, 0);
    if (vars->parts[1] != 0) {
        place_part(moby, vars, 1, 0x3F);
    }
    vars->parts[2] = func_0046C1F0(0x260C, 0);
    if (vars->parts[2] != 0) {
        place_part(moby, vars, 2, 0);
    }
    func_L00_006263E8__pal(1.0f);
    func_L00_00626408(0x75B2);
    func_0049B3A8(0, 0x400, 1);
    for (j = 7; j >= 0; j--) {
        D_0039FE50[j] = 0;
    }
    beam_gun_frame = 0;
    control_boss_update_parts(moby);
    func_00474368(moby, 0, 1);
}
