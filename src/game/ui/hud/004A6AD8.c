#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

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

extern s32 timer_tick(s32 *);
extern s32 func_0047F568(s32, s32, s32, s32, s32);
extern s32 func_0047F768(s32, s32);
extern void func_00496B28(Panel *, s32);
extern s32 func_00496B48(Panel *);
extern s32 func_00496B88(s32);
extern s32 func_00496BF0(s32);
extern void func_00497980(s32);
extern s32 func_00498158(s32, s32);
extern s32 func_004981F8(s32, s32);
extern s32 ui_value_approach_or_snap(f32 *, f32);
extern s32 ui_id_offset(s32 *, s32);
extern void func_004A79D8(void);
extern s64 func_004A7A70(Player *);
extern s32 func_004A7B60(Player *, s32);
extern void func_004A80F0(s32, s32);
extern void func_004A8280(void);
extern void func_004A83A8(void);
extern s32 func_004A86E0(void);
extern s32 func_004A8BD0(void);
extern s32 *func_004A8C68(s32);
extern void func_004A8CB8(void);
extern void func_004A8DC8(void);
extern void func_004A8E78(void);
extern void func_004A8F68(void);
extern void func_004A90E8(void);
extern void func_004A9298(void);
extern void func_004A9408(void);
extern void func_004A94B0(void);
extern void func_004A9568(void);
extern void func_004A98C0(void);
extern void func_005014B0(s32 *);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_alpha(s32, f32);
extern s32 gui_context_current(void);
extern Player *local_hero_get(s32);
extern void func_005168E0(Player *);
extern s32 weapon_get_level(u8 *, s32);
extern s32 func_0054A7E0(u8 *, s32);

extern s32 control_layout[];
extern u8 D_00171DF4[];
extern s32 recent_weapons[][3];
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 D_00221650;
extern u8 D_00221654;
extern Panel quick_select[];
extern Request D_003D7D88[];

/* Asks for what the player gets while he holds the button. */
static __inline__ void ask(Player *player) {
    if (player->pad->held & 0x10) {
        if (D_003D7D88[player->f2F10].f0 == 0x12 || D_003D7D88[player->f2F10].f0 == 0) {
            D_003D7D88[player->f2F10].f0 = 0x12;
            D_003D7D88[player->f2F10].f8 = 2;
        }
    }
}

/* Puts the player's weapon away while he holds the button. */
static __inline__ void put_away(Player *player) {
    if (player->pad->held & 0x10) {
        player->f3BA = 3;
        func_005168E0(player);
    }
}

/* Marks parts of a panel to be drawn anew. */
static __inline__ void mark(s32 index, s32 flags) {
    quick_select[index].flags |= flags;
}

/* Closes the panel's list. */
static __inline__ void close(Panel *panel, s32 index) {
    func_00497980(0x19);
    panel->f80 = 4;
    panel->fA0 = 0;
    mark(index, 8);
    func_00496B28(panel, 8);
}

