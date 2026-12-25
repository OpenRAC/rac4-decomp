/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct Hero Hero;
typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x1C];
    s32 (*f1C)(Hero *, s32); /* the same team */
    u8 pad20[0x1C];
    s32 (*f3C)(Hero *, s32, s32, s32, s32); /* sets the state */
    u8 pad40[0xC];
    s32 (*f4C)(Hero *); /* the player's index */
} HeroOps;

typedef struct {
    u8 pad0[0x12];
    u8 f12;
    u8 pad13[0x2D1];
    u8 f2E4; /* team */
} MobyVars;

typedef struct {
    u8 pad0[0xC];
    u8 fC; /* animations */
} MobyClass;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20; /* state */
    u8 pad21[3];
    MobyClass *f24;
    Moby *f28; /* next */
    u8 pad2C[0x80];
    MobyVars *fAC;
    u8 padB0[0xC];
    s16 fBC; /* class */
};

typedef struct {
    u8 pad0[0x1A4];
    s32 f1A4; /* buttons pressed */
    u8 pad1A8[0x18];
    s32 f1C0;
} Pad;

/* What the hero holds in one place. */
typedef struct {
    Moby *f0;
    Moby *f4;
    u8 pad8[0x11];
    u8 f19;
    u8 f1A;
    u8 pad1B;
    u8 f1C; /* state */
    u8 f1D;
    u8 pad1E[2];
    s32 f20;
    s32 f24;
    s32 f28; /* item */
    u8 pad2C[0x24];
} Slot;

typedef struct {
    s32 f0[6];  /* the items asked for */
    s32 f18[6]; /* the items to hold */
    s32 f30[6]; /* the items held before */
    s32 f48[6]; /* go back to the item held before */
    s32 f60;    /* the item whose class is being loaded */
    s32 f64;
} Equip;

struct Hero {
    u8 pad0[0x14];
    HeroOps *f14;
    u8 pad18[0x88];
    vu0_q fA0;
    u8 padB0[0x2C0];
    s32 f370;
    u8 pad374[0x44];
    s16 f3B8;
    u8 pad3BA[0x236];
    s32 f5F0;
    s16 f5F4;
    u8 pad5F6[0x127A];
    s32 f1870;
    u8 pad1874[0x1DC];
    u16 f1A50;
    u8 pad1A52[0x3E];
    f32 f1A90;
    u8 pad1A94[0x85C];
    Slot f22F0[4];
    u8 pad2430[0x80];
    s32 f24B0[5]; /* the items chosen */
    u8 pad24C4[0x108];
    s32 f25CC; /* state */
    u8 pad25D0[4];
    s32 f25D4;
    u8 pad25D8[0x82];
    u8 f265A;
    u8 pad265B[9];
    u8 f2664;
    u8 pad2665;
    u8 f2666;
    u8 pad2667[4];
    u8 f266B;
    u8 f266C;
    u8 f266D; /* played at this console */
    u8 pad266E[6];
    Equip f2674;
    u8 pad26DC[8];
    s32 f26E4;
    u8 pad26E8[0x600];
    f32 f2CE8;
    u8 pad2CEC[4];
    vu0_q f2CF0;
    u8 pad2D00[0x120];
    f32 f2E20; /* health */
    u8 pad2E24[0xAF];
    u8 f2ED3;
    u8 pad2ED4[0xC];
    s32 f2EE0;
    u8 pad2EE4[4];
    s32 f2EE8;
    u8 pad2EEC[8];
    s32 f2EF4;
    u8 pad2EF8[8];
    Pad *f2F00;
    u8 pad2F04[0xC];
    s32 f2F10; /* player */
    u8 pad2F14[0xB0];
    u8 f2FC4;
};

typedef struct {
    u8 pad0[0x20];
    s16 f20; /* class */
    u8 pad22[0x1E];
    s16 f40;
} Item;

typedef struct {
    u8 pad0[0xA8];
    u8 fA8[4];
} Options;

typedef struct {
    u8 pad0[0x27];
    u8 f27[4];
} Totals;

extern Options D_00171DB8;
extern Totals D_00171BC0;
extern s32 D_0021DE98;
extern s32 D_0021EE54;
extern s32 D_0021F218;
extern u8 D_00220C4C;
extern Moby *D_00221514;
extern s32 D_00241C00[];

