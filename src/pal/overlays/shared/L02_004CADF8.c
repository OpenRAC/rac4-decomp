/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad0000[0x2663];
    u8 f2663;
    u8 pad2664[0x266D - 0x2664];
    u8 f266D;
    u8 pad266E[0x2EF0 - 0x266E];
    void *f2EF0;
    u8 pad2EF4[0x2F04 - 0x2EF4];
    f32 f2F04[3];
} Player;

typedef struct {
    u8 pad000[0x1F0];
    vu0_q f1F0;
    vu0_q f200;
    u8 pad210[0x250 - 0x210];
    vu0_q f250;
    u8 pad260[0x2B8 - 0x260];
    Player *f2B8;
    Player *f2BC;
    u8 pad2C0[0x2D8 - 0x2C0];
    s32 f2D8;
    u8 pad2DC[0x2F0 - 0x2DC];
    s32 f2F0;
} Vehicle;

typedef struct {
    u8 pad000[0x170];
    Vehicle *f170;
    u8 pad174[0x1CC - 0x174];
    u8 f1CC;
    u8 pad1CD[0x1F4 - 0x1CD];
    f32 f1F4;
    f32 f1F8;
    f32 f1FC;
    u8 pad200[2];
    u8 f202;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x67 - 0x21];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    Vars *fAC;
    u8 padB0[0xF0 - 0xB0];
    vu0_q fF0;
} Moby;

typedef struct {
    u8 pad00[0xB0];
    f32 fB0;
    u8 padB4[0xB9 - 0xB4];
    u8 fB9;
    u8 padBA[0xC0 - 0xBA];
} Probe;

extern Probe D_L02_0039AC30[3];

extern s32 func_00453D80(void *);
extern f32 func_0046C940(void *);
extern void func_00474368(void *, s32, s32);
extern s32 func_004E2EF0(s32, s32, void *);
extern s32 func_L02_004C6850(Moby *, Vars *);
extern s32 func_L02_004C6860(Moby *, Vars *);
extern void func_L02_004C6950(Moby *, Vars *);
extern void func_L02_004C6B18(Moby *, Vars *);
extern s32 func_L02_004C6E68(Moby *, Vars *);
extern s32 func_L02_004C73C0(Moby *, Vars *);
extern void func_L02_004CA4E0(Moby *, Vars *, s32);

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q squares = vu0_mul(v, v);

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(squares, vu0_ones()), saved));
}

static __inline__ f32 smaller(f32 a, f32 b) {
    return a < b ? a : b;
}

static __inline__ f32 larger(f32 a, f32 b) {
    return a > b ? a : b;
}

/* The smallest reading of the probes that are on, at most 1. */
static __inline__ f32 nearest(void) {
    f32 best = 1.0f;
    Probe *probe = D_L02_0039AC30;

    do {
        if (probe->fB9 != 0 && probe->fB0 < best) {
            best = probe->fB0;
        }
        probe++;
    } while ((s32)probe < (s32)&D_L02_0039AC30[3]);
    return best;
}

/* Hands the place of an object to a player. */
static __inline__ void give_place(Player **player, const Moby *moby) {
    (*player)->f2F04[0] = vu0_lane_x(moby->f10);
    (*player)->f2F04[1] = vu0_lane_y(moby->f10);
    (*player)->f2F04[2] = vu0_lane_z(moby->f10);
}

/* Runs the walker by its state (on foot, folding up, unfolding, landing), moves its tilt
 * towards the limits and gives its place to the two players in it. */
void func_L02_004CADF8(Moby *moby) {
    Vars *vars = moby->fAC;
    Vehicle *vehicle = vars->f170;
    f32 best, limit;

    if (moby->f67 == 0xB && vars->f202 != 0) {
        return;
    }
    switch (moby->f20) {
    case 2:
        if (func_L02_004C6850(moby, vars)) {
            func_L02_004C6950(moby, vars);
        }
        break;
    case 3:
        if (func_L02_004C6860(moby, vars)) {
            func_L02_004C6B18(moby, vars);
        } else if (func_0046C940(vehicle->f2B8->f2EF0) > 7.0f) {
            vars->f1F8 += 0.027027028f;
            if (vars->f1F8 >= 1.0f) {
                vars->f1F8 = 1.0f;
                func_004E2EF0(2, 0, moby);
                func_00474368(moby, 4, -1);
                if (vehicle->f2B8 != 0) {
                    vehicle->f2B8->f2663 = 0;
                }
            }
        }
        func_L02_004C73C0(moby, vars);
        func_L02_004CA4E0(moby, vars, 0);
        break;
    case 4: {
        s32 moving;

        if (func_L02_004C6860(moby, vars)) {
            func_L02_004C6B18(moby, vars);
            func_L02_004C73C0(moby, vars);
            moving = 0;
        } else {
            moving = func_L02_004C6E68(moby, vars);
        }
        func_L02_004CA4E0(moby, vars, moving);
        break;
    }
    case 5:
        func_00453D80(&vars->f1CC);
        if (func_L02_004C6850(moby, vars)) {
            func_L02_004C6950(moby, vars);
        }
        func_L02_004C73C0(moby, vars);
        func_L02_004CA4E0(moby, vars, 0);
        best = nearest();
        if (vars->f1CC == 0 && best < 0.3f && length_of(vehicle->f250) < 0.020000001f) {
            vehicle->f2F0 = 0;
            qzero_r(&vehicle->f250);
            func_00474368(moby, 2, -1);
        }
        break;
    }
    limit = vars->f1F4;
    if (limit < 0.0f) {
        vars->f1FC = smaller(-limit, vars->f1FC + 0.120000005f);
    } else {
        vars->f1FC = larger(0.18f, vars->f1FC - 0.18f);
    }
    if (vehicle->f2D8 & 4) {
        if (vehicle->f2B8 != 0 && vehicle->f2B8->f266D != 0) {
            give_place(&vehicle->f2B8, moby);
        }
        if (vehicle->f2BC != 0 && vehicle->f2BC->f266D != 0) {
            give_place(&vehicle->f2BC, moby);
        }
        vehicle->f1F0 = moby->f10;
        vehicle->f200 = moby->fF0;
    }
}
