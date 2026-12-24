/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    s32 f10;
    u8 pad14[0x44 - 0x14];
    u16 f44;
} Class;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Class *f24;
    u8 pad28[0x30 - 0x28];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 flags;
    u16 f36;
    u8 pad38[0x48 - 0x38];
    f32 f48;
    u8 pad4C[0x54 - 0x4C];
    u8 anim;
    u8 f55;
    u8 pad56[0x60 - 0x56];
    u32 color;
    u8 f64;
    u8 f65;
    u8 pad66[0x6A - 0x66];
    u16 f6A;
    u8 pad6C[0x74 - 0x6C];
    u16 f74;
    u8 pad76[0x98 - 0x76];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    struct Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 id;
    u8 fBE;
    u8 padBF;
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct {
    u8 pad00[0x70];
    f32 f70;
    u8 pad74[0xC];
} Joint;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Timer;

typedef struct Vars {
    u8 pad000[0x7E];
    s16 f7E;
    u8 pad080[0x170 - 0x80];
    Joint joints[3];
    Timer timer;
    f32 far_reach;
    f32 f300;
    s32 f304;
    f32 f308;
    s32 f30C;
    s32 f310;
    s32 f314;
    u8 pad318[4];
    s32 team;
    s32 f320;
    s32 f324;
    s32 f328;
    f32 f32C;
    u8 pad330[0x33C - 0x330];
    s32 link;
    f32 f340;
    f32 f344;
    Moby *head;
    f32 f34C;
    u8 pad350[8];
    s32 f358;
    f32 f35C;
    s32 f360;
} Vars;

typedef struct {
    u32 f0;
    u8 pad04[0x28 - 4];
    s32 f28;
    u8 pad2C[0x2B8 - 0x2C];
    void *f2B8;
    void *f2BC;
} Guber;

typedef struct {
    u8 pad00[0x1C];
    s32 f1C;
} LinkVars;

typedef struct {
    u8 pad00[0x60];
    u32 color;
    u8 pad64[0xAC - 0x64];
    LinkVars *vars;
    u8 padB0[0x100 - 0xB0];
} Link;

typedef struct {
    u8 pad00[0x80];
    s32 f80[8];
} Teams;

typedef struct {
    u8 red, green, blue;
} Color;

typedef struct {
    u8 pad0[0xF];
    u8 fF;
} Match;

typedef struct {
    s32 value;
} Setting;

extern void func_00453608(void *, s32, s32);
extern f32 func_00453B10(f32, f32);
extern void func_0046BDD0(Moby *);
extern f32 func_004725D8(f32, f32);
extern void func_004737F0(Moby *, s32, f32);
extern void func_00473868(Moby *, s32, s32, f32);
extern void func_00473A88(Moby *, s32, s32);
extern void func_004E1A58(Moby *, s32);
extern Guber *func_005112C8(s32);
extern s32 func_00526DC0(void *, s32);
extern void func_00526F20(void *, s32);
extern s32 func_L00_005A7230(vu0_q *, s32, Moby *, void *, f32);
extern void func_L00_006A96C0(Moby *, s32);
extern s32 func_L01_004D2B58(Link *);
extern s32 func_L01_004D2B68(Link *);
extern void func_L01_004D2B78(Moby *);
extern void func_L01_004D2D00(Moby *);
extern s32 func_L01_004D3178(Vars *);
extern void func_L01_004D4B90(Moby *);
extern void func_L01_004D5088(Moby *, Vars *);
extern void func_L01_004D5170(Moby *, Vars *);
extern s32 func_L01_00665E20(void);
extern Guber *func_L01_006B3D48(Moby *, s32, s32);
extern Match *D_0021DFF0;
extern Setting D_0021E824;
extern u32 D_00220620;
extern u32 D_00220628;
extern s32 D_00220630;
extern Link *D_00222D14;
extern s32 D_00172378[];
extern Teams *D_0038F118[];
extern Color D_003BDBB0[];

