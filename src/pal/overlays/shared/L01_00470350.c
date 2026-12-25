/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x10];
    s32 f10;
    u8 pad14[0x24 - 0x14];
    f32 f24;
} Class;

typedef struct Vars Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x23 - 0x21];
    u8 f23;
    Class *class;
    u8 pad28[0x34 - 0x28];
    u16 flags;
    u8 pad36[0x48 - 0x36];
    f32 f48;
    u8 pad4C[0x70 - 0x4C];
    f32 f70;
    u8 pad74[0x98 - 0x74];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
    u8 padBE[0xF0 - 0xBE];
    u8 fF0[0x10];
} Moby;

typedef struct {
    u8 pad0000[0x25CC];
    s32 f25CC;
    u8 pad25D0[0x2F10 - 0x25D0];
    s32 f2F10;
} Hero;

struct Vars {
    vu0_q velocity;
    vu0_q f10;
    vu0_q f20;
    vu0_q f30;
    s32 f40;
    s32 f44;
    s32 f48;
    s16 f4C;
    s8 slot;
    s8 trail;
    s32 f50;
    u8 pad54[0x5C - 0x54];
    s32 f5C;
    u8 pad60[0x64 - 0x60];
    s32 f64;
    u8 pad68[0x70 - 0x68];
    Moby *attached;
    f32 f74[3];
    u8 f80[0x10];
    s16 f90;
    u8 pad92[0x9C - 0x92];
    s16 f9C;
    s16 f9E;
    Hero *hero;
    s32 fA4;
};

typedef struct {
    vu0_q start;
    vu0_q end;
    vu0_q velocity;
    Moby *moby;
    s32 *options;
    s32 mode;
    f32 radius;
    f32 f40;
    f32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 material;
    s32 f58;
    f32 f5C;
} Sweep;

typedef struct {
    s32 owners[64];
    s32 active[64];
} Table;

extern Table D_357D68;
extern f32 D_L01_0022199C;
f32 D_L01_002219B4 = 0.45f;
extern s32 D_L01_002238D0[2];
extern s32 D_L01_002238D8[2];
extern u8 draw_callbacks[4];
extern Moby *func_00414EC0(vu0_q *, s32, s32, f32, f32);
extern void func_00449A28(void *, void (*)(Moby *), Moby *);
extern s32 func_00453CE8(s32 *);
extern s32 func_00453DB8(s32 *);
extern void func_0046C6B0(Moby *);
extern f32 func_0046C940(Moby *);
extern void func_00474260(Moby *, s32, s32, s32, f32);
extern void func_00474368(Moby *, s32, s32);
extern void func_004780F0(Moby *, vu0_q, s32, f32, f32);
extern s32 func_004E2F98(s32, s32, Moby *, s32);
extern void func_004E9380(s32, s32, s32, f32, f32, f32, f32);
extern void func_004EB098(vu0_q *, vu0_q *, f32);
extern s32 func_004EB6F0(Moby *, vu0_q *, Hero *, f32, f32, f32);
extern void func_004EB7E0(s32);
extern void func_004EB800(s32, vu0_q *, vu0_q *, Hero *);
extern void func_L01_0046FF58(Moby *);
extern void func_L01_004700C0(Hero *);
extern void moby_settle_on_ground(Moby *);
extern void func_L01_00470AF0(Moby *);
extern void func_L01_00470B90(Moby *);
extern void func_L01_00470C40(Moby *);
extern void func_L01_00470CA0(Moby *);
extern void func_L01_00470D28(Moby *);
extern void func_L01_00470FC8(Moby *);
extern void func_L01_00471480(Moby *);
extern void func_L01_00471538(Moby *);
extern void func_L01_004718C0(Moby *);
extern void func_L01_00471C98(Moby *);
extern s32 func_L01_0055DC00(Moby *, s16 *, s16 *, void *, void *, s32, s32, s32, s32, s32);
extern void func_L01_00598028(Moby *, f32, f32, f32);
extern s32 func_L01_0063B9D8(Sweep *, s32);
extern s32 func_L01_0063BD68(Moby *, s32);
extern void func_L01_0063BE08(s32);
extern s32 func_L01_00640238(Table *, Moby *);
extern void func_L01_006402B0(Table *, s32);
extern s32 func_L01_00640468(s32);

/* A turret of the hero's: flies and is swept for a hit, unfolds on the ground or bursts on what it hit, then looks for
   targets and shoots until it is destroyed or its time is over. */
