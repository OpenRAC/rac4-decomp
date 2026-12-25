#include "common.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad000[0x1A0];
    s32 held;
    s32 pressed;
} Pad;

typedef struct {
    u8 pad0000[0x3BA];
    s16 f3BA;
    u8 pad03BC[0x402 - 0x3BC];
    s16 f402;
    u8 pad0404[0x2318 - 0x404];
    s32 f2318;
    u8 pad231C[0x26E4 - 0x231C];
    u8 *f26E4;
    u8 pad26E8[0x2F00 - 0x26E8];
    Pad *pad;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 f2F10;
} Player;

typedef struct {
    s32 state;
    s32 f4;
    u8 f8;
    u8 pad09[0x20 - 9];
    u8 f20;
    u8 pad21[0x28 - 0x21];
    s32 f28;
    u8 pad2C[0x30 - 0x2C];
    f32 f30;
    u8 pad34[0x68 - 0x34];
    f32 f68;
    u8 pad6C[0x80 - 0x6C];
    s32 f80;
    u8 pad84[4];
    f32 f88;
    s32 f8C;
    u8 pad90[8];
    s32 flags;
    f32 f9C;
    s32 fA0;
    s32 fA4;
    s32 fA8[3];
    u8 fB4;
    u8 padB5[3];
} Panel;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 pad0C[0x1C - 0xC];
} Request;

extern s32 func_00453CE8(s32 *);
extern s32 func_0047FEB0(s32, s32, s32, s32, s32);
extern s32 func_004800B0(s32, s32);
extern void func_00497780(Panel *, s32);
extern s32 func_004977A0(Panel *);
extern s32 func_004977E0(s32);
extern s32 func_00497848(s32);
extern void func_004985F0(s32);
extern s32 func_00498E90(s32, s32);
extern s32 func_00498F30(s32, s32);
extern s32 func_0049B418(f32 *, f32);
extern s32 func_004A2798(s32 *, s32);
extern void func_004A8748(void);
extern s64 func_004A87E0(Player *);
extern s32 func_004A88D0(Player *, s32);
extern void func_004A8E60(s32, s32);
extern void func_004A8FF0(void);
extern void func_004A9118(void);
extern s32 func_004A9450(void);
extern s32 func_004A9948(void);
extern s32 *func_004A99E0(s32);
extern void func_004A9A30(void);
extern void func_004A9B40(void);
extern void func_004A9BF0(void);
extern void func_004A9CE0(void);
extern void func_004A9E60(void);
extern void func_004AA010(void);
extern void func_004AA180(void);
extern void func_004AA228(void);
extern void func_004AA2E0(void);
extern void func_004AA638(void);
extern void func_00502520(s32 *);
extern s32 func_00506000(s32, s32);
extern s32 func_005064A8(s32, f32);
extern s32 func_00506BB8(void);
extern Player *func_00511CC0(s32);
extern void func_005179B0(Player *);
extern s32 func_005492C0(u8 *, s32);
extern s32 func_0054BD48(u8 *, s32);

extern s32 control_layout[];
extern u8 D_00171E74[];
extern s32 recent_weapons[][3];
extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 D_00221750;
extern u8 D_00221754;
extern Panel D_00308208[];
extern Request D_003D7DC8[];

/* Asks for what the player gets while he holds the button. */
static __inline__ void ask(Player *player) {
    if (player->pad->held & 0x10) {
        if (D_003D7DC8[player->f2F10].f0 == 0x12 || D_003D7DC8[player->f2F10].f0 == 0) {
            D_003D7DC8[player->f2F10].f0 = 0x12;
            D_003D7DC8[player->f2F10].f8 = 2;
        }
    }
}

/* Puts the player's weapon away while he holds the button. */
static __inline__ void put_away(Player *player) {
    if (player->pad->held & 0x10) {
        player->f3BA = 3;
        func_005179B0(player);
    }
}

