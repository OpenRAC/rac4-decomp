/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 p0[0x123];
    u8 f123;
    u8 p124[0x490 - 0x124];
    f32 f490;
    f32 f494;
    f32 f498;
    f32 f49C;
    s32 f4A0;
    u8 p4A4[0x4B0 - 0x4A4];
    vu0_q f4B0;
    vu0_q f4C0;
} Vars;

typedef struct {
    u8 p0[0x20];
    u8 f20;
    u8 p21[0xAC - 0x21];
    Vars *vars;
    u8 pB0[0xBE - 0xB0];
    u8 fBE;
} Moby;

typedef struct {
    s32 f0;
    s32 f4;
    u8 p8[0xD8 - 8];
    f32 fD8;
    f32 fDC;
} Motion;

extern s32 func_L01_004C4108(Moby *);
extern s32 func_L01_004C45A0(Moby *);
extern s32 func_00483368(Moby *);
extern s32 rand_int(s32, s32);
extern void func_00472798(vu0_q *, f32, f32);
extern f32 collision_ground_height(vu0_q, s32, Moby *, f32, f32);
extern void func_00480EC8(Moby *, vu0_q, f32);
extern Motion *func_004765F0(Moby *);
extern void moby_set_state(Moby *, s32, s32);
extern s32 timer_tick(s32 *);
extern s32 func_L01_004C43C0(Moby *);
extern void des_method_set_decrypt_key(Moby *);
extern void func_L00_00687838(Moby *, s32);
extern void func_L01_004C4618(Moby *);

/* Whether this is the first update since the last change of state. */
static __inline__ s32 is_first(Moby *moby) {
    u8 flags = moby->fBE;

    if ((flags ^ 1) & 1) {
        moby->fBE = flags | 1;
        return 1;
    }
    return 0;
}

/* Updates an object that walks to points picked at random round its home: at the start of the state it picks a time and
   a point on the ground, and it starts over when it has arrived or the time is up. */
void func_L01_004C3EF0(Moby *moby) {
    Vars *vars = moby->vars;
    s32 shown;

    if (func_L01_004C4108(moby)) {
        return;
    }
    if (func_L01_004C45A0(moby)) {
        return;
    }
    shown = 1;
    switch (moby->f20) {
    case 1:
        if (func_00483368(moby) == 0) {
            if (is_first(moby)) {
                f32 ground;

                vars->f4A0 = rand_int(0x78, 0x168);
                func_00472798(&vars->f4C0, -vars->f490, vars->f490);
                vars->f4C0 = vu0_add_xyz(vars->f4C0, vars->f4B0);
                ground = collision_ground_height(vars->f4C0, 0, moby, 0.5f, 32.0f);
                vars->f4C0 = vu0_set_z(vars->f4C0, vu0_float_x(ground));
            }
            if (vars->f123 == 0) {
                func_00480EC8(moby, vars->f4C0, vars->f498 * (1.0f / 60.0f));
                if (((func_004765F0(moby)->f4 & 4) && func_004765F0(moby)->fDC == 0.0f &&
                     func_004765F0(moby)->fD8 == 0.0f) ||
                    vars->f4A0 == 0) {
                    moby_set_state(moby, moby->f20, -1);
                }
            }
            timer_tick(&vars->f4A0);
        }
        break;
    case 2:
        if (is_first(moby)) {
            func_L01_004C43C0(moby);
        }
        return;
    case 3:
        break;
    }
    des_method_set_decrypt_key(moby);
    func_L00_00687838(moby, shown);
    func_L01_004C4618(moby);
}