/* Runs the weapon panel of the player on the screen: opens, turns and closes its list and draws the parts that changed. */
void func_004A6AD8(s32 *moby) {
    s32 index = gui_context_current();
    Panel *panel = &quick_select[index];
    Player *player = local_hero_get(index);
    s32 i;

    switch (panel->state) {
    case 0:
        if (!(u8)ui_value_approach_or_snap(&panel->f30, 1.0f))
            func_00496B28(panel, 2);
        func_004A83A8();
        break;
    case 1:
        if (!(u8)ui_value_approach_or_snap(&panel->f30, 0.0f))
            func_005014B0(moby);
        func_004A83A8();
        break;
    case 2: {
            s32 use;

            if (func_00496B48(panel)) {
                panel->f80 = 4;
                panel->fA0 = 0;
                panel->f20 = 0;
                mark(index, 9);
            }
            if (func_004A7A70(player)) {
                use = 0;
                if (func_004A7B60(player, 1)) {
                    use = 1;
                } else if (func_004A7B60(player, 0)) {
                    use = 1;
                    panel->f20 = use;
                }
                if (use) {
                    if (panel->f28 != 0) {
                        panel->f28 = 0;
                        func_004981F8(index, *func_004A8C68(index));
                        panel->f20 = 0;
                    } else {
                        ask(player);
                        mark(index, 0x20);
                        func_00496B28(panel, 3);
                    }
                }
            }
            break;
        }
    case 3:
        ask(player);
        if (func_00496B48(panel))
            panel->f4 = 10;
        if (!func_004A7A70(player)) {
            func_00496B28(panel, 2);
        } else if (!func_004A7B60(player, 0)) {
            if (panel->f20 == 0) {
                if (player->f2318 != 1) {
                    func_004A80F0(func_004A8BD0(), 1);
                    if (is_online_game == 0 && D_0021EDD8 == 1 && !func_00498158(index, recent_weapons[index][0]))
                        func_004A80F0(func_004A8BD0(), 1);
                }
                if (!(is_online_game == 0 && D_0021EDD8 == 1) || func_00498158(index, recent_weapons[index][0])) {
                    if (func_004981F8(index, recent_weapons[index][0]))
                        func_00497980(14);
                }
            }
            func_00496B28(panel, 2);
        } else if (timer_tick(&panel->f4)) {
            func_00497980(0x17);
            if (is_online_game == 0 && D_0021EDD8 == 0 && D_00171DF4[0] != 0)
                func_0047F568(4, 1, 13, 0, 0);
            mark(index, 0x24);
            panel->f8C = 0;
            func_00496B28(panel, 4);
        }
        break;
    case 4:
        ask(player);
        panel->fB4 = 1;
        player->f402 = 2;
        if (!func_004A7A70(player)) {
            close(panel, index);
        } else if (!func_004A7B60(player, 0)) {
            s32 weapon = func_004A86E0();

            if (player->f2318 != weapon) {
                func_004981F8(index, weapon);
                mark(index, 1);
            }
            close(panel, index);
        } else {
            if (panel->f88 == 0.0f)
                mark(index, 4);
            panel->f88 += 0.2f;
            if (panel->f88 >= 1.0f) {
                panel->f88 = 1.0f;
                mark(index, 8);
                func_00496B28(panel, 5);
            }
        }
        mark(index, 0x30);
        break;
    case 5:
        ask(player);
        player->f402 = 2;
        if (!func_004A7A70(player)) {
            close(panel, index);
        } else if (!func_004A7B60(player, 0)) {
            s32 weapon = func_004A86E0();

            if (player->f2318 != weapon) {
                func_004981F8(index, weapon);
                mark(index, 1);
            }
            close(panel, index);
        } else if (control_layout[player->f2F10] == 0 ? player->pad->pressed & 8 : player->pad->pressed & 0x80) {
            func_00497980(0x15);
            panel->f80 = 4;
            panel->fA0 = 0;
            panel->f8C = (panel->f8C + 1) % 2;
            func_00496B28(panel, 6);
        } else {
            put_away(player);
            if (func_00496B88(index) == 4 && func_004A86E0()) {
                (quick_select + index)->f68 = 5.0f;
                gui_element_set_visible(ui_id_offset(&D_00221650, 0x2F), 1);
                gui_element_set_alpha(ui_id_offset(&D_00221650, 0x2F), 1.0f);
            }
            mark(index, 0x20);
        }
        break;
    case 6:
        ask(player);
        put_away(player);
        if (func_00496B48(panel))
            panel->f4 = 2;
        timer_tick(&panel->f4);
        if (panel->f4 <= 0) {
            mark(index, 0x24);
            func_00496B28(panel, 7);
        }
        break;
    case 7:
        ask(player);
        put_away(player);
        if (func_00496B48(panel))
            panel->f4 = 2;
        timer_tick(&panel->f4);
        if (panel->f4 <= 0) {
            mark(index, 9);
            func_00496B28(panel, 5);
        }
        break;
    case 8:
        ask(player);
        panel->fB4 = 0;
        if (func_004A7A70(player) && func_004A7B60(player, 0)) {
            func_00497980(0x17);
            func_00496B28(panel, 4);
        } else {
            if (panel->f88 == 1.0f)
                mark(index, 8);
            panel->f88 -= 0.2f;
            if (panel->f88 <= 0.0f) {
                s32 shut = 1;

                if (is_online_game == 0 && D_0021EDD8 == 0 && D_00171DF4[0] != 0) {
                    if (func_0047F768(0, 0))
                        shut = 0;
                }
                mark(index, 4);
                panel->f88 = 0.0f;
                if (shut)
                    func_00496B28(panel, 2);
            }
        }
        mark(index, 0x10);
        break;
    }
    mark(index, 0x240);
    if (func_00496B88(index) == 4 && panel->f68 > 0.0f)
        mark(index, 2);
    if (panel->f9C != func_00496BF0(index))
        mark(index, 0x80);
    for (i = 0; i < 3; i++) {
        s32 weapon = recent_weapons[index][i];
        s32 kind;

        if (i == 0)
            weapon = func_004A86E0();
        kind = weapon_get_level(player->f26E4, weapon);
        if (panel->fA8[i] != kind) {
            panel->fA8[i] = kind;
            mark(index, 9);
        }
    }
    if (is_online_game == 1) {
        s32 ammo = func_0054A7E0(player->f26E4, player->f2318);

        if (panel->fA4 != ammo) {
            panel->fA4 = ammo;
            mark(index, 8);
        }
        if (D_00221654 != 0) {
            D_00221654 = 0;
            mark(index, 8);
        }
    }
    if (quick_select[index].flags & 0x10)
        func_004A98C0();
    if (quick_select[index].flags & 0x20)
        func_004A9568();
    if (quick_select[index].flags & 1)
        func_004A8CB8();
    if (quick_select[index].flags & 2)
        func_004A8DC8();
    if (quick_select[index].flags & 0x40)
        func_004A8E78();
    if (quick_select[index].flags & 0x200)
        func_004A8F68();
    if (quick_select[index].flags & 4)
        func_004A90E8();
    if (quick_select[index].flags & 8)
        func_004A9298();
    if (quick_select[index].flags & 0x80)
        func_004A9408();
    if (quick_select[index].flags & 0x100)
        func_004A94B0();
    func_004A79D8();
    func_004A8280();
    quick_select[index].flags = 0;
}