extern void func_0043A0F8(u32, s32);
extern s32 func_0043A320(s32);
extern s32 func_00453D80(u8 *);
extern void func_0046C6B0(s32);
extern s32 func_00472E70(s32, s32);
extern void func_00474148(Moby *, s32, s32, f32);
extern s32 func_004913B8(s32, s32);
extern s32 func_00490330(s32, s32, s32 *, Pad *);
extern void func_00497828(s32, s32);
extern void func_00497998(s32, s32, s32);
extern void func_004979B8(s32, s32);
extern void func_004979D8(s32);
extern void func_00497B40(void);
extern s32 func_004A8978(s32);
extern s32 func_004A8B20(s32);
extern void func_004E29B8(Moby *, s32);
extern Hero *func_00511CD8(void);
extern void func_00515B28(Hero *);
extern s32 func_00516EF8(Hero *, f32, f32, vu0_q *, f32, f32, s32, s32);
extern void func_005179B0(Hero *);
extern Item *func_0054A290(s32, s32);
extern s32 func_0054A308(s32, s32);

static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(a, b);

    way = vu0_mul(way, way);
    way = vu0_sum_xy(way);
    return vu0_read_x(vu0_sqrt(way, saved));
}

static __inline__ f32 distance_to(Hero *hero, Moby *moby) {
    if (hero == 0) {
        hero = func_00511CD8();
    }
    return distance_xy(moby->f10, hero->fA0);
}

static __inline__ s32 *at(s32 *list, s32 slot) {
    return list + slot;
}

/* Takes up the item that the player or the game asks for in one of the hero's places: the wrench and the other fixed
 * items by the buttons and the rules of the match, the item held before, or the one requested. Once its class is
 * loaded the change begins: the old item is put away and the hero's reach is set for the new one. */
