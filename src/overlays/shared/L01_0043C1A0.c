/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x124];
    f32 health;
    u8 pad128[0x26];
    s16 flash;
    u8 pad150[0x64];
    s32 f1B4;
    u8 pad1B8[0xA];
    u16 wait;
    u8 pad1C4[8];
    f32 range;
    u8 pad1D0[4];
    s32 target;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x46];
    u8 f67;
    u8 pad68[0xC];
    u16 hits;
    u8 pad76[0x36];
    Vars *vars;
    u8 padB0[0xC];
    s16 kind;
    u8 padBE[0x22];
    vu0_q velocity;
    u8 padF0[0x10];
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
} Player;

extern Player *D_0021E808;
extern s32 D_0021E948;
extern s32 D_00222A90;
extern Moby *D_00222D14;
extern vu0_q D_002301C0[];
extern void func_004493E8(void *, void (*)(Moby *), Moby *);
extern s32 func_00453538(u16 *);
extern void func_0046BDD0(void *);
extern void func_00473A88(Moby *, s32, s32);
extern void func_0047B320(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern s32 func_004E1F90(s32, s32, void *);
extern s32 func_L01_00401070(Moby *, vu0_q, vu0_q, s32, s32, f32);
extern void func_L01_0043C558(Moby *);
extern void func_L01_0043C628(Moby *);
extern void func_L01_0043C928(void *);
extern s32 func_L01_005A4648(void *);
extern s32 func_L01_005A4680(void *);
extern s32 func_L01_005AE158(void *);

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

static __inline__ s32 below(f32 a, f32 b) {
    s32 r = a < b;
    return (u8)r;
}

/* A target that can be hit: takes hits and shows them, reports when the player is near, and breaks apart. */
void func_L01_0043C1A0(Moby *moby) {
    Vars *vars = moby->vars;

    switch (moby->state) {
    case 0:
        func_L01_0043C628(moby);
        func_00473A88(moby, 1, -1);
        break;
    case 1: {
        f32 health;
        Moby *target;

        if (moby->f67 != 0) {
            moby->f67--;
        }
        if (vars->target >= 0 && (target = &D_00222D14[vars->target]) != 0 && target->state != 0xFE && target->state != 0xFD) {
            func_L01_005A4680(moby);
        } else {
            func_L01_005A4648(moby);
        }
        health = vars->health;
        if (vars->f1B4 > 0 && vars->f1B4 != 0x20DE) {
            u16 hits = moby->hits;

            func_00453538(&vars->wait);
            if (func_L01_005AE158(moby)) {
                if (vars->wait == 0 && ((moby->kind == 0x2073 && hits != moby->hits) || moby->kind == 0x2639)) {
                    func_004E1F90(0, 0, moby);
                    vars->wait = 0x14;
                }
                if (vars->health <= 0.0f) {
                    func_00473A88(moby, 2, -1);
                }
            }
        }
        if (vars->health < health) {
            vars->flash = 0x11;
        }
        if (D_0021E948 != 0 && below(length(vu0_sub_xyz(D_0021E808->position, moby->position)), vars->range)) {
            func_004493E8(&D_00222A90, func_L01_0043C558, moby);
        }
        break;
    }
    case 2: {
        vu0_q way;

        func_L01_005A4648(moby);
        way = vu0_sub_xyz(D_002301C0[0], moby->position);
        vu0_normalize(&way);
        func_L01_00401070(moby, moby->position, way, 1, 1, 5.0f);
        func_004E1F90(1, 0, moby);
        func_0047B320(moby, 0xFFFF, vu0_resize_copy(moby->velocity, 2.0f), 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0,
                      -1.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
        func_L01_0043C928(moby);
        func_0046BDD0(moby);
        break;
    }
    }
}