void func_L01_00470350(Moby *moby) {
    Vars *vars = moby->vars;
    s32 options[2];
    Sweep sweep;
    vu0_q old;
    Moby *hit;
    s32 result, material;

    if (vars->hero == 0) {
        return;
    }
    func_L01_004700C0(vars->hero);
    if (moby->state >= 2 && moby->state <= 5) {
        func_L01_00598028(moby, 32.0f, -1.0f, 0.0f);
    }
    if (moby->state >= 2) {
        moby_settle_on_ground(moby);
    }
    switch (moby->state) {
    case 0:
        moby->state = 1;
        if (vars->fA4 != 0) {
            moby->f70 = moby->class->f24 * 1.2f;
        }
        vars->f90 = 150;
        moby->f98 = 0;
        /* fall through */
    case 1:
        old = moby->position;
        moby->position = vu0_add_xyz(old, vars->velocity);
        func_004EB800(vars->trail, &vars->velocity, &moby->position, vars->hero);
        func_004EB098(&moby->position, &vars->velocity, D_L01_0022199C * 0.00040000002f);
        options[0] = 0;
        options[1] = 0xC5A;
        sweep.start = old;
        sweep.end = moby->position;
        sweep.velocity = vars->velocity;
        sweep.moby = moby;
        sweep.options = options;
        sweep.mode = 2;
        sweep.radius = 0.13f;
        sweep.f40 = D_L01_002219B4;
        sweep.f44 = 0.5555556f;
        sweep.f48 = 0;
        sweep.f4C = 0;
        sweep.f50 = 1;
        sweep.f58 = 1;
        sweep.f5C = 0.0962f;
        result = func_L01_0063B9D8(&sweep, vars->hero->f2F10);
        moby->position = sweep.end;
        vars->velocity = sweep.velocity;
        if (result != 2) {
            break;
        }
        if (sweep.moby == 0 || (sweep.moby->fBC != 0xCB && sweep.moby->fBC != 0x24F8)) {
            vars->velocity = 0;
            vars->attached = sweep.moby;
            if (vars->attached != 0) {
                vec_unpack(vars->f74, vars->attached->position);
            }
            material = func_L01_00640468(sweep.material);
            if (material == 2) {
                vars->velocity = vu0_set_z(vars->velocity, vu0_const_x(0xBCF5C290));
                moby->state = 7;
                if (sweep.material == 0) {
                    func_004E9380(D_L01_002238D0[0], D_L01_002238D8[0], 1, vec_x(moby->position), vec_y(moby->position), 0.5f, -0.35f);
                    hit = func_00414EC0(&moby->position, 3, 0, 2.0f, 1.025f);
                    if (hit != 0) {
                        hit->f23 = 0x70;
                    }
                }
            } else if (material == 1) {
                moby->state = 8;
            } else {
                vars->slot = func_L01_00640238(&D_357D68, moby);
                if (D_357D68.active[vars->slot] != 0) {
                    moby->state = 2;
                    func_004E2F98(1, 0, moby, 0x24F8);
                    func_00474260(moby, 1, 0, 0, 0.0f);
                } else {
                    moby->state = 6;
                }
            }
            func_004EB7E0(vars->trail);
            moby->f98 = moby->class->f10;
        } else {
            vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3F8CCCCD));
        }
        break;
    case 2:
        if (func_0046C940(moby) >= 6.5f) {
            func_L01_0046FF58(moby);
            func_00474260(moby, 2, 0, 0, 0.0f);
            moby->state = 3;
        }
        break;
    case 3:
        func_L01_00470D28(moby);
        goto attachment;
    case 4:
        func_L01_00470FC8(moby);
        func_L01_00471538(moby);
    attachment:
        func_L01_00471480(moby);
        if (vars->attached != 0) {
            if (vars->attached->state != 0xFE) {
                if (vars->attached->state != 0xFD) {
                    break;
                }
            }
            moby->f98 = 0;
            vars->trail = func_004EB6F0(moby, &moby->position, vars->hero, 1.0f, 1.0f, 1.0f);
            moby->state = 1;
            vars->attached = 0;
        }
        break;
    case 5:
        if (func_0046C940(moby) <= 1.0f) {
            func_00474260(moby, 0, 0, 0, 0.0f);
            moby->f48 = 1.0f;
            moby->state = 6;
        }
        break;
    case 6:
        if (D_357D68.active[vars->slot] != 0) {
            moby->state = 2;
            func_004E2F98(1, 0, moby, 0x24F8);
            func_00474260(moby, 1, 0, 0, 0.0f);
            vars->f48 = func_L01_0063BD68(moby, 0);
        }
        break;
    case 7:
        func_L01_00470AF0(moby);
        func_L01_00470B90(moby);
        break;
    case 8:
        func_004E2F98(3, 0, moby, 0x24F8);
        func_004780F0(moby, moby->position, -1, 0.5f, 13.0f);
        moby->state = 9;
        moby->flags |= 0x41;
        break;
    case 9: {
        s32 none = -1;

        if (vars->f48 != none) {
            func_L01_0063BE08(vars->f48);
        }
        if (vars->slot != none) {
            func_L01_006402B0(&D_357D68, vars->slot);
        }
        func_0046C6B0(moby);
        return;
    }
    case 10:
        if (vars->f9E == 2) {
            func_00474368(moby, 3, -1);
        } else {
            func_L01_0055DC00(moby, &vars->f9C, &vars->f9E, vars->f80, moby->fF0, 2, 3, 37, 0xFF8040, 0x8F1010);
        }
        break;
    case 11:
        break;
    }
    if (moby->state == 3 || moby->state == 4) {
        func_L01_004718C0(moby);
    }
    func_00453DB8(&vars->f5C);
    if (func_00453CE8(&vars->f40) || vars->hero->f25CC == 0x71) {
        if (moby->state != 9) {
            moby->state = 8;
        }
    }
    if (moby->state == 3 || moby->state == 4) {
        func_L01_00470C40(moby);
        if (D_357D68.active[vars->slot] == 0) {
            func_00474260(moby, 1, 0, 0, 9.0f);
            moby->state = 5;
            moby->f48 = -1.0f;
            func_L01_0063BE08(vars->f48);
            vars->f48 = -1;
            vars->f4C = 1;
            vars->f50 = 0;
            vars->f44 = 0;
            vars->f64 = 0;
            vars->f30 = vars->f10;
            vars->f20 = vars->f10;
        }
    }
    if (moby->state < 8 && vars->attached != 0) {
        if (vars->attached->class != 0) {
            func_L01_00470CA0(moby);
        } else {
            vars->attached = 0;
        }
    }
    if (func_00453CE8(&vars->f44) == 0) {
        func_00449A28(draw_callbacks, func_L01_00471C98, moby);
    }
}