static __inline__ void euler_basis(Moby *moby, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q q;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    q = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sx = sc[0];
    cx = sc[1];
    q = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sy = sc[0];
    cy = sc[1];
    q = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    moby->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    moby->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    moby->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

static __inline__ s32 first_run(Moby *moby) {
    u8 f = moby->fBE;

    if ((f ^ 1) & 1) {
        moby->fBE = f | 1;
        return 1;
    }
    return 0;
}

static __inline__ void play(Moby *moby, s32 anim, s32 frames) {
    if (moby->anim != anim) {
        func_00473868(moby, anim, frames, 0.0f);
    }
    moby->f48 = 1.0f;
}

static __inline__ void hide(Moby *moby) {
    moby->f98 = 0;
    moby->flags = (moby->flags | 0x41) & 0xEFFF;
    func_004E1A58(moby, 1);
}

static __inline__ void show(Moby *moby) {
    moby->flags &= 0xFFBE;
    moby->flags |= moby->f24->f44 & 0x1000;
    moby->f98 = moby->f24->f10;
}

static __inline__ void sleep(Moby *moby) {
    moby->f98 = 0;
    moby->flags &= 0xEFFF;
}

static __inline__ void wake(Moby *moby) {
    moby->flags |= 0x1000;
    moby->f98 = moby->f24->f10;
}

static __inline__ void hide_head(Vars *vars) {
    vars->head->flags |= 0x41;
    vars->head->flags &= 0xEFFF;
    vars->head->f98 = 0;
    func_004E1A58(vars->head, 1);
}

static __inline__ void show_head(Vars *vars) {
    vars->head->flags &= 0xFFBE;
    vars->head->flags |= vars->head->f24->f44 & 0x1000;
    vars->head->f98 = vars->head->f24->f10;
}

static __inline__ s32 stands_up(Moby *moby) {
    return moby->id == 0x2555 || moby->id == 0x2556;
}

static __inline__ Guber *player_of(s32 id) {
    Guber *object = func_005112C8(id);
    Guber *player = 0;

    if (object != 0) {
        player = ((object->f0 & D_00220628) >> D_00220620) == 0 ? object : 0;
    }
    return player;
}

/* Updates a turret that belongs to a node: sets it up, unfolds it, lets it aim, fire and fall silent, and colors it and
 * its head in the colors of the team that owns the node. */
void func_L01_004D3CE8(Moby *moby) {
    Vars *vars = moby->vars;
    Guber *guber;
    s32 team;

    if (moby->f6A < 0xFFFF) {
        moby->f6A++;
    }
    team = func_L01_004D3178(vars);
    moby->f55 |= 0x10;
    if (moby->state != 0) {
        guber = func_005112C8((s32)moby);
        vars->team = team;
        guber->f28 = team;
        if (team == 0) {
            moby->fBE = (moby->fBE | 0x10) & 0xF7;
        } else if (team == 1) {
            moby->fBE = (moby->fBE | 8) & 0xEF;
        } else {
            moby->fBE &= 0xE7;
        }
    }
    if ((moby->f36 & 0x8000) && team != -2) {
        moby->f36 = (moby->f36 & 0x87FF) | (team << 11);
    }
    switch (moby->state) {
    case 0: {
        Timer *timer;
        f32 range, offset, near, far;
        s32 distance;

        if (D_0021DFF0->fF == 0) {
            func_0046BDD0(moby);
            return;
        }
        guber = func_L01_006B3D48(moby, -1, 1);
        vars->team = -2;
        guber->f28 = team;
        vars->f310 = 0;
        vars->f360 *= 1000;
        if (D_0021E824.value == 1) {
            vars->f358 = func_L01_00665E20();
            if (vars->f358 >= 0) {
                func_L00_006A96C0(moby, vars->f358);
            }
        }
        timer = &vars->timer;
        vars->timer.f0 = D_00220630;
        timer->f4 = 0;
        timer->f8 = 0;
        vars->f314 = 0;
        vars->f308 = 0.0f;
        if (vars->f324 == 0) {
            vars->f324 = 3;
        }
        if (vars->f328 == 0) {
            vars->f328 = 0x14;
            if (moby->id == 0x2556) {
                vars->f328 = 6;
            }
        }
        if (vars->f32C == 0.0f) {
            vars->f32C = 75.0f;
        }
        if (vars->f340 == 0.0f) {
            vars->f340 = 16.0f;
        }
        if (vars->f34C == 0.0f) {
            if (vars->f320 != 0) {
                vars->f34C = 128.0f;
            } else {
                vars->f34C = 16.0f;
            }
        }
        range = vars->f340 < vars->f34C ? vars->f34C : vars->f340;
        distance = (s32)range + 15;
        if (moby->f30 < distance) {
            moby->f30 = distance < 256 ? distance : 255;
        }
        if (moby->f32 < moby->f30) {
            moby->f32 = moby->f30;
        }
        offset = 0.0f;
        if (moby->id == 0x1A63) {
            offset = 1.5707964f;
        }
        moby->angle[2] = func_00453B10(moby->angle[2], offset);
        euler_basis(moby, moby->angle);
        vars->f35C = moby->angle[2];
        near = vars->f340 * 0.75f;
        far = vars->f34C * 0.75f;
        vars->f30C = -1;
        vars->f344 = near * near;
        vars->far_reach = far * far;
        if (vars->f320 != 0) {
            func_004737F0(moby, 2, 0.0f);
            moby->f48 = 1.0f;
            func_00473A88(moby, 3, -1);
        } else {
            func_00473A88(moby, 1, -1);
            func_004737F0(moby, 0, 0.0f);
            moby->f48 = 1.0f;
        }
        if (stands_up(moby)) {
            moby->f74 = 0;
            moby->f36 = (moby->f36 & 0xD7FF) | 0xD000;
        }
        moby->f64 = 10;
        moby->f65 = 0x19;
        func_00453608(&vars->joints[0], 0, 0x80);
        func_00453608(&vars->joints[1], 0, 0x80);
        func_00453608(&vars->joints[2], 0, 0x80);
        vars->joints[0].f70 = 1.0f;
        vars->joints[1].f70 = 1.0f;
        vars->joints[2].f70 = 1.0f;
        sleep(moby);
        break;
    }
    case 1:
        if (vars->f320 == 0) {
            vars->f7E = team;
            if (first_run(moby)) {
                sleep(moby);
                if (moby->anim != 0 && moby->anim != 4) {
                    func_00473868(moby, 4, 5, 0.0f);
                }
                if (stands_up(moby)) {
                    vars->f304 = 0;
                    vars->f300 = vars->f35C;
                }
            }
            if (moby->anim == 4 && (moby->f55 & 2)) {
                func_004737F0(moby, 0, 0.0f);
                moby->f48 = 1.0f;
                if (stands_up(moby)) {
                    func_L01_004D2B78(moby);
                }
                if (vars->head != 0) {
                    hide(moby);
                    show_head(vars);
                } else {
                    moby->f74 = 0;
                }
            }
            func_L01_004D5088(moby, vars);
        } else {
            func_00473A88(moby, 3, -1);
        }
        break;
    case 3:
        if (first_run(moby)) {
            if (vars->head != 0) {
                hide_head(vars);
                show(moby);
            } else {
                moby->f74 |= 3;
            }
            play(moby, 2, 1);
        }
        break;
    case 9:
        if ((D_00172378[0] & 0x1F) == 0) {
            if (func_L00_005A7230(&moby->position, 1, 0, 0, 0.75f) == 0) {
                func_L01_004D2D00(moby);
                if (vars->f320 != 0) {
                    func_00473A88(moby, 3, -1);
                } else {
                    play(moby, 0, 1);
                    func_00473A88(moby, 1, -1);
                }
            }
        }
        break;
    case 2:
        if (first_run(moby)) {
            wake(moby);
            func_L01_004D5170(moby, vars);
            if (vars->head != 0) {
                hide_head(vars);
                show(moby);
            } else {
                moby->f74 |= 3;
            }
            play(moby, 1, 5);
        }
        if (moby->f55 & 2) {
            play(moby, 2, 1);
            func_00473A88(moby, 4, -1);
        }
        func_L01_004D5088(moby, vars);
        break;
    case 4:
        if (first_run(moby)) {
            wake(moby);
        }
        func_L01_004D5170(moby, vars);
        if ((moby->f55 & 2) || moby->f6A >= 11) {
            func_L01_004D4B90(moby);
        }
        func_L01_004D5088(moby, vars);
        if (moby->id == 0x2556 && moby->anim == 3) {
            moby->f55 &= 0xEF;
        }
        if (moby->id == 0x1A63) {
            Guber *player = player_of(vars->f310);

            if (player == 0) {
                break;
            }
            if (func_00526DC0(player, 0x1D) != 0) {
                break;
            }
            func_00526F20(player, 0x1D);
        } else if (moby->id == 0x1BBD) {
            void *player;

            guber = func_005112C8(vars->f310);
            if (guber == 0) {
                break;
            }
            if (((guber->f0 & D_00220628) >> D_00220620) != 2) {
                break;
            }
            player = guber->f2B8;
            if (player == 0) {
                player = guber->f2BC;
                if (player == 0) {
                    break;
                }
            }
            if (func_00526DC0(player, 0x20) != 0) {
                break;
            }
            func_00526F20(player, 0x20);
        }
        break;
    case 5:
        func_L01_004D5170(moby, vars);
        func_L01_004D5088(moby, vars);
        if (first_run(moby)) {
            wake(moby);
            play(moby, 3, 2);
        }
        if (moby->id == 0x2556 && moby->anim == 3) {
            moby->f55 &= 0xEF;
        }
        if (moby->f55 & 2) {
            if (moby->id != 0x2556) {
                play(moby, 2, 1);
            }
            moby->state = 4;
            vars->f308 = func_004725D8(-0.15f, 0.05f);
        }
        break;
    case 6:
    case 7:
        if (first_run(moby)) {
            sleep(moby);
            func_004737F0(moby, 0, 0.0f);
            if (stands_up(moby)) {
                func_L01_004D2B78(moby);
            }
        }
        if (!(moby->flags & 1) || (vars->head != 0 && !(vars->head->flags & 1))) {
            hide(moby);
            if (vars->head != 0) {
                hide_head(vars);
            }
        }
        break;
    case 8:
        if (first_run(moby)) {
            sleep(moby);
            if (stands_up(moby)) {
                func_L01_004D2B78(moby);
            }
        }
        if (!(moby->flags & 1) || (vars->head != 0 && !(vars->head->flags & 1))) {
            hide(moby);
            if (vars->head != 0) {
                hide_head(vars);
            }
        }
        break;
    }
    if (vars->link >= 0) {
        if (func_L01_004D2B58(&D_00222D14[vars->link])) {
            s32 color = D_0038F118[0]->f80[D_00222D14[vars->link].vars->f1C];

            if (color >= 0) {
                moby->color = 0x80000000 | (D_003BDBB0[color].blue << 16) | (D_003BDBB0[color].green << 8) | D_003BDBB0[color].red;
            } else {
                moby->color = 0x80FFFFFF;
            }
        } else if (func_L01_004D2B68(&D_00222D14[vars->link])) {
            moby->color = D_00222D14[vars->link].color;
        }
    }
    if (vars->head != 0) {
        vars->head->color = moby->color;
    }
}