void func_00517D00(Hero *hero, s32 slot) {
    s32 old = hero->f24B0[slot];
    s32 changed;
    s32 asked;
    s32 allowed;

    if ((D_0021DE98 == 1 || D_0021DE98 == 0x15) && D_0021F218 < 8 && D_00241C00[0] == 0 && slot == 0 &&
        hero->f22F0[0].f28 == 1) {
        return;
    }
    if (slot == 0 && hero->f2666 != 0 && hero->f22F0[0].f28 != 1) {
        hero->f266B = 1;
        hero->f266C = 0;
    }
    if (hero->f266D != 0 && slot == 0 && hero->f22F0[0].f28 == 1 && hero->f2674.f30[0] == 0) {
        if (func_004A8B20(hero->f14->f4C(hero)) != 0) {
            hero->f24B0[0] = func_004A8B20(hero->f14->f4C(hero));
        }
    }
    if (hero->f2664 != 0 && slot == 0 && (hero->f266B == 0 || hero->f22F0[0].f28 == 1)) {
        hero->f266B = 0;
        return;
    }
    changed = 0;
    allowed = 1;
    if (D_0021EE54 == 1 && func_0054A308(hero->f26E4, 0xD) != 0) {
        if (D_00220C4C != 0) {
            if (func_00490330(0x80, 3, 0, hero->f2F00) != 0 && slot == 0 && hero->f22F0[0].f28 != 0xD) {
                Moby *moby;
                s32 near = 0;

                for (moby = D_00221514; moby != 0; moby = moby->f28) {
                    if (moby->fBC == 0x2075 && (moby->fAC->f2E4 == 0xA || hero->f14->f1C(hero, moby->fAC->f2E4) == 0)) {
                        if (distance_to(hero, moby) <= 8.0f) {
                            near = 1;
                        }
                    }
                }
                if (near != 0) {
                    hero->f2674.f18[slot] = 0xD;
                    if (hero->f266D != 0) {
                        func_00497998(hero->f14->f4C(hero), 0xD, 0);
                    }
                    changed = 1;
                    if (hero->f25CC == 0x91) {
                        hero->f14->f3C(hero, 0, 1, 0, 1);
                    }
                    allowed = 0;
                }
            }
        } else {
            s32 pressed;
            s32 button = 0x20;

            if (D_00171DB8.fA8[hero->f2F10] == 0) {
                button = 2;
            }
            if (hero->f2EE0 != 0 && hero->f3B8 < 8) {
                hero->f3B8 = 8;
            }
            if (hero->f2E20 > 0.0f &&
                (func_00490330(button, 8, &pressed, hero->f2F00) != 0 ||
                 (func_00490330(0x10, 8, &pressed, hero->f2F00) != 0 && hero->f22F0[0].f28 == 0xD)) &&
                slot == 0 && hero->f25CC != 0x14 && hero->f3B8 == 0 &&
                !(hero->f22F0[0].f28 == 5 && (hero->f25CC == 1 || hero->f25CC == 0x1D)) &&
                !(hero->f266D != 0 && func_004A8978(hero->f14->f4C(hero)) != 0)) {
                if (hero->f22F0[0].f28 == 0xD) {
                    if (hero->f266D != 0) {
                        func_004979D8(hero->f14->f4C(hero));
                    }
                    changed = 1;
                    hero->f3B8 += 8;
                } else {
                    if (hero->f22F0[0].f28 != 0 && hero->f22F0[0].f28 != 0xD) {
                        hero->f2674.f30[0] = hero->f22F0[0].f28;
                    }
                    hero->f2674.f18[slot] = 0xD;
                    if (hero->f266D != 0) {
                        func_00497998(hero->f14->f4C(hero), 0xD, 0);
                    }
                    changed = 1;
                    if (hero->f25CC == 0x91) {
                        hero->f14->f3C(hero, 0, 1, 0, 1);
                    }
                    hero->f3B8 += 8;
                }
            }
            if (hero->f22F0[0].f28 == 0xD) {
                if (hero->f22F0[0].f0->fAC->f12 != 0) {
                    vu0_q direction = hero->f2CF0;

                    hero->f5F0 = func_00516EF8(hero, 8.0f, hero->f2CE8, &direction, 90.0f, 90.0f, 0x11, 1);
                    hero->f5F4 = 1;
                }
            } else if ((hero->f2F00->f1C0 & func_004913B8(1, hero->f2F10)) == 0) {
                hero->f5F0 = 0;
                hero->f5F4 = 0;
            }
        }
    }
    if (allowed != 0) {
        if ((func_00490330(0x80, 3, 0, hero->f2F00) != 0 || hero->f266B != 0) && slot == 0 &&
            hero->f22F0[0].f28 != 1 && hero->f266C == 0 && hero->f2ED3 == 0) {
            if (hero->f266B != 0) {
                if (hero->f22F0[0].f28 != 0 && hero->f22F0[0].f28 != 0xD) {
                    hero->f2674.f30[0] = hero->f22F0[0].f28;
                }
            }
            hero->f2674.f18[slot] = 1;
            changed = 1;
            if (hero->f266D != 0 && D_0021EE54 != 1) {
                func_004979D8(hero->f14->f4C(hero));
            }
            func_00497B40();
        }
    }
    if (D_0021EE54 != 1) {
        if (slot == 0 && hero->f25D4 == 0xF) {
            func_00497828(hero->f14->f4C(hero), 1);
            if (hero->f22F0[0].f28 != 2) {
                hero->f2674.f18[0] = 2;
                hero->f2674.f30[0] = hero->f22F0[0].f28;
                changed = 1;
                func_00497998(hero->f14->f4C(hero), 2, 0);
            }
            hero->f2FC4 = 1;
        }
        if (slot == 0 && hero->f25D4 != 0xF && hero->f22F0[0].f28 == 2 && hero->f2EF4 == 0 && hero->f2674.f30[0] != 0 &&
            hero->f266C == 0) {
            hero->f2674.f18[0] = hero->f2674.f30[0];
            changed = 1;
            hero->f2674.f30[0] = 0;
        }
    }
    if (slot == 0 && hero->f266C == 0 && hero->f22F0[0].f28 == 0xE && hero->f2674.f30[0] != 0 && hero->f2674.f18[0] == 0) {
        changed = 1;
        hero->f2674.f18[0] = hero->f2674.f30[0];
        if (hero->f2674.f30[0] == 0xE) {
            hero->f2674.f18[0] = 1;
        }
    }
    hero->f2ED3 = 0;
    if (slot == 0 && hero->f266C == 0 && hero->f22F0[0].f28 == 0xE && hero->f2674.f30[0] != 0 && hero->f2674.f18[0] == 0) {
        changed = 1;
        hero->f2674.f18[0] = hero->f2674.f30[0];
        if (hero->f2674.f30[0] == 0xE) {
            hero->f2674.f18[0] = 1;
        }
    }
    if (slot == 0) {
        if (hero->f266C != 0 && hero->f22F0[0].f28 != 0xE && hero->f2674.f18[0] != 0xE && hero->f25D4 != 0x14) {
            if (hero->f22F0[0].f28 != 0 && hero->f22F0[0].f28 != 0xD) {
                hero->f2674.f30[0] = hero->f22F0[0].f28;
            }
            changed = 1;
            hero->f2674.f18[0] = 0xE;
        }
        if (hero->f266C == 0 && hero->f2FC4 == 0 && hero->f22F0[0].f28 != 0xD &&
            (((hero->f2F00->f1A4 & 0x20) != 0 && hero->f2674.f18[0] != 0xD) || (hero->f2F00->f1A4 & 8) != 0) &&
            hero->f2666 == 0 && !(hero->f25CC == 0x13 && hero->f370 < 8) && hero->f25CC != 0x14) {
            s32 item = hero->f24B0[slot];

            if (hero->f22F0[0].f28 != item && item != 0 && hero->f2EE0 == 0) {
                changed = 1;
                hero->f2674.f18[slot] = item;
                func_00497B40();
            }
        }
    }
    if (*at(hero->f2674.f48, slot) != 0) {
        s32 item;

        *at(hero->f2674.f48, slot) = 0;
        item = *at(hero->f2674.f30, slot);
        if (item != 0 && item != ((Hero *)(slot * 0x50 + (u8 *)hero))->f22F0[0].f28 &&
            (item == 0x14 || item == 1 || func_0054A308(hero->f26E4, item) != 0)) {
            s32 next = *at(hero->f2674.f30, slot);
            s32 asis = next;

            if (next == 0x14) {
                next = 0;
            }
            if (asis != 1) {
                hero->f24B0[slot] = next;
            }
            hero->f2674.f18[slot] = next;
            *at(hero->f2674.f30, slot) = 0;
            if (hero->f266D != 0) {
                func_00497998(hero->f14->f4C(hero), next, 0);
            }
            if (slot == 0) {
                func_0054A290(hero->f2674.f18[0], 0)->f40 = 0x20;
            }
            changed = 1;
        }
    }
    asked = 0;
    if (*at(hero->f2674.f0, slot) != 0 && hero->f2EE0 == 0) {
        if (*at(hero->f2674.f0, slot) != *at(hero->f2674.f18, slot)) {
            s32 item;
            s32 kept;

            /* FAKEMATCH: a dead local. The disc still has the li of this test's 1 but not its branch: flow deletes the
             * dead assignments, jump2 then the branch around nothing, and the labels end cse's block, so the item is
             * read again below. */
            if (slot == 1 && hero->f2674.f30[slot] == 0) {
                kept = *at(hero->f2674.f0, slot);
                if (kept == 0x14) {
                    kept = 0;
                }
            }
            item = *at(hero->f2674.f0, slot);
            if (item == 0x14) {
                *at(hero->f2674.f18, slot) = 0;
                hero->f24B0[slot] = 0;
            } else if (D_0021EE54 != 1 || hero->f25CC != 0x15) {
                *at(hero->f2674.f18, slot) = item;
                if (item != 1) {
                    hero->f24B0[slot] = item;
                }
                if (slot == 0) {
                    func_0054A290(hero->f2674.f18[0], 0)->f40 = 0x20;
                }
            }
            changed = 1;
            asked = 1;
        } else {
            *at(hero->f2674.f0, slot) = 0;
        }
    }
    if (slot == 0 && hero->f2EE8 != 0 &&
        (changed != 0 || (hero->f2674.f0[0] != 0 && hero->f2674.f0[0] != hero->f2674.f18[0])) && hero->f2674.f18[0] != 0xE &&
        hero->f2674.f18[0] != 1) {
        hero->f2674.f18[0] = 0;
        changed = 0;
        hero->f2674.f60 = 0;
        hero->f2674.f0[0] = 0;
    }
    if (((Hero *)(slot * 0x50 + (u8 *)hero))->f22F0[0].f1C == 2) {
        changed = 0;
    }
    if (((Hero *)(slot * 0x50 + (u8 *)hero))->f22F0[0].f1C == 1) {
        if (((Hero *)(slot * 0x50 + (u8 *)hero))->f22F0[0].f19 == 0) {
            ((Hero *)(slot * 0x50 + (u8 *)hero))->f22F0[0].f19 = ((Hero *)(slot * 0x50 + (u8 *)hero))->f22F0[0].f1D;
        }
    }
    if (func_00453D80(&((Hero *)(slot * 0x50 + (u8 *)hero))->f22F0[0].f19) == 0) {
        s32 kept;

        /* FAKEMATCH: a dead local again. The disc still loads f266C here, but the branch on it is gone: flow deletes the
         * dead assignments and jump2 the branch around nothing, behind the last pass that could delete the load. */
        if (hero->f266C != 0 && slot == 0) {
            kept = hero->f2674.f30[slot];
            if (kept == 0x14) {
                kept = 0;
            }
        }
        if (hero->f2674.f18[slot] != 0xD) {
            changed = 0;
        }
    }
    if (slot == 0) {
        if (changed != 0) {
            if (hero->f22F0[0].f0 != 0 && hero->f22F0[0].f0->f20 != 0xFE && hero->f22F0[0].f0->f20 != 0xFD) {
                func_004E29B8(hero->f22F0[0].f0, 1);
            }
            changed = 0;
            hero->f2674.f60 = hero->f2674.f18[slot];
        }
        if (hero->f2674.f60 != 0) {
            s32 kind = func_0054A290(hero->f2674.f60, 0)->f20;

            if (func_0043A320(kind) == 0) {
                func_0043A0F8(kind, hero->f2F10);
            } else {
                changed = 1;
                hero->f2674.f18[slot] = hero->f2674.f60;
                hero->f2674.f60 = 0;
            }
        }
    }
    if (changed != 0) {
        ((Hero *)(slot * 0x50 + (u8 *)hero))->f22F0[0].f20 = 3;
        func_00515B28(hero);
        hero->f1870 = func_00472E70(42, 75);
        if (hero->f265A != 0) {
            func_005179B0(hero);
        }
        if (slot == 0) {
            if (hero->f266D != 0) {
                if (hero->f2674.f18[0] == 0xD && func_004A8B20(hero->f14->f4C(hero)) != 0xD) {
                    hero->f2674.f64 = func_004A8B20(hero->f14->f4C(hero));
                    func_004979B8(hero->f14->f4C(hero), hero->f2674.f18[0]);
                } else if (((Hero *)(slot * 0x50 + (u8 *)hero))->f22F0[0].f28 == 0xD && func_004A8B20(hero->f14->f4C(hero)) == 0xD) {
                    func_004979B8(hero->f14->f4C(hero), hero->f2674.f64);
                }
            }
            if (((Hero *)(slot * 0x50 + (u8 *)hero))->f22F0[0].f28 == 6 && ((Hero *)(slot * 0x50 + (u8 *)hero))->f22F0[0].f0 != 0 && ((Hero *)(slot * 0x50 + (u8 *)hero))->f22F0[0].f0->fBC == 0x2094) {
                s32 *held = (s32 *)((Hero *)(slot * 0x50 + (u8 *)hero))->f22F0[0].f0->fAC;

                if (held != 0 && *held != 0) {
                    func_0046C6B0(*held);
                    *held = 0;
                }
            }
            switch (hero->f2674.f18[slot]) {
            case 5:
                hero->f1A90 = 207.0f;
                break;
            case 4:
                hero->f1A90 = 120.0f;
                break;
            case 2:
                hero->f1A90 = 35.0f;
                break;
            case 3:
                hero->f1A90 = 30.0f;
                break;
            case 1:
            case 14:
                hero->f1A90 = 0.0f;
                break;
            default:
                hero->f1A90 = 20.0f;
                break;
            }
            hero->f1A50 &= ~0x20;
        }
        ((Hero *)(slot * 0x50 + (u8 *)hero))->f22F0[0].f1A = 0;
        *at(hero->f2674.f0, slot) = 0;
        hero->f266B = 0;
        hero->f266C = 0;
        if (((Hero *)(slot * 0x50 + (u8 *)hero))->f22F0[0].f0 != 0 && ((Hero *)(slot * 0x50 + (u8 *)hero))->f22F0[0].f0->f24->fC >= 3) {
            func_00474148(((Hero *)(slot * 0x50 + (u8 *)hero))->f22F0[0].f0, 2, 2, 0.0f);
        }
        if (((Hero *)(slot * 0x50 + (u8 *)hero))->f22F0[0].f4 != 0 && slot != 3 && ((Hero *)(slot * 0x50 + (u8 *)hero))->f22F0[0].f4->f24->fC >= 3) {
            func_00474148(((Hero *)(slot * 0x50 + (u8 *)hero))->f22F0[0].f4, 2, 2, 0.0f);
        }
        ((Hero *)(slot * 0x50 + (u8 *)hero))->f22F0[0].f24 = 3;
    } else if (asked != 0) {
        hero->f2674.f18[slot] = 0;
    }
    if (D_0021EE54 != 1 && slot == 0) {
        if (old != hero->f24B0[0] && hero->f24B0[0] != 0) {
            D_00171BC0.f27[hero->f2F10] = hero->f24B0[0];
        }
    }
}