/* Marks parts of a panel to be drawn anew. */
static __inline__ void mark(s32 index, s32 flags) {
    D_00308208[index].flags |= flags;
}

/* Closes the panel's list. */
static __inline__ void close(Panel *panel, s32 index) {
    func_004985F0(0x19);
    panel->f80 = 4;
    panel->fA0 = 0;
    mark(index, 8);
    func_00497780(panel, 8);
}

/* Runs the weapon panel of the player on the screen: opens, turns and closes its list and draws the parts that changed. */
void func_004A7848(s32 *moby) {
    s32 index = func_00506BB8();
    Panel *panel = &D_00308208[index];
    Player *player = func_00511CC0(index);
    s32 i;

    switch (panel->state) {
    case 0:
        if (!(u8)func_0049B418(&panel->f30, 1.0f))
            func_00497780(panel, 2);
        func_004A9118();
        break;
    case 1:
        if (!(u8)func_0049B418(&panel->f30, 0.0f))
            func_00502520(moby);
        func_004A9118();
        break;
    case 2: {
            s32 use;

            if (func_004977A0(panel)) {
                panel->f80 = 4;
                panel->fA0 = 0;
                panel->f20 = 0;
                mark(index, 9);
            }
            if (func_004A87E0(player)) {
                use = 0;
                if (func_004A88D0(player, 1)) {
                    use = 1;
                } else if (func_004A88D0(player, 0)) {
                    use = 1;
                    panel->f20 = use;
                }
                if (use) {
                    if (panel->f28 != 0) {
                        panel->f28 = 0;
                        func_00498F30(index, *func_004A99E0(index));
                        panel->f20 = 0;
                    } else {
                        ask(player);
                        mark(index, 0x20);
                        func_00497780(panel, 3);
                    }
                }
            }
            break;
        }
    case 3:
        ask(player);
        if (func_004977A0(panel))
            panel->f4 = 8;
        if (!func_004A87E0(player)) {
            func_00497780(panel, 2);
        } else if (!func_004A88D0(player, 0)) {
            if (panel->f20 == 0) {
                if (player->f2318 != 1) {
                    func_004A8E60(func_004A9948(), 1);
                    if (is_online_game == 0 && D_0021EE58 == 1 && !func_00498E90(index, recent_weapons[index][0]))
                        func_004A8E60(func_004A9948(), 1);
                }
                if (!(is_online_game == 0 && D_0021EE58 == 1) || func_00498E90(index, recent_weapons[index][0])) {
                    if (func_00498F30(index, recent_weapons[index][0]))
                        func_004985F0(14);
                }
            }
            func_00497780(panel, 2);
        } else if (func_00453CE8(&panel->f4)) {
            func_004985F0(0x17);
            if (is_online_game == 0 && D_0021EE58 == 0 && D_00171E74[0] != 0)
                func_0047FEB0(4, 1, 13, 0, 0);
            mark(index, 0x24);
            panel->f8C = 0;
            func_00497780(panel, 4);
        }
        break;
    case 4:
        ask(player);
        panel->fB4 = 1;
        player->f402 = 2;
        if (!func_004A87E0(player)) {
            close(panel, index);
        } else if (!func_004A88D0(player, 0)) {
            s32 weapon = func_004A9450();

            if (player->f2318 != weapon) {
                func_00498F30(index, weapon);
                mark(index, 1);
            }
            close(panel, index);
        } else {
            if (panel->f88 == 0.0f)
                mark(index, 4);
            panel->f88 += 0.24000001f;
            if (panel->f88 >= 1.0f) {
                panel->f88 = 1.0f;
                mark(index, 8);
                func_00497780(panel, 5);
            }
        }
        mark(index, 0x30);
        break;
    case 5:
        ask(player);
        player->f402 = 2;
        if (!func_004A87E0(player)) {
            close(panel, index);
        } else if (!func_004A88D0(player, 0)) {
            s32 weapon = func_004A9450();

            if (player->f2318 != weapon) {
                func_00498F30(index, weapon);
                mark(index, 1);
            }
            close(panel, index);
        } else if (control_layout[player->f2F10] == 0 ? player->pad->pressed & 8 : player->pad->pressed & 0x80) {
            func_004985F0(0x15);
            panel->f80 = 4;
            panel->fA0 = 0;
            panel->f8C = (panel->f8C + 1) % 2;
            func_00497780(panel, 6);
        } else {
            put_away(player);
            if (func_004977E0(index) == 4 && func_004A9450()) {
                (D_00308208 + index)->f68 = 5.0f;
                func_00506000(func_004A2798(&D_00221750, 0x2F), 1);
                func_005064A8(func_004A2798(&D_00221750, 0x2F), 1.0f);
            }
            mark(index, 0x20);
        }
        break;
    case 6:
        ask(player);
        put_away(player);
        if (func_004977A0(panel))
            panel->f4 = 2;
        func_00453CE8(&panel->f4);
        if (panel->f4 <= 0) {
            mark(index, 0x24);
            func_00497780(panel, 7);
        }
        break;
    case 7:
        ask(player);
        put_away(player);
        if (func_004977A0(panel))
            panel->f4 = 2;
        func_00453CE8(&panel->f4);
        if (panel->f4 <= 0) {
            mark(index, 9);
            func_00497780(panel, 5);
        }
        break;
    case 8:
        ask(player);
        panel->fB4 = 0;
        if (func_004A87E0(player) && func_004A88D0(player, 0)) {
            func_004985F0(0x17);
            func_00497780(panel, 4);
        } else {
            if (panel->f88 == 1.0f)
                mark(index, 8);
            panel->f88 -= 0.24000001f;
            if (panel->f88 <= 0.0f) {
                s32 shut = 1;

                if (is_online_game == 0 && D_0021EE58 == 0 && D_00171E74[0] != 0) {
                    if (func_004800B0(0, 0))
                        shut = 0;
                }
                mark(index, 4);
                panel->f88 = 0.0f;
                if (shut)
                    func_00497780(panel, 2);
            }
        }
        mark(index, 0x10);
        break;
    }
    mark(index, 0x240);
    if (func_004977E0(index) == 4 && panel->f68 > 0.0f)
        mark(index, 2);
    if (panel->f9C != func_00497848(index))
        mark(index, 0x80);
    for (i = 0; i < 3; i++) {
        s32 weapon = recent_weapons[index][i];
        s32 kind;

        if (i == 0)
            weapon = func_004A9450();
        kind = func_005492C0(player->f26E4, weapon);
        if (panel->fA8[i] != kind) {
            panel->fA8[i] = kind;
            mark(index, 9);
        }
    }
    if (is_online_game == 1) {
        s32 ammo = func_0054BD48(player->f26E4, player->f2318);

        if (panel->fA4 != ammo) {
            panel->fA4 = ammo;
            mark(index, 8);
        }
        if (D_00221754 != 0) {
            D_00221754 = 0;
            mark(index, 8);
        }
    }
    if (D_00308208[index].flags & 0x10)
        func_004AA638();
    if (D_00308208[index].flags & 0x20)
        func_004AA2E0();
    if (D_00308208[index].flags & 1)
        func_004A9A30();
    if (D_00308208[index].flags & 2)
        func_004A9B40();
    if (D_00308208[index].flags & 0x40)
        func_004A9BF0();
    if (D_00308208[index].flags & 0x200)
        func_004A9CE0();
    if (D_00308208[index].flags & 4)
        func_004A9E60();
    if (D_00308208[index].flags & 8)
        func_004AA010();
    if (D_00308208[index].flags & 0x80)
        func_004AA180();
    if (D_00308208[index].flags & 0x100)
        func_004AA228();
    func_004A8748();
    func_004A8FF0();
    D_00308208[index].flags = 0;
}
