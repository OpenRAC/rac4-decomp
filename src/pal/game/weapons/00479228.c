#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Object Object;

typedef struct {
    u8 pad0[0xA];
    s16 fA;
    u8 padC[0x68 - 0xC];
    s32 f68;
    u8 pad6C[0x98 - 0x6C];
    s32 f98;
} Type3;

typedef struct Type1 {
    u8 pad0[0xAC];
    Type3 *fAC;
    u8 padB0[0xB8 - 0xB0];
    struct Type1 *fB8;
    s16 fBC;
} Type1;

typedef struct {
    u8 pad0[0x2318];
    s32 f2318;
    u8 pad231C[0x26E4 - 0x231C];
    u8 *f26E4;
} Type2;

extern Type2 *hero_list[];

extern s32 func_00472818(Object *p);
extern s32 omega_mod_allows_weapon(s32 id, s32 record);
extern s16 func_0054BD48(u8 *a0, s32 a1);

/* Returns a weapon or gadget slot number for a moby, following its chain of parent mobys for
   some cases: 0xC8 is a special value and 0xFF means none. */
s32 func_00479228(Type1 *moby, s32 player) {
    Type2 *hero;
    Type1 *root;
    Type1 *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8;
    s16 object_class;
    s32 slot;

    if (moby == 0) {
        return 0xFF;
    }
    hero = hero_list[player];
    if (moby->fBC == 0x1C9E) {
        return 0xC8;
    }
    p1 = moby->fB8;
    if (p1 != 0) {
        p2 = p1->fB8;
        if (p2 != 0) {
            p3 = p2->fB8;
            if (p3 != 0) {
                p4 = p3->fB8;
                if (p4 != 0) {
                    p5 = p4->fB8;
                    if (p5 != 0) {
                        p6 = p5->fB8;
                        if (p6 != 0) {
                            p7 = p6->fB8;
                            if (p7 != 0) {
                                p8 = p7->fB8;
                                root = p8 != 0 ? p8 : p7;
                            } else {
                                root = p6;
                            }
                        } else {
                            root = p5;
                        }
                    } else {
                        root = p4;
                    }
                } else {
                    root = p3;
                }
            } else {
                root = p2;
            }
        } else {
            root = p1;
        }
    } else {
        root = moby;
    }
    if (root->fBC == 0x268B) {
        return hero->f2318;
    }
    object_class = moby->fBC;
    switch (object_class) {
    case 0x23F7:
        return hero->f2318;
    case 0x2106:
    case 0x210B:
        return 0xF;
    case 0x1094:
    case 0x1095:
        return 2;
    case 0x1087:
    case 0x262B:
        return 3;
    case 0x1096:
    case 0x1097:
        return 5;
    case 0x1099:
    case 0x2094:
        return 6;
    case 0x108E:
    case 0x108F:
        return 7;
    case 0x108C:
    case 0x1864:
        return 4;
    case 0x10A5:
    case 0x10A9:
        return 8;
    case 0x24F2:
    case 0x24F8:
        return 9;
    case 0x2613:
    case 0x26EA:
        return 0xA;
    case 0x1B35:
        if (func_00472818((Object *)moby->fB8) == 0 && moby->fB8->fBC == 0x24F8) {
            return 9;
        }
        return 0xC8;
    case 0x1897:
        if (moby->fAC != 0) {
            return moby->fAC->fA;
        }
    case 0x20AB:
    case 0x20E3:
        slot = -1;
        if (moby->fBC == 0x20E3 && moby->fAC != 0) {
            slot = moby->fAC->f68;
        }
        if (moby->fBC == 0x20AB && moby->fAC != 0) {
            slot = moby->fAC->f98;
        }
        if (slot >= 2 && slot < 0x14) {
            if (omega_mod_allows_weapon(slot, 1) != 0) {
                return slot;
            }
        }
        for (slot = 2; slot < 0x14; slot++) {
            if (func_0054BD48(hero->f26E4, slot) == 1) {
                return slot;
            }
        }
        break;
    }
    return 0xFF;
}
