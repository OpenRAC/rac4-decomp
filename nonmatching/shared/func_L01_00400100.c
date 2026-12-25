/* Not matching yet: BYTES 162/1848 (61 words differ) (tools/try_func.py func_L01_00400100 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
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

extern Texture *D_00298958[];
extern Player *D_003660F8[];
extern Shake D_00230280;
extern vu0_q D_002301C0;
extern s32 D_00222B50[2];
extern s32 D_002202CC;
extern s32 D_0021DDB8;
extern s32 D_0021E824;
extern s32 D_0021E828;
extern s32 D_00222D10;
extern s32 D_00223B20;
extern s32 D_00223B24;
s32 D_00220F08 = 0;
s32 D_00220F0C = 0;
s32 D_00220F1C = 0;

extern s32 func_0041B500(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern Hook *func_0046D428(s32, s32, s32);
extern s32 func_004776D8(Moby *);
extern void func_00478568(Moby *, Moby *, vu0_q *, vu0_q *);
extern void func_0047B320(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern s32 func_004E1F90(s32, s32, Moby *);
extern s32 func_004E2038(s32, s32, Moby *, s32);
extern void func_L01_00401070(Moby *, vu0_q, vu0_q, f32, s32, s32);
extern void func_L01_00594B18(s32 *, s32, s32);
extern Particle *func_L01_005C2388(vu0_q *, s32, s32, f32, f32, f32, f32, f32);

static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Breaks a crate: plays its sound, takes it out of its stack, throws dust and pieces, hides it, and lets it explode or start its bonus. */
void func_L01_00400100(Moby *crate, s32 explode) {
    Vars *vars = crate->vars;
    vu0_q center;
    vu0_q offset;
    vu0_q toCamera;
    vu0_q eye;
    vu0_q lift;
    Moby *stacked;
    Particle *particle;
    s32 elapsed;
    s32 color;
    s32 level;
    s32 i;

    if (abs_asm(D_0021DDB8 - D_00223B20) >= 2) {
        if (crate->classId == 0x1FF) {
            func_004E2038(1, 0, crate, 0x1FF);
        } else {
            func_004E1F90(0, 0, crate);
        }
        D_00223B20 = D_0021DDB8;
    }
    if (abs_asm(D_0021DDB8 - D_00223B24) >= 2) {
        D_00223B24 = D_0021DDB8;
    }
    if (vars->above != 0) {
        vars->above->vars->below = vars->below;
        vars->above->vars->flags |= 0x24;
    }
    if (vars->below != 0) {
        func_004776D8(vars->below->vars->above);
        vars->below->vars->above = vars->above;
        vars->below->vars->flags |= 0x24;
    }
    stacked = crate;
    color = D_00220F1C;
    lift = vu0_lit_x(0.3f);
    do {
        Vars *v = stacked->vars;

        v->flags |= 0x20;
        stacked = v->above;
    } while (stacked != 0);
    center = crate->position;
    center = vu0_add_z(center, lift);
    particle = func_L01_005C2388(&center, 1, color, 0.3f, 1.01f, 1.075f, 0.05f, 50000.0f);
    if (particle != 0) {
        particle->palette = D_00298958[0x61]->palette;
    }
    for (i = 0; i < 5; i++) {
        Particle *next = func_L01_005C2388(&center, 1, color, 0.3f, 1.01f, 1.07f, 0.05f, 50000.0f);

        if (next != 0) {
            next->palette = D_00298958[0x61]->palette;
        }
    }
    elapsed = abs_asm(D_0021DDB8 - D_00220F0C);
    if (elapsed > 240) {
        D_00220F0C = D_0021DDB8;
        D_00220F08 = 0;
    } else if (D_0021DDB8 != D_00220F0C) {
        func_L01_00594B18(&D_00220F08, 0, elapsed >> 2);
        D_00220F0C = D_0021DDB8;
    }
    if (D_00222D10 >= 0xFB && D_00220F08 < 5) {
        level = 4;
    } else if (D_00222D10 >= 0xC9 && D_00220F08 < 10) {
        level = 3;
    } else if (D_00222D10 >= 0x97 && D_00220F08 < 15) {
        level = 2;
    } else {
        level = 0;
        if (D_00222D10 >= 0x65) {
            level = D_00220F08 < 20;
        }
    }
    if (level != 0) {
        s32 pieces;

        D_00220F08 = D_00220F08 + level;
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
            offset = 0;
            if (vars->platform != 0 && D_002202CC == 0) {
                func_00478568(crate, vars->platform, &crate->position, &offset);
            }
            func_0047B320(crate, pieces, offset, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
        }
    }
    crate->state = 3;
    crate->f67 = 0xF;
    crate->flags |= 1;
    crate->f98 = 0;
    if (explode != 0) {
        vars->f15E = 1;
        func_0041B500(vu0_add_xyz(vu0_resize_copy(*(&crate->basis[2]), 0.5f), crate->position), 0, 10, 10, 10, 10, 15, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                      0, 0, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                      0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)&D_00222B50);
    }
    if (crate->classId == 0x1F8) {
        toCamera = unit_of(vu0_sub_xyz(D_002301C0, eye));
        func_L01_00401070(crate, crate->position, toCamera, 5.0f, 1, 1);
        D_00230280.f40 = 0.2f;
        D_00230280.f48 = 90;
        D_00230280.f28 = 60;
        D_00230280.f20 = 0.3f;
        D_00230280.f2C = 0;
        D_003660F8[0]->f40A = 1800;
        D_003660F8[0]->f2FB0 = 4.0f;
        if (D_0021E824 == 0 && D_0021E828 == 1) {
            D_003660F8[1]->f40A = 1800;
            D_003660F8[1]->f2FB0 = 4.0f;
        }
    }
    if (D_0021E824 == 0) {
        Hook *hook = func_0046D428(0x2682, 0, 0x28);

        if (hook != 0 && hook->broken != 0) {
            hook->broken(crate);
        }
    }
}
