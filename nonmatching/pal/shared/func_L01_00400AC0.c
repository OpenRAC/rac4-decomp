/* cflags: @divpad -mvu0-use-vf0-vf5 */
/* PAL near miss. SIZE ours 1856 / disc 1848.
 * Check: python3 tools/check_func.py --version pal func_L01_00400AC0 nonmatching/pal/shared/func_L01_00400AC0.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x13];
    u16 flags;
    u8 pad36[0x31];
    u8 f67;
    u8 pad68[0x30];
    s32 f98;
    u8 pad9C[0x10];
    struct Vars *vars;
    u8 padB0[0xC];
    s16 classId;
    u8 padBE[2];
    vu0_q basis[3];
} Moby;

typedef struct Vars {
    u8 pad00[0x130];
    Moby *above;
    Moby *below;
    u8 pad138[4];
    s32 flags;
    u8 pad140[0x1E];
    u8 f15E;
    u8 pad15F[0x31];
    Moby *platform;
} Vars;

typedef struct {
    u8 pad00[0xE];
    u8 palette;
} Texture;

typedef struct {
    u8 pad00[2];
    u8 palette;
} Particle;

typedef struct {
    u8 pad00[0x20];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 f48;
} Shake;

typedef struct {
    u8 pad00[0x40A];
    s16 f40A;
    u8 pad40C[0x2BA4];
    f32 f2FB0;
} Player;

typedef struct {
    u8 pad00[0xC];
    void (*broken)(Moby *);
} Hook;

typedef s32 Color;

typedef struct {
    s32 v;
} Counter;

extern Texture *D_00298A58[];
extern Player *D_003367B8[];
extern Shake D_00230380;
extern vu0_q D_L00_0022CAC0;
extern s32 D_L00_00222390[2];
extern s32 D_002202CC;
extern s32 D_0021DE40;
extern Counter D_0021EE54;
extern s32 D_0021EE58;
extern s32 D_L01_00222E10;
extern s32 D_L01_00223C20;
extern s32 D_L01_00223C24;
Counter D_L01_00220FB8 = { 0 };
Counter D_L01_00220FBC = { 0 };

extern s32 func_0041B550(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern Hook *func_0046DD08(s32, s32, s32);
extern s32 func_00478000(Moby *);
extern void func_00478E90(Moby *, Moby *, vu0_q *, vu0_q *);
extern void func_0047BC58(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern s32 func_004E2F98(s32, s32, Moby *, s32);
extern void func_L01_00401A30(Moby *, vu0_q, vu0_q, f32, s32, s32);
extern void func_L01_00598DF8(s32 *, s32, s32);
extern Particle *func_L01_005C6B78(vu0_q *, s32, s32, f32, f32, f32, f32, f32);

static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Breaks a crate: plays its sound, takes it out of its stack, throws dust and pieces, hides it, and lets it explode or start its bonus. */
void func_L01_00400AC0(Moby *crate, s32 explode) {
    Vars *vars = crate->vars;
    vu0_q center;
    vu0_q offset;
    vu0_q toCamera;
    vu0_q eye;
    vu0_q lift;
    Moby *stacked;
    Particle *particle;
    s32 elapsed;
    s32 level;
    s32 i;
    vu0_q *where;
    f32 color;

    if (abs_asm(D_0021DE40 - D_L01_00223C20) >= 2) {
        if (crate->classId == 0x1FF) {
            func_004E2F98(1, 0, crate, 0x1FF);
        } else {
            func_004E2EF0(0, 0, crate);
        }
        D_L01_00223C20 = D_0021DE40;
    }
    if (abs_asm(D_0021DE40 - D_L01_00223C24) >= 2) {
        D_L01_00223C24 = D_0021DE40;
    }
    if (vars->above != 0) {
        vars->above->vars->below = vars->below;
        vars->above->vars->flags |= 0x24;
    }
    if (vars->below != 0) {
        func_00478000(vars->below->vars->above);
        vars->below->vars->above = vars->above;
        vars->below->vars->flags |= 0x24;
    }
    stacked = crate;
    where = &center;
    lift = vu0_lit_x(0.3f);
    do {
        Vars *v = stacked->vars;

        v->flags |= 0x20;
        stacked = v->above;
    } while (stacked != 0);
    center = crate->position;
    center = vu0_add_z(center, lift);
    color = 4.01568604f;
    particle = func_L01_005C6B78(where, 1, *(s32 *)&color, 0.3f, 1.01f, 1.075f, 0.05f, 50000.0f);
    if (particle != 0) {
        particle->palette = D_00298A58[0x61]->palette;
    }
    for (i = 0; i < 5; i++) {
        Particle *next;

        color = 4.01568604f;
        next = func_L01_005C6B78(where, 1, *(s32 *)&color, 0.3f, 1.01f, 1.07f, 0.05f, 50000.0f);

        if (next != 0) {
            next->palette = D_00298A58[0x61]->palette;
        }
    }
    elapsed = abs_asm(D_0021DE40 - D_L01_00220FBC.v);
    if (elapsed > 200) {
        D_L01_00220FBC.v = D_0021DE40;
        D_L01_00220FB8.v = 0;
    } else if (D_0021DE40 != D_L01_00220FBC.v) {
        func_L01_00598DF8(&D_L01_00220FB8.v, 0, elapsed >> 2);
        D_L01_00220FBC.v = D_0021DE40;
    }
    if (D_L01_00222E10 >= 0xFB && D_L01_00220FB8.v < 5) {
        level = 4;
    } else if (D_L01_00222E10 >= 0xC9 && D_L01_00220FB8.v < 10) {
        level = 3;
    } else if (D_L01_00222E10 >= 0x97 && D_L01_00220FB8.v < 15) {
        level = 2;
    } else {
        level = 0;
        if (D_L01_00222E10 >= 0x65) {
            level = D_L01_00220FB8.v < 20;
        }
    }
    if (level != 0) {
        s32 pieces;
        vu0_q *push;

        D_L01_00220FB8.v = D_L01_00220FB8.v + level;
        pieces = 0;
        switch (crate->classId) {
        case 0x1F4:
        case 0x1FF:
            switch (level) {
            case 1:
                pieces = 1;
                break;
            case 2:
                pieces = 5;
                break;
            case 3:
            default:
                pieces = 0x25;
                break;
            }
            break;
        case 0x1F5:
        case 0x200:
            pieces = (1 << (level - 1)) - 1;
            if (pieces >= 0x10) {
                pieces = 15;
            }
            break;
        }
        if (pieces != 0) {
            push = &offset;
            *push = 0;
            if (vars->platform != 0 && D_002202CC == 0) {
                func_00478E90(crate, vars->platform, &crate->position, push);
            }
            func_0047BC58(crate, pieces, offset, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
        }
    }
    crate->state = 3;
    crate->f67 = 0xC;
    crate->flags |= 1;
    crate->f98 = 0;
    if (explode != 0) {
        vars->f15E = 1;
        func_0041B550(vu0_add_xyz(vu0_resize_copy(*(&crate->basis[2]), 0.5f), crate->position), 0, 10, 10, 10, 10, 15, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                      0, 0, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                      0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)&D_L00_00222390);
    }
    if (crate->classId == 0x1F8) {
        toCamera = unit_of(vu0_sub_xyz(D_L00_0022CAC0, eye));
        func_L01_00401A30(crate, crate->position, toCamera, 5.0f, 1, 1);
        D_00230380.f40 = 0.2f;
        D_00230380.f48 = 75;
        D_00230380.f20 = 0.3f;
        D_00230380.f28 = 50;
        D_00230380.f2C = 0;
        D_003367B8[0]->f40A = 1500;
        D_003367B8[0]->f2FB0 = 4.0f;
        if (D_0021EE54.v == 0 && D_0021EE58 == 1) {
            D_003367B8[1]->f40A = 1500;
            D_003367B8[1]->f2FB0 = 4.0f;
        }
    }
    if (D_0021EE54.v == 0) {
        Hook *hook = func_0046DD08(0x2682, 0, 0x28);

        if (hook != 0 && hook->broken != 0) {
            hook->broken(crate);
        }
    }
}
