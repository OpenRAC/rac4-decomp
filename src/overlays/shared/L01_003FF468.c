/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

struct Vars;

typedef struct Crate {
    u8 pad00[0x10];
    vu0_q f10;
    u8 f20;
    u8 f21;
    u8 pad22[0xC];
    s16 f2E;
    u8 f30;
    u8 pad31[0x63];
    u16 f94;
    u8 pad96[0x16];
    struct Vars *fAC;
    u8 padB0[0xC];
    s16 fBC;
    u8 padBE[0x22];
    vu0_q fE0;
    f32 fF0;
    f32 fF4;
    f32 fF8;
} Crate;

typedef struct Vars {
    u8 pad00[0x130];
    Crate *f130;
    Crate *f134;
    u8 pad138[0x4];
    s32 f13C;
    f32 f140;
    u8 pad144[0x10];
    s32 f154;
    s16 f158;
    s16 f15A;
    u8 pad15C[0x14];
    vu0_q f170;
    vu0_q f180;
    Crate *f190;
    f32 f194;
} Vars;

typedef struct {
    s32 f0;
    s32 pad04[3];
    struct {
        s32 pad00[3];
        s32 fC;
    } f10[1];
} Route;

typedef struct {
    u8 pad00[0x18];
    Crate *f18;
    u8 pad1C[0x4];
    vu0_q f20;
} Hit;

extern Hit D_00242340;
extern Route *D_00297680[];

s32 func_00472560(s32);
f32 func_00453B10(f32, f32);
s32 func_00441088(vu0_q *, vu0_q *, s32, Crate *, s32);
s32 func_004776D8(Crate *);
s32 func_00477FE0(Crate *);
void func_L00_005ED5A0(Crate *, Crate *, vu0_q, f32 *, vu0_q *, vu0_q *);
s32 func_L01_00592288(Crate **, s32, s32, s32);
s32 func_L01_00592370(Crate **, Crate *, s32, s32);

static __inline__ void clear_w(vu0_q *v) {
    *v = vu0_set_w(*v, vu0_w_bits(0));
}

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);

    saved[1] = vu0_sqrt_slot_x(sum, &saved[0]);
    return vec_x(saved[1]);
}

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    return length(vu0_sub_xyz(b, a));
}

/* Settles a crate, or its whole group, into stacks: looks for the ground under each one, links it
   to the crate below and passes a moving ground up the stack. A single crate has no member slot yet
   when it is fixed to the ground; the callee does not read that argument. start, the crate given, is
   used again further down for the vars of the crate below. The
   do { } while (0) round the attach call is there for the registers only. */
