/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Class;

typedef struct Moby Moby;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[2];
    u8 f23;
    Class *f24;
    u8 pad28[8];
    u8 f30;
    u8 pad31;
    u16 f32;
    u16 f34;
    u8 pad36[0x64 - 0x36];
    u8 f64;
    u8 pad65[0x70 - 0x65];
    f32 f70;
    u8 pad74[0x98 - 0x74];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    struct Vars *fAC;
    u8 padB0[8];
    Moby *fB8;
    s16 fBC;
    u8 padBE[2];
    vu0_q rows[3];
    vu0_q fF0;
};

typedef struct Vars {
    u8 pad0[0x74];
    f32 f74;
    u8 pad78[0xC8 - 0x78];
    f32 fC8;
    u8 padCC[0x200 - 0xCC];
    f32 f200;
    s32 f204;
    u8 pad208[0x214 - 0x208];
    f32 f214;
    u8 pad218[0x230 - 0x218];
    u8 f230;
    u8 pad231;
    u8 f232;
    u8 pad233[3];
    u8 f236;
    u8 pad237[0x290 - 0x237];
    Moby *shield;
    f32 shield_scale;
    f32 f298;
} Vars;

extern s32 D_0021E824;
extern s32 D_0021E828;
extern u8 D_00397EA0[];
extern void func_00484098(Moby *);
extern void func_00488870(Moby *, f32, f32, f32, f32);
extern void func_004888E0(Moby *, f32, f32, f32, f32, f32, f32, f32);
extern void func_00488980(Moby *, f32, f32, f32);
extern void func_004844E0(Moby *, void *, s32);
extern void func_00479580(Moby *, u32);
extern Moby *moby_spawn(s32, s32);
extern void moby_update_bounds(Moby *);
extern void func_004E1A58(Moby *, s32);
extern void moby_set_state(Moby *, s32, s32);

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z, f32 w) {
    return vu0_join(vu0_quad_floats(x, y), vu0_quad_floats(z, w));
}

/* The three basis rows of a moby from its Euler angles. */
static __inline__ void set_rows(Moby *moby) {
    f32 *rot = (f32 *)&moby->fF0;
    f32 t[2];
    f32 sa, ca, sb, cb, sc, cc, ss, cs;
    s32 vf15;
    vu0_q q;

    q = vu0_call_c60(rot[0], vf15);
    t[0] = vec_x(q);
    t[1] = vec_x(__builtin_prot3w(q));
    sa = t[0];
    ca = t[1];
    q = vu0_call_c60(rot[1], vf15);
    t[0] = vec_x(q);
    t[1] = vec_x(__builtin_prot3w(q));
    sb = t[0];
    cb = t[1];
    q = vu0_call_c60(rot[2], vf15);
    t[0] = vec_x(q);
    t[1] = vec_x(__builtin_prot3w(q));
    sc = t[0];
    cc = t[1];
    ss = sa * sb;
    cs = ca * sb;
    moby->rows[0] = make_row(cb * cc, cb * sc, -sb, 0.0f);
    moby->rows[1] = make_row(cc * ss - ca * sc, ca * cc + ss * sc, cb * sa, 0.0f);
    moby->rows[2] = make_row(cs * cc + sa * sc, -cc * sa + cs * sc, ca * cb, 0.0f);
}

/* On its first frame, sets up the moby's motion and its attached part; returns 1 in state 0, else 0. */
s32 func_L01_00456630(Moby *moby) {
    Vars *vars;
    Moby *link;
    Moby *shield;

    if (moby->f20 != 0) {
        return 0;
    }
    vars = moby->fAC;
    if (D_0021E824 == 0 && D_0021E828 == 1) {
        moby->f64 = 0;
    }
    link = moby->fB8;
    if (link != 0 && link->fBC == moby->fBC) {
        return 1;
    }
    func_00484098(moby);
    func_00488870(moby, 0.7f, 0.1f, 0.8f, 1.5f);
    func_004888E0(moby, 0.0044444446f, 0.0044444446f, 0.058333337f, 0.09166667f, 0.0f, 0.0f, 0.0f);
    func_00488980(moby, 0.0069813174f, 0.0069813174f, 0.20943953f);
    func_004844E0(moby, D_00397EA0, 0);
    vars->f74 = 15.0f;
    vars->f230 = 0x14;
    vars->f232 = 0xE;
    vars->f236 = 1;
    vars->f214 = 1.75f;
    vars->f204 = 1;
    vars->fC8 = 1.0f;
    vars->f200 = 1.0f;
    func_00479580(moby, 0x8000DF00);
    moby->f23 = 0;
    moby->f34 |= 0x2000;
    vars->f298 = 0.0f;
    shield = moby_spawn(0x2129, 0x2B0);
    vars->shield = shield;
    if (shield != 0) {
        shield->fB8 = moby;
        vars->shield->f30 = moby->f30;
        vars->shield->f32 = moby->f32;
        vars->shield->f10 = moby->f10;
        vars->shield->fF0 = moby->fF0;
        set_rows(vars->shield);
        vars->shield->f34 |= 2;
        vars->shield->f98 = 0;
        func_00479580(vars->shield, 0x807F7F7F);
        vars->shield->f34 |= 0xA00;
        vars->shield->f23 = 0;
        vars->shield_scale = 0.0f;
        vars->shield->f70 = moby->f24->f24 * 0.0f;
        moby_update_bounds(moby);
    }
    moby->f98 = 0;
    moby->f34 = (moby->f34 | 0x41) & 0xEFFF;
    func_004E1A58(moby, 1);
    moby->f98 = 0;
    moby->f34 |= 2;
    moby_set_state(moby, 1, -1);
    return 1;
}
