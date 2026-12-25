#include "common.h"

typedef struct Item Item;

typedef struct {
    u8 pad0[0x3C];
    void (*f3C)(Item *, s32, s32, s32, s32);
} ItemVt;

typedef struct {
    u8 pad0[0xBC];
    s16 fBC;
} Owner;

struct Item {
    u8 pad0[0x14];
    ItemVt *f14;
    u8 pad18[0x3AA - 0x18];
    s16 f3AA;
    u8 pad3AC[0x1EA4 - 0x3AC];
    u8 *f1EA4;
    u8 pad1EA8[0x25CC - 0x1EA8];
    s32 f25CC;
    u8 pad25D0[0x2EF0 - 0x25D0];
    Owner *f2EF0;
};

typedef struct {
    u8 pad0[0x18];
    s32 f18;
} Slot;

typedef struct {
    u8 pad0[0xB8];
    Owner *fB8;
} Link;

typedef struct {
    u8 pad0[0x68];
    s32 f68;
    Slot *f6C;
    Link *f70;
    u8 pad74[0x78 - 0x74];
    f32 progress;
    u8 pad7C[0xB0 - 0x7C];
    Item *hero;
} Vars;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 pad31[0xAC - 0x31];
    Vars *fAC;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
} Obj;

extern s32 func_0044FE60(Obj *);
extern void func_L01_0043B938(Obj *);
extern void func_L01_0043BB38(Obj *);
extern void func_L01_00591BD8(Obj *, s32, s32);
extern s32 func_L01_005A4648(Obj *);
extern s32 func_L01_005A4680(Obj *);
extern u8 *D_00222794;
extern Item *D_00362C78[];

static inline s32 first_time(Obj *o) {
    if ((o->fBE ^ 1) & 1) {
        o->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Runs a moby that stretches a beam link: it moves a progress value up to 1 and back to 0
   through its states, and holds the hero who is linked to the moby of class 0x23F7. */
void func_L02_0044F2B0(Obj *moby) {
    Vars *vars;

    if (moby->f20 == 0) {
        func_L01_0043B938(moby);
    }
    vars = moby->fAC;
    switch (moby->f20) {
    case 1:
        if (first_time(moby)) {
            func_L01_005A4680(moby);
            moby->f30 = 0;
            vars->f6C->f18 = 1;
        }
        if (func_0044FE60(moby) != 0) {
            func_L01_00591BD8(moby, 2, -1);
            if (vars->f70->fB8 != 0 && vars->f70->fB8->fBC == 0x23F7) {
                Item **hero_slot = D_00362C78;
                Item *hero = *hero_slot;
                s32 i;

                for (i = 0; i < 10; i++) {
                    if (hero != 0 && hero->f2EF0 == vars->f70->fB8) {
                        vars->hero = hero;
                    }
                    hero = *++hero_slot;
                }
            }
        }
        break;
    case 2:
        if (first_time(moby)) {
            func_L01_005A4648(moby);
            vars->f6C->f18 = 1;
        }
        if (vars->hero != 0) {
            vars->hero->f3AA = 2;
        }
        if (func_0044FE60(moby) == 0) {
            func_L01_00591BD8(moby, 4, -1);
        } else {
            vars->progress += 0.03f;
            if (vars->progress >= 1.0f) {
                vars->progress = 1.0f;
                func_L01_00591BD8(moby, 3, -1);
            }
        }
        func_L01_0043BB38(moby);
        break;
    case 3:
        if (first_time(moby)) {
            func_L01_005A4648(moby);
            vars->f6C->f18 = 0;
        }
        if (vars->hero != 0) {
            vars->hero->f3AA = 2;
        }
        if (func_0044FE60(moby) == 0) {
            func_L01_00591BD8(moby, 4, -1);
            if (vars->hero != 0) {
                vars->hero->f1EA4 = D_00222794 + (vars->f68 << 8);
                vars->hero->f14->f3C(vars->hero, 0x23, 1, 0, 1);
            }
        }
        func_L01_0043BB38(moby);
        break;
    case 4:
        if (first_time(moby)) {
            func_L01_005A4648(moby);
            vars->f6C->f18 = 1;
        }
        if (vars->hero != 0) {
            vars->hero->f3AA = 2;
        }
        if (func_0044FE60(moby) != 0) {
            func_L01_00591BD8(moby, 2, -1);
        } else {
            if (vars->hero != 0) {
                if (vars->hero->f25CC == 0x23) {
                    goto done;
                }
                if (vars->hero->f25CC == 0x24) {
                    goto done;
                }
            }
            vars->progress -= 0.03f;
            if (vars->progress <= 0.0f) {
                vars->progress = 0.0f;
                func_L01_00591BD8(moby, 1, -1);
                vars->hero = 0;
            }
        }
    done:
        func_L01_0043BB38(moby);
        break;
    }
}
