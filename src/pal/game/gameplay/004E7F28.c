#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 kind;
    s32 x4;
    s32 x8;
} Msg;

typedef struct {
    s32 x0;
    u8 pad4[0xE];
    u16 x12;
    u8 pad14[4];
    s32 x18;
    u16 x1C;
    u8 pad1E[0x16];
    u16 x34;
} Bank;

typedef struct {
    u8 pad0[0x26E4];
    void *x26E4;
} Player;

extern Bank D_00171BC0;
extern Player *D_0021EE38;

extern s32 func_004E7EC8(Msg *);
extern Player *func_00511CC0(s32);
extern s32 func_00549398(void *, s32);
extern s32 func_0054A308(void *, s32);
extern s32 weapon_is_ammoless(s32);
extern s32 func_00549368(void *, s32);
extern void weapon_add_ammo(void *, s32, s32);
extern void weapon_give(void *, s32, s32, s32, s32);
extern void func_00523A60(Player *, s32);
extern void func_00548F88(s32, s32, s32);
extern void func_0047DCA0(s32);
extern void weapon_level_up(void *, s32, s32, s32, s32, s32);
extern void func_0054B288(void *, s32, s32, s32);
extern void omega_mod_unlock(void *, s32, s32, s32);
extern void func_0054B470(void *, s32, s32, s32);
extern void func_0054A998(void *, s32);
extern void func_0047DCE0(s32, s32);
extern void func_0047DD80(s32, s32);
extern void func_00462648(s32);
extern void func_00462688(s32);
extern s32 func_00469B80(s32, s32);

static inline void add_x1C(s32 v) {
    D_00171BC0.x1C += v;
}

/* Buys a vendor entry of type, item and price: takes the price, then by type refills ammo,
   grants a weapon or upgrade, unlocks a gadget or selects an unlocked extra. Returns 0 when it
   cannot be bought. */
s32 func_004E7F28(Msg *msg, s32 who, s32 mode) {
    Player *pl;
    void *inv;

    if (func_004E7EC8(msg) == 0) {
        return 0;
    }
    if (msg->kind == 0xC) {
        add_x1C(msg->x8);
    } else {
        D_00171BC0.x0 -= msg->x8;
    }
    pl = D_0021EE38;
    if (who >= 0) {
        pl = func_00511CC0(who);
    }
    inv = D_0021EE38->x26E4;
    if (pl != NULL) {
        inv = pl->x26E4;
    }
    switch (msg->kind) {
    case 1:
        if (msg->x4 < 0) {
            s32 i;
            s32 n;

            for (i = 0; i < 20; i++) {
                n = func_00549398(inv, i);
                if (func_0054A308(inv, i) != 0 && weapon_is_ammoless(i) == 0) {
                    if (func_00549368(inv, i) < n) {
                        weapon_add_ammo(inv, i, n - func_00549368(inv, i));
                    }
                }
            }
        } else {
            s32 n;

            n = func_00549398(inv, msg->x4);
            weapon_add_ammo(inv, msg->x4, n - func_00549368(inv, msg->x4));
        }
        break;
    case 2:
        weapon_give(inv, msg->x4, 0, 1, 1);
        if (pl != NULL) {
            func_00523A60(pl, msg->x4);
            func_00548F88(who, msg->x4, -1);
        }
        if (msg->x4 == 0x10) {
            func_0047DCA0(8);
        }
        break;
    case 3:
        weapon_level_up(inv, msg->x4, 0, 0, 0, 0);
        if (pl != NULL) {
            func_00523A60(pl, msg->x4);
        }
        break;
    case 4:
        func_0054B288(inv, msg->x4, -1, 0);
        break;
    case 5:
        omega_mod_unlock(inv, msg->x4, -1, 0);
        break;
    case 6:
        func_0054B470(inv, msg->x4, -1, 0);
        break;
    case 7:
        func_0054A998(inv, 1);
        break;
    case 8:
    case 9:
        func_0047DCA0(msg->x4);
        if (msg->x4 == 8 && inv != NULL) {
            weapon_give(inv, 0x10, 0, 1, 0);
        }
        break;
    case 10:
        func_0047DCE0(msg->x4, 3);
        break;
    case 11:
        func_0047DD80(msg->x4, 3);
        break;
    case 12:
        D_00171BC0.x18 |= 1 << msg->x4;
        if (mode == 0) {
            D_00171BC0.x12 = msg->x4;
            func_00462648(msg->x4);
        } else if (mode == 1) {
            D_00171BC0.x34 = msg->x4;
            func_00462688(msg->x4);
        }
        break;
    }
    func_00469B80(0, -1);
    return 1;
}
