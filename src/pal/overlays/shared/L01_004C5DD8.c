/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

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

extern s32 func_L01_004C6008(Moby *);
extern s32 func_L01_004C64A0(Moby *);
extern s32 func_00483D30(Moby *);
extern s32 func_00472E70(s32, s32);
extern void func_00473078(vu0_q *, f32, f32);
extern f32 collision_ground_height(vu0_q, s32, Moby *, f32, f32);
extern void func_00481810(Moby *, vu0_q, f32);
extern Motion *func_00476ED0(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern s32 func_00453CE8(s32 *);
extern s32 func_L01_004C62C0(Moby *);
extern void des_method_set_decrypt_key(Moby *);
extern void func_L01_004C6608(Moby *, s32);
extern void func_L01_004C6518(Moby *);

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
void func_L01_004C5DD8(Moby *moby) {
    Vars *vars = moby->vars;
    s32 shown;

    if (func_L01_004C6008(moby)) {
        return;
    }
    if (func_L01_004C64A0(moby)) {
        return;
    }
    shown = 1;
    switch (moby->f20) {
    case 1:
        if (func_00483D30(moby) == 0) {
            if (is_first(moby)) {
                f32 ground;

                vars->f4A0 = (func_00472E70(0x64, 0x12C) * 5 + 2) / 6;
                func_00473078(&vars->f4C0, -vars->f490, vars->f490);
                vars->f4C0 = vu0_add_xyz(vars->f4C0, vars->f4B0);
                ground = collision_ground_height(vars->f4C0, 0, moby, 0.5f, 32.0f);
                vars->f4C0 = vu0_set_z(vars->f4C0, vu0_float_x(ground));
            }
            if (vars->f123 == 0) {
                func_00481810(moby, vars->f4C0, vars->f498 * 0.020000001f);
                if (((func_00476ED0(moby)->f4 & 4) && func_00476ED0(moby)->fDC == 0.0f &&
                     func_00476ED0(moby)->fD8 == 0.0f) ||
                    vars->f4A0 == 0) {
                    func_00474368(moby, moby->f20, -1);
                }
            }
            func_00453CE8(&vars->f4A0);
        }
        break;
    case 2:
        if (is_first(moby)) {
            func_L01_004C62C0(moby);
        }
        return;
    case 3:
        break;
    }
    des_method_set_decrypt_key(moby);
    func_L01_004C6608(moby, shown);
    func_L01_004C6518(moby);
}