void func_L01_003FF468(void *start) {
    vu0_q top, bottom;
    Crate *crate = start;
    Crate *member;
    vu0_q up, down;
    Crate *other;
    Vars *vars;
    Vars *under;
    vu0_q *at;
    Route *route;
    s32 group, i, kind;

    vars = crate->fAC;
    group = crate->f21;
    *(s32 *)((u8 *)vars + 0x13C) |= 4;
    if (group == 0xFF) {
        if (crate->fBC == 0x1F4 && func_00472560(2) != 0 && crate->fF0 == 0.0f && crate->fF4 == 0.0f) {
            crate->fF8 = func_00453B10(crate->fF8, 1.5707964f);
        }
        *(s16 *)((u8 *)vars + 0x158) = crate->f94;
        *(f32 *)((u8 *)vars + 0x140) = 1.0f;
        *(s32 *)((u8 *)vars + 0x13C) |= 1;
        at = &crate->f10;
        top = *at;
        bottom = *at;
        top = vu0_add_z(top, vu0_float_x(*(f32 *)((u8 *)vars + 0x140) * 0.5f));
        bottom = vu0_set_z(bottom, vu0_lit_x(0.1f));
        if (func_00441088(&top, &bottom, 2, 0, 0) == 0) {
            vars->f134 = 0;
            return;
        }
        if (D_00242340.f18 == 0) {
            crate->f10 = vu0_copy_z(crate->f10, D_00242340.f20);
            vars->f134 = 0;
            return;
        }
        if (func_004776D8(D_00242340.f18) != 0)
            return;
        vars->f134 = 0;
        *(s32 *)((u8 *)vars + 0x13C) |= 8;
        if (func_00477FE0(D_00242340.f18) != 0) {
            do {
                if (crate != 0) crate->f2E = 0x7F80;
                func_L00_005ED5A0(member, D_00242340.f18, crate->f10, &crate->fF0, &vars->f170, &vars->f180);
                vars->f194 = 0;
            } while (0);
            vars->f190 = D_00242340.f18;
        }
        return;
    }

    func_L01_00592288(&crate, group, 0, 0);
    while (crate != 0) {
        vars = crate->fAC;
        if (func_004776D8(crate) != 0) {
            if (crate->fBC == 0x1F4 && func_00472560(2) != 0 && crate->fF0 == 0.0f && crate->fF4 == 0.0f) {
                crate->fF8 = func_00453B10(crate->fF8, 1.5707964f);
            }
            *(s16 *)((u8 *)vars + 0x158) = crate->f94;
            *(f32 *)((u8 *)vars + 0x140) = 1.0f;
            *(s32 *)((u8 *)vars + 0x13C) |= 1;
            at = &crate->f10;
            top = *at;
            bottom = *at;
            top = vu0_add_z(top, vu0_float_x(*(f32 *)((u8 *)vars + 0x140) * 0.5f));
            bottom = vu0_set_z(bottom, vu0_lit_x(0.1f));
            if (func_00441088(&top, &bottom, 2, 0, 0) == 0) {
                vars->f134 = 0;
            } else if (D_00242340.f18 == 0) {
                crate->f10 = vu0_copy_z(crate->f10, D_00242340.f20);
                vars->f134 = 0;
            } else if (func_004776D8(D_00242340.f18) == 0 && (u16)(D_00242340.f18->fBC - 0x128) >= 2) {
                vars->f134 = 0;
                crate->f30 = 0xFF;
                *(s32 *)((u8 *)vars + 0x13C) |= 8;
            } else if (D_00242340.f18->fAC == 0) {
                vars->f134 = 0;
            } else if (D_00242340.f18->f21 != crate->f21) {
                vars->f134 = 0;
            } else if (func_004776D8(D_00242340.f18) != 0) {
                vars->f134 = D_00242340.f18;
                crate->f10 = D_00242340.f18->f10;
                crate->f10 = vu0_add_xyz(crate->f10, D_00242340.f18->fE0);
                vars = D_00242340.f18->fAC;
                if (func_004776D8(crate) != 0) {
                    vars->f130 = crate;
                } else {
                    vars->f130 = 0;
                }
            } else {
                vars->f134 = 0;
                crate->f10 = vu0_copy_z(crate->f10, D_00242340.f20);
            }
        }
        func_L01_00592370(&crate, crate, 0, 0);
    }
    func_L01_00592288(&member, group, 0, 0);
    while (member != 0) {
        vars = member->fAC;
        if (func_004776D8(member) != 0 && vars->f134 == 0) {
            at = &member->f10;
            up = *at;
            down = *at;
            up = vu0_add_z(up, vu0_float_x(*(f32 *)((u8 *)vars + 0x140) * 0.5f));
            down = vu0_set_z(down, vu0_lit_x(0.1f));
            if (func_00441088(&up, &down, 2, crate, 0) != 0) {
                if (D_00242340.f18 != 0 && func_00477FE0(D_00242340.f18) != 0) {
                    if (crate != 0) crate->f2E = 0x7F80;
                    func_L00_005ED5A0(member, D_00242340.f18, member->f10, &member->fF0, &vars->f170, &vars->f180);
                    vars->f194 = 0;
                    vars->f190 = D_00242340.f18;
                    *(s32 *)((u8 *)vars + 0x13C) |= 8;
                }
            }
            for (crate = member; crate != 0; crate = vars->f130) {
                vars = crate->fAC;
                start = vars->f134 != 0 ? vars->f134->fAC : 0;
                under = start;
                if (under != 0) {
                    if (under->f190 != 0) {
                        crate->f30 = 0xFF;
                        *(s32 *)((u8 *)vars + 0x13C) |= 8;
                        vars->f170 = under->f170;
                        vars->f180 = under->f180;
                        vars->f190 = under->f190;
                        vars->f194 = under->f194 + 1.0f;
                    }
                }
                if ((vars->f15A != 0 || crate->fBC == 0x1F5 || crate->fBC == 0x200) && vars->f130 != 0 &&
                    vars->f154 != -1) {
                    route = D_00297680[vars->f154];
                    if (route->f0 == 0) {
                        vars->f154 = -1;
                    } else {
                        kind = route->f10[0].fC;
                        if (kind == 1 || kind == 3) {
                            vars->f154 = -1;
                        } else if (kind == 0x111) {
                            vars->f154 = -1;
                        } else if ((u32)(kind - 0x11) < 0x100) {
                            if (kind - 0x10 >= route->f0) {
                                vars->f154 = -1;
                            } else {
                                route->f10[0].fC = kind + 1;
                            }
                        } else {
                            route->f10[0].fC = 0x11;
                            for (i = 0; i < D_00297680[vars->f154]->f0; i++) {
                                clear_w((vu0_q *)&D_00297680[vars->f154]->f10[i]);
                            }
                        }
                    }
                }
            }
        }
        func_L01_00592370(&member, member, 0, 0);
    }

    func_L01_00592288(&crate, group, 0, 0);
    while (crate != 0) {
        if (func_004776D8(crate) != 0) {
            func_L01_00592370(&other, crate, 0, 0);
            while (other != 0) {
                if (func_004776D8(other) != 0) {
                    distance(other->f10, crate->f10);
                }
                func_L01_00592370(&other, other, 0, 0);
            }
        }
        func_L01_00592370(&crate, crate, 0, 0);
    }
}
