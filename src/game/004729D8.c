/* cflags: @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad000[0x1C0];
    s32 f1C0;
    u8 pad1C4[0x224 - 0x1C4];
    u8 f224;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 padBE[0x100 - 0xBE];
} Moby;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad08[0x44 - 8];
    u8 f44;
    u8 pad45;
    u8 f46;
} Hit;

typedef struct {
    u8 pad000[0x2B0];
    Moby *f2B0;
} Ride;

typedef struct {
    u8 pad0000[0x22F0];
    s32 f22F0;
    u8 pad22F4[0x2318 - 0x22F4];
    s32 f2318;
    u8 pad231C[0x26A4 - 0x231C];
    s32 f26A4;
    u8 pad26A8[0x26E4 - 0x26A8];
    u8 *f26E4;
    u8 pad26E8[0x2ED2 - 0x26E8];
    u8 f2ED2[0x2EF4 - 0x2ED2];
    Ride *f2EF4;
    u8 pad2EF8[0x2F10 - 0x2EF8];
    s32 f2F10;
    u8 pad2F14[0x2FB8 - 0x2F14];
    u8 f2FB8;
} Player;

typedef struct {
    u8 pad00[0x28];
    u8 f28;
} Kind;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 pad0C[0x14 - 0xC];
    f32 f14;
    u8 pad18[0x1E - 0x18];
    u8 f1E;
    u8 pad1F[0x29 - 0x1F];
    u8 f29[4];
} State;

typedef struct {
    s32 f0;
    f32 wown_levels[20];
} Share;

typedef struct {
    void (*f0)(vu0_q *, s32, s32);
    s32 f4;
    s32 (*f8)(void);
} Hook;

extern void func_00432EC0(vu0_q, s32, s32);
extern s32 func_0045CB50(void);
extern void func_0045D950(s32, s32, s32);
extern s32 func_0046B058(Moby *);
extern s32 func_0046B170(Moby *);
extern Hook *func_0046D428(s32, s32, s32);
extern f32 func_004725D8(f32, f32);
extern s32 func_004728B0(s32);
extern s32 func_00472900(s32);
extern s32 func_00472940(void);
extern void func_00473560(Share *, s32);
extern s32 func_00473650(Moby *, s32, s32);
extern void func_00473778(void);
extern Hit *func_00476690(Moby *);
extern void func_00477120(Moby *, void *);
extern s16 func_0047BC10(Moby *);
extern s32 func_0047EE10(Moby *);
extern s32 func_004FBDD0(s32);
extern void func_004FC678(s32);
extern Player *func_00510BE8(s32);
extern s32 func_00527340(Player *, s32);
extern s32 func_005481A8(u8 *, s32, s32);
extern Kind *func_00548D28(s32, s32);
extern void func_00549100(u8 *, s32, s32, u8 *, s32, s32);
extern s32 func_0054A788(u8 *, s32, s32);

extern State D_00171B40;
extern s32 *D_0021DDA4;
extern s32 D_0021DE10;
extern Player *D_0021EDB8;
extern s32 D_0021EDD4;
extern s32 D_0021EDD8;
extern s32 D_0021F198;
extern Moby *D_002213F4;
extern Share D_0026FF38[];
extern Player *D_003367B8[];
extern f32 D_003DAFE0[];
extern f32 D_003DB060[];

/* Pays for a destroyed object: experience for the players' weapons, bolts, the hooks of the pickups and the count of its class. */
void func_004729D8(Moby *moby) {
    Hit *hit;
    s32 fixed;
    s32 points;
    s32 count;
    s32 bolts;
    f32 share;

    if (D_0021EDD4 == 1)
        return;
    func_00477120(moby, 0);
    hit = func_00476690(moby);
    if (func_0047BC10(moby) & 7)
        return;
    fixed = 0;
    if (D_0021DE10 == 1 || D_0021DE10 == 21) {
        if (D_0021F198 != 8 && D_0021F198 != 10 && D_0021F198 != 11 && D_0021F198 != 37)
            fixed = 1;
    }
    points = func_0046B058(moby);
    if (func_0045CB50() && !fixed)
        points = points * D_003DAFE0[(D_0021DE10 - 1) % 20];
    if (hit != 0) {
        s32 weapon = hit->f46;
        Player *player = func_00510BE8(0);

        if (player != 0) {
            s32 slot;

            if (weapon == 200 || weapon == -1)
                slot = player->f2318;
            else
                slot = weapon;
            points += (s32)(func_0054A788(player->f26E4, slot, 6) * 0.5f * points);
        }
    }
    D_00171B40.f8 += points;
    if (func_0045CB50())
        share = points * 1.5f;
    else
        share = points * 0.25f;
    if (D_003367B8[0]->f2FB8 == 0)
        D_00171B40.f14 += share;
    if (hit != 0) {
        if (hit->f44 != 0) {
            s32 index = func_0047EE10(moby);

            if (index != -1)
                func_00473560(&D_0026FF38[index], points);
        } else if (D_0021EDD4 == 0 && D_0021EDD8 == 0) {
            s32 slot = D_0021EDB8->f2318;
            s32 level = D_0021EDB8->f22F0;
            s32 weapon = hit->f46;
            Kind *kind;
            s32 i;

            if ((u32)(weapon - 2) < 18)
                slot = weapon;
            kind = func_00548D28(slot, 0);
            if (kind != 0 && kind->f28 == 0)
                slot = D_0021EDB8->f26A4;
            for (i = 0; i < 4; i++) {
                if (D_00171B40.f29[i] == slot)
                    points = 0;
            }
            kind = func_00548D28(slot, 0);
            if ((u32)(slot - 2) < 18 && kind->f28 != 0 && D_0021EDB8->f2EF4 == 0 &&
                !(weapon == 0xFF && D_003367B8[0]->f2EF4 != 0 && D_003367B8[0]->f2EF4->f2B0 != 0 &&
                  D_003367B8[0]->f2EF4->f2B0->class_id == 0x263E)) {
                s32 raised = 0;
                s32 show;
                s32 later;
                s32 none;

                if (slot != 8) {
                    if (!func_00527340(D_0021EDB8, slot))
                        raised = func_005481A8(D_0021EDB8->f26E4, slot, points);
                } else {
                    raised = func_00472940();
                }
                none = weapon == 0xFF;
                show = raised;
                later = 0;
                if (weapon == 200 || none || D_0021EDB8->f2EF4 != 0) {
                    later = 1;
                    if (show)
                        func_004728B0(slot);
                } else {
                    s32 found = func_00472900(slot);

                    show = (show != 0) | (found != 0);
                }
                if (show && !later)
                    func_00549100(D_0021EDB8->f26E4, slot, level, D_0021EDB8->f2ED2, 0, D_0021EDB8->f2EF4 == 0);
            }
        } else {
            s32 weapon = hit->f46;
            s32 first = 0;
            s32 none = weapon == 0xFF;
            s32 i;

            if (D_0021EDD4 == 0 && D_0021EDD8 == 1) {
                s32 i;

                for (i = 0; i < D_0021DDA4[0]; i++) {
                    s32 slot = func_00510BE8(i)->f2318;
                    Kind *kind = func_00548D28(slot, 0);

                    if (weapon == slot && kind != 0 && kind->f28 != 0 && weapon >= 2 && weapon < 20) {
                        first = i;
                        break;
                    }
                }
            }
            for (i = first; !none && i < D_0021DDA4[0]; i++) {
                Player *player = func_00510BE8(i);
                s32 slot = player->f2318;
                s32 level = player->f22F0;
                Kind *kind;
                s32 own_level = 8;

                if ((u32)(weapon - 2) < 18)
                    slot = weapon;
                kind = func_00548D28(slot, 0);
                if (kind != 0 && kind->f28 == 0)
                    slot = player->f26A4;
                kind = func_00548D28(slot, 0);
                if ((u32)(slot - 2) < 18 && kind != 0 && kind->f28 != 0 && !func_00527340(D_0021EDB8, slot)) {
                    if (slot == own_level && func_00472940())
                        func_00549100(player->f26E4, 8, level, player->f2ED2, player->f2F10, 1);
                    else if (func_005481A8(player->f26E4, slot, points))
                        func_00549100(player->f26E4, slot, level, player->f2ED2, player->f2F10, 1);
                }
            }
        }
    }
    count = 4;
    switch (moby->class_id) {
    case 0x99C:
    case 0x2051:
    case 0x23FF:
    case 0x253B:
    case 0x2695:
    case 0x26E0:
        count = 3;
        break;
    case 0x246D:
    case 0x24D3:
    case 0x2570:
        count = 8;
        break;
    case 0x20A1:
    case 0x24F9:
    case 0x26E1:
        count = 9;
        break;
    case 0x20B5:
    case 0x20BE:
    case 0x24BA:
    case 0x2510:
        count = 12;
        break;
    case 0x205C:
    case 0x20C4:
    case 0x20EC:
        count = 10;
        break;
    }
    bolts = func_0046B170(moby);
    if (!fixed && func_0045CB50()) {
        bolts = bolts * D_003DB060[(D_0021DE10 - 1) % 20];
        func_0045D950(0x297B, 0x2F2, 2);
    }
    if (D_0021EDD4 != 1 && hit != 0) {
        s32 weapon = hit->f46;
        Player *player = func_00510BE8(0);
        s32 luck;

        bolts = bolts * ((D_00171B40.f1E + 1) + func_0054A788(player->f26E4, weapon, 7) * 0.5f);
        luck = func_0054A788(player->f26E4, weapon, 8);
        if (func_004725D8(0.0f, 1.0f) < luck * 0.1f)
            func_00432EC0(moby->position, 3, 0);
    } else {
        bolts = D_00171B40.f1E * bolts + bolts;
    }
    D_00171B40.f4 = func_00473650(moby, bolts + D_00171B40.f4, count);
    if (hit != 0) {
        Hook *hook = func_0046D428(0x2102, 0x11, 0xC);

        if (!(hook != 0 && hook->f8 != 0 && hook->f8())) {
            s32 left = func_004FBDD0(hit->f4);
            s32 i;
            Hook *hook = func_0046D428(0xAE0, 0, 4);

            if (hook != 0 && hook->f0 != 0) {
                for (i = 0; i < left; i++)
                    hook->f0(&moby->position, -1, -1);
            }
        }
    }
    if (moby->class_id == 0x20EC) {
        Moby *other = D_002213F4 + moby->vars->f1C0;

        if (other->vars->f224 != 0)
            func_004FC678(0x2722);
        else
            func_004FC678(0x2039);
    } else if (moby->class_id != 0x213A && moby->class_id != 0x213B) {
        func_004FC678(moby->class_id);
    }
    func_00473778();
}
