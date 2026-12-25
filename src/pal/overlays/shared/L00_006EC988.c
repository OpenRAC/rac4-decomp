/* cflags: @divpad -G16 -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x30];
    void (*f30)(Hero *);
} HeroVt;

typedef struct {
    u8 pad0[0x64];
    u8 f64;
    u8 f65;
} Moby;

typedef struct {
    u8 pad0[0x48];
    s32 f48;
    u8 pad4C[0x94 - 0x4C];
    u8 f94[0xB8 - 0x94];
    u16 fB8;
} State;

typedef struct {
    s32 f0;
    State *f4;
    u8 pad8[0xA99 - 8];
    u8 fA99;
} Net;

typedef struct {
    u8 pad0[0x1A0];
    s32 f1A0;
    u8 pad1A4[0x1CC - 0x1A4];
    s32 f1CC;
} Pad;

typedef struct {
    u8 pad0[0x27B];
    u8 f27B;
} Camera;

typedef struct {
    u8 pad0[0x20];
    s8 f20;
    u8 pad21[0x32 - 0x21];
    u8 f32;
    u8 pad33;
    s8 f34;
} Rules;

typedef struct {
    s16 f0;
    u8 pad2[0x42];
} Weapon;

typedef struct {
    u8 pad0[0xA76];
    Weapon fA76[15];
} Inventory;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Skin;

typedef struct {
    u8 pad0[0x24];
    Skin *f24;
    u8 pad28[0x98 - 0x28];
    s32 f98;
} Model;

struct Hero {
    u8 pad0[0x14];
    HeroVt *f14;
    u8 pad18[0xA0 - 0x18];
    vu0_q fA0;
    vu0_q fB0;
    u8 padC0[0x2C8 - 0xC0];
    f32 f2C8;
    f32 f2CC;
    u8 pad2D0[0x3A2 - 0x2D0];
    s16 f3A2;
    u8 pad3A4[0x3BA - 0x3A4];
    s16 f3BA;
    u8 pad3BC[0x430 - 0x3BC];
    s16 f430;
    u8 pad432[0x634 - 0x432];
    Model *f634;
    u8 pad638[0x1DA0 - 0x638];
    u8 f1DA0[0x1EA8 - 0x1DA0];
    s32 f1EA8;
    u8 pad1EAC[0x1ED0 - 0x1EAC];
    s32 f1ED0;
    u8 pad1ED4[0x1EDE - 0x1ED4];
    u8 f1EDE;
    u8 pad1EDF[0x22F0 - 0x1EDF];
    Moby *f22F0;
    Moby *f22F4;
    u8 pad22F8[0x2318 - 0x22F8];
    s32 f2318;
    u8 pad231C[0x25C0 - 0x231C];
    s16 f25C0;
    u8 pad25C2[0x25C8 - 0x25C2];
    u8 f25C8;
    u8 f25C9;
    u8 f25CA;
    u8 pad25CB;
    s32 f25CC;
    u8 pad25D0[0x25D4 - 0x25D0];
    s32 f25D4;
    u8 pad25D8[0x2660 - 0x25D8];
    u8 f2660;
    u8 pad2661;
    u8 f2662;
    u8 f2663;
    u8 pad2664[0x2666 - 0x2664];
    u8 f2666;
    u8 pad2667[0x266C - 0x2667];
    u8 f266C;
    u8 pad266D[0x26E4 - 0x266D];
    Inventory *f26E4;
    u8 pad26E8[0x2CA8 - 0x26E8];
    s32 f2CA8[8];
    s32 f2CC8;
    s32 f2CCC;
    u8 pad2CD0[0x2DDC - 0x2CD0];
    s32 f2DDC;
    u8 pad2DE0[0x2E20 - 0x2DE0];
    f32 f2E20;
    u8 pad2E24[0x2E88 - 0x2E24];
    s32 f2E88;
    s32 f2E8C;
    s32 f2E90;
    u8 pad2E94[0x2ECE - 0x2E94];
    u8 f2ECE;
    u8 pad2ECF;
    u8 f2ED0;
    u8 pad2ED1[0x2ED6 - 0x2ED1];
    u8 f2ED6;
    u8 pad2ED7[0x2EE8 - 0x2ED7];
    s32 f2EE8;
    u8 pad2EEC[0x2EF0 - 0x2EEC];
    Moby *f2EF0;
    void *f2EF4;
    u8 pad2EF8[0x2EFC - 0x2EF8];
    Camera *f2EFC;
    Pad *f2F00;
    f32 f2F04[3];
    s32 f2F10;
    s32 f2F14;
    s32 f2F18;
    s32 f2F1C;
    u8 pad2F20[0x2F28 - 0x2F20];
    Net *f2F28;
    u8 pad2F2C[0x2F58 - 0x2F2C];
    f32 f2F58;
    s32 f2F5C;
    u8 pad2F60[0x2F90 - 0x2F60];
    f32 f2F90;
    u8 pad2F94[0x2FC6 - 0x2F94];
    s16 f2FC6;
    u8 pad2FC8[0x2FEA - 0x2FC8];
    u8 f2FEA;
    u8 pad2FEB;
    u8 f2FEC[0x2FFC - 0x2FEC];
    s32 f2FFC[2];
    u32 f3004;
    u8 pad3008[0x31CC - 0x3008];
    u8 f31CC;
    u8 f31CD;
    u8 f31CE;
    u8 f31CF;
    u8 pad31D0[0x31F0 - 0x31D0];
};

/* What is sent of a player each frame: four aim words, his position in 1/64 units, flags, then the input. */
typedef struct {
    s32 aim[4];
    u64 x : 16;
    u64 y : 16;
    u64 z : 16;
    u64 number : 8;
    u64 has_state : 1;
    u64 slot : 1;
    u64 held : 2;
    u64 buttons : 4;
    u8 data[0x88];
} Packet;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x1C - 0xC];
} Request;

typedef struct {
    s32 f0;
    void (*f4)(s32, f32);
    void (*f8)(s32);
} Hook;

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x258 - 0xC];
    s32 f258;
    u8 pad25C[0x7F8 - 0x25C];
    u8 f7F8;
} Session;

typedef struct {
    s32 *players;
} Count;

typedef struct {
    Rules *rules;
} RulesRef;

typedef struct {
    u8 pad0[0xA8];
    u8 fA8[16];
} Settings;

extern Settings D_00171DB8;
extern Session D_001721E0;
extern s32 D_0021219C[];
extern Count hero_count_ptr;
extern s32 game_frame_count;
extern s32 current_level;
extern RulesRef match_rules;
extern s32 is_multiplayer;
extern u32 D_0021EE58;
extern s32 D_0021EED4;
extern s32 D_0021F218;
f32 D_L00_00220730[4] = { 0 };
s32 D_L00_00220740[2] = { 0 };
s32 D_L00_0022074C = 0;
extern Hero *hero_by_player[];
extern Hero hero_list[];
extern Request D_003D7DC8[];

extern s32 func_L00_006215E0(s32);
extern void func_L00_006EE178(Hero *);
extern void hero_net_camera_pivot_delayed(Hero *);
extern void func_L00_006CFD88(Hero *);
extern char *func_0045E850(s32);
extern void func_L00_00621640(char *, s32);
extern s32 func_00527668(Hero *);
extern void hero_update(Hero *);
extern void func_L00_006B90B8(Hero *);
extern void hero_find_ledge(Hero *, vu0_q *, vu0_q *, void *);
extern void hero_check_rail(Hero *);
extern void hero_find_grapple_target(Hero *);
extern void hero_find_swingshot_target(Hero *, s32);
extern void func_005179B0(Hero *);
extern void func_00535F90(Hero *);
extern void func_L00_006BA928(Hero *);
extern void func_L00_006CA3C0(Hero *);
extern void func_L00_006B8A38(Hero *);
extern s32 func_00526388(Hero *);
extern void hero_update_weapon_pitch(Hero *);
extern void hero_update_head_look(Hero *);
extern void func_L00_006B8330(Hero *);
extern void func_L00_006B0A90(Hero *);
extern void hero_update_lean(Hero *);
extern void func_L00_006B0678(Hero *);
extern void hero_update_anim_layers(Hero *);
extern void func_00514498(Hero *);
extern void func_L00_006B6760(Hero *, s32);
extern void hero_update_equipment(Hero *);
extern void hero_trail_update(Hero *);
extern void func_L00_006D5900(Hero *);
extern void func_L00_006D55C8(Hero *);
extern void func_00524978(Hero *);
extern void func_00524BC0(Hero *);
extern void func_L00_006B1510(Hero *);
extern void func_L00_006EE570(Hero *);
extern void func_L00_006EE580(Hero *);
extern void func_00513E98(Hero *);
extern void func_L00_006D2828(Hero *);
extern void moby_update_volume_light(Moby *);
extern void func_004709A8(Moby *, s32 *, s32 *, s32 *);
extern void hero_update_state_flash(Hero *);
extern void func_L00_006B5540(Hero *);
extern s32 func_00540958(Hero *);
extern void func_L01_005AC970(Moby *, s32, s32);
extern s32 func_00513820(Hero *);
extern void func_005140F0(Hero *);
extern s32 func_004913B8(s32, s32);
extern s32 func_L00_006FAE48(u8 *, u8 *);
extern void copy_aligned(void *, const void *, u32);
extern void func_L00_005F0A78(vu0_q, s32 *);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);
extern void func_L00_00706A00(s32, s32);
extern void func_L00_007069E0(s32, s32);
extern Hook *func_0046DD08(s32, s32, s32);
extern void func_L00_006EE648(Hero *);
extern void func_L00_00706738(Hero *);
extern void func_L00_00703160(Inventory *, u8 *, s32);
extern f32 *func_00476F70(Moby *);
extern void func_0047F5F8(Moby *);

/* Joins two pairs of lanes. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Whether the player is in state 0x31 with the flag of his camera set. */
static __inline__ s32 is_held(Hero *hero, s32 state) {
    return hero->f2EFC != 0 ? (hero->f2EFC->f27B != 0 && hero->f25CC == state) : 0;
}

/* Marks the bodies of all other players. */
static __inline__ void mark_others(Hero *hero) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (hero_by_player[i] != 0 && hero_by_player[i] != hero && hero_by_player[i]->f2EF0 != 0) {
            hero_by_player[i]->f2EF0->f64 = 0x10;
            hero_by_player[i]->f2EF0->f65 = 0x20;
        }
    }
}

/* Whether the player is in state 1 or 0x1D or has one of two flags set. */
static __inline__ s32 is_busy(Hero *hero) {
    return hero->f25CC == 1 || hero->f25CC == 0x1D || hero->f2ECE != 0 || hero->f2ED0 != 0;
}

/* Whether the player is alive and in a state that lets him act. */
#define CAN_ACT(h) \
    (!((h)->f2E20 <= 0.0f) && \
     (h)->f25CC != 0x39 && \
     (h)->f25CC != 0x68 && \
     (h)->f25CC != 0x6A && \
     (h)->f25CC != 0x76 && \
     (h)->f25CC != 0x7A && \
     (h)->f25CC != 0x7B && \
     (h)->f25CC != 0x7E && \
     (h)->f25CC != 0x7F && \
     (h)->f25CC != 0x94 && \
     (h)->f25CC != 0x99 && \
     func_00540958(h) == 0)

/* Per-frame update of a local player: movement, camera, animation, sounds and the marks shown for his team; it also sends
   his input and position to the other players. last is read before it is set, as on the disc: only its w is left. */
void func_L00_006EC988(Hero *hero) {
    vu0_q sum[1];
    vu0_q last;
    s32 acc;
    s32 airborne;
    s32 team;
    s32 mode;
    s32 i;
    s32 size;
    u64 buttons;
    f32 limit;
    Hook *hook;

    mark_others(hero);
    hero->f2F90 = -100.0f;
    hero->f2F5C = 1;
    hero->f2F58 = 1.0f;
    if (func_L00_006215E0(hero->f2FEA) == 2) {
        hero->f2F00->f1CC = 2;
    }
    last = vu0_set_xyz(last, join(vu0_load_pair(hero->f2F04[0], hero->f2F04[1]), vu0_load_pair(hero->f2F04[2], 0)));
    sum[0] = vu0_sum_acc(vu0_square(vu0_sub_xyz(last, hero->fA0)), vu0_ones(), acc);
    if (100.0f < vu0_read_x(sum[0])) {
        hero->fA0 = last;
    }
    func_L00_006EE178(hero);
    hero_net_camera_pivot_delayed(hero);
    hero->f25C8 = 0;
    hero->f25C9 = 0;
    hero->f25CA = 0;
    hero->f25C0 = 0;
    if (hero->f2E20 < 0.0f) {
        hero->f2E20 = 0.0f;
    }
    func_L00_006CFD88(hero);
    if (D_0021EED4 != 0) {
        func_L00_00621640(func_0045E850(0x1280), 5);
    } else if (func_00527668(hero) == 0) {
        hero->f2F00->f1CC = 1;
        hero->f3BA = 2;
        D_003D7DC8[hero->f2F10].f0 = 5;
        D_003D7DC8[hero->f2F10].f8 = 2;
        func_L00_00621640(func_0045E850(0x18D2), 5);
    }
    if (hero->f2ED6 != 0) {
        hero->f2F00->f1CC = 1;
        hero->f3BA = 2;
        hero->f2662 = 2;
        D_003D7DC8[hero->f2F10].f0 = 5;
        D_003D7DC8[hero->f2F10].f8 = 2;
    }
    hero->f14->f30(hero);
    hero_update(hero);
    func_L00_006B90B8(hero);
    hero_find_ledge(hero, &hero->fA0, &hero->fB0, hero->f1DA0);
    if (is_multiplayer != 1) {
        hero_check_rail(hero);
        hero_find_grapple_target(hero);
    }
    if (current_level == 0x2E || current_level == 0x42) {
        limit = 3.6000001f;
        if (hero->f430 == -1) {
            limit = 6.0f;
        }
    } else {
        limit = 2.4f;
        if (hero->f430 == -1) {
            limit = 6.0f;
        }
    }
    if (current_level == 2 && D_0021F218 == 1) {
        limit = 4.0f;
    }
    airborne = 0;
    if (hero->f2C8 == 0.0f || limit < hero->f2CC) {
        airborne = 1;
    }
    if (hero->f25D4 != 0x14 && hero->f25CC != 0x83 && hero->f2ED6 == 0 && (hero->f2318 == 0xE || airborne)) {
        hero_find_swingshot_target(hero, airborne);
        if (hero->f2318 != 0xE && airborne && (hero->f2666 == 0 || hero->f2EE8 != 0) && hero->f2663 == 0 &&
            (hero->f1EDE != 0 || hero->f1EA8 != 0)) {
            func_005179B0(hero);
            hero->f266C = 1;
        }
    } else {
        hero->f1EDE = 0;
        hero->f1ED0 = 0;
    }
    func_00535F90(hero);
    if (is_multiplayer == 0) {
        func_L00_006BA928(hero);
    }
    func_L00_006CA3C0(hero);
    func_L00_006B8A38(hero);
    if (hero->f2660 != 0 || func_00526388(hero) || hero->f25CC == 1 || hero->f25CC == 0x1D ||
        (hero->f2F10 & 7) == (game_frame_count & 7)) {
        hero_update_weapon_pitch(hero);
    }
    hero_update_head_look(hero);
    func_L00_006B8330(hero);
    func_L00_006B0A90(hero);
    hero_update_lean(hero);
    func_L00_006B0678(hero);
    hero_update_anim_layers(hero);
    func_00514498(hero);
    func_L00_006B6760(hero, 0);
    hero_update_equipment(hero);
    if (is_multiplayer == 0 && D_0021EE58 < 2) {
        D_L00_00220740[hero->f2FEA] = hero->f2318;
    }
    if (is_multiplayer == 0) {
        hero_trail_update(hero);
    }
    func_L00_006D5900(hero);
    func_L00_006D55C8(hero);
    mode = func_00526388(hero);
    if (hero->f2662 != 0 || (mode == 2 && hero->f25D4 != 0x14) || (mode == 1 && (is_busy(hero) & 0xFF)) || hero->f3A2 != 0) {
        func_00524978(hero);
    } else {
        func_00524BC0(hero);
    }
    func_L00_006B1510(hero);
    func_L00_006EE570(hero);
    func_L00_006EE580(hero);
    func_00513E98(hero);
    func_L00_006D2828(hero);
    if ((hero->f2F10 & 3) == (game_frame_count & 3)) {
        moby_update_volume_light(hero->f2EF0);
        func_004709A8(hero->f2EF0, &hero->f2E88, &hero->f2E8C, &hero->f2E90);
    }
    hero_update_state_flash(hero);
    if (hero->f25D4 != 0xF) {
        func_L00_006B5540(hero);
    }
    if (func_00526388(hero) && hero->f2DDC != 4 && hero->f2DDC != 0x51) {
        hero->f2DDC = 0x20;
    } else if (hero->f2DDC == 0x20) {
        hero->f2DDC = 0;
    }
    if (is_multiplayer != 1 || match_rules.rules->f32 == 0) {
        if (is_multiplayer != 1 || (hero->f2EE8 == 0 && CAN_ACT(hero))) {
            if (hero->f2EF4 == 0) {
                func_L01_005AC970(hero->f2EF0, 0, hero->f2F14);
            }
        }
    } else {
        team = func_00513820(hero);
        if (hero->f2F14 != 1) {
            if (hero->f2EF4 == 0 && CAN_ACT(hero)) {
                func_L01_005AC970(hero->f2EF0, 0, team);
            }
        } else if (CAN_ACT(hero)) {
            func_L01_005AC970(hero->f2EF0, 1, team);
        }
    }
    func_005140F0(hero);
    if (hero->f2F10 == 0 && hero->f31CC < 5) {
        if ((hero->f2F00->f1A0 & func_004913B8(0x40, 0)) == 0 || hero->f31CC != 0) {
            hero->f31CC++;
        }
    } else {
        Packet packet;

        if (D_L00_0022074C++ > 600) {
            D_L00_0022074C = 0;
        }
        size = func_L00_006FAE48(hero->f2FEC, packet.data);
        if (size != 0) {
            packet.slot = hero->f2FEA;
            packet.held = 0;
            if (hero->f25CC == 0x31 && !(is_held(hero, 0x31) & 0xFF)) {
                packet.held = 1;
                copy_aligned(&packet, hero->f2FFC, 8);
            } else {
                s32 k;

                for (k = 0; k < 4; k++) {
                    s32 entry = (hero->f2CC8 - (4 - k) + 8) % 8;

                    if (hero->f2CCC - 1 < entry) {
                        entry = 0;
                    }
                    packet.aim[k] = hero->f2CA8[entry];
                }
            }
            packet.x = vec_x(hero->fA0) * 64.0f + 0.5f;
            packet.y = vec_y(hero->fA0) * 64.0f + 0.5f;
            packet.z = vec_z(hero->fA0) * 64.0f + 0.5f;
            if (--hero->f31CF == 0) {
                s32 angles;

                hero->f31CF = 5;
                func_L00_005F0A78(hero->fB0, &angles);
                copy_aligned(&packet.data[size], &angles, 4);
                size += 4;
                packet.data[size++] = hero->f25CC;
                copy_aligned(&packet.data[size], &hero->fA0, 12);
                size += 12;
                packet.has_state = 1;
            } else {
                packet.has_state = 0;
            }
            buttons = hero->f3004;
            packet.number = hero->f31CD++;
            packet.buttons = (u8)buttons;
            hero->f31CE = 0;
            if (D_001721E0.f258 == 0) {
                dme_send_app(D_001721E0.f7F8, D_001721E0.f8, -1, D_0021219C[0], size + 0x18, &packet);
            }
        } else {
            hero->f31CE++;
        }
    }
    hero->f2F28->fA99 = hero->f31CE;
    hero->f2FC6 = hero->f31CE + (hero->f31CD << 2);
    for (i = 0; i < *hero_count_ptr.players; i++) {
        if (&hero_list[i] == hero) {
            break;
        }
    }
    if (i < *hero_count_ptr.players) {
        if (hero->f25D4 == 0x14) {
            func_L00_00706A00(i, 1);
            func_L00_007069E0(i, 1);
        } else {
            func_L00_00706A00(i, 0);
            func_L00_007069E0(i, 0);
        }
    }
    if (is_multiplayer == 1) {
        hook = func_0046DD08(0x1AFC, 0, 0xC);
        if (hook != 0 && hook->f4 != 0 && hook->f8 != 0) {
            for (i = 0; i < *hero_count_ptr.players; i++) {
                if (0.0f < D_L00_00220730[i]) {
                    D_L00_00220730[i] -= 0.03f;
                    if (D_L00_00220730[i] <= 0.0f) {
                        hook->f8(i);
                        D_L00_00220730[i] = 0.0f;
                    } else {
                        hook->f4(i, D_L00_00220730[i]);
                    }
                }
            }
        }
    }
    if (hero->f2F28 != 0 && is_multiplayer == 1) {
        func_L00_006EE648(hero);
        hero->f2F28->f4->f48 = hero->f2318;
        func_L00_00706738(hero);
        hero->f2F28->f4->fB8 = 0;
        if (match_rules.rules->f20 != 0) {
            hero->f2F28->f4->fB8 = 0x9FFD;
        } else {
            Inventory *items = hero->f26E4;
            State *state = hero->f2F28->f4;

            if (items->fA76[1].f0 != 0) {
                state->fB8 |= 4;
            }
            if (items->fA76[2].f0 != 0) {
                state->fB8 |= 8;
            }
            if (items->fA76[3].f0 != 0) {
                state->fB8 |= 0x10;
            }
            if (items->fA76[4].f0 != 0) {
                state->fB8 |= 0x20;
            }
            if (items->fA76[5].f0 != 0) {
                state->fB8 |= 0x40;
            }
            if (items->fA76[6].f0 != 0) {
                state->fB8 |= 0x80;
            }
            if (items->fA76[7].f0 != 0) {
                state->fB8 |= 0x100;
            }
            if (items->fA76[14].f0 != 0) {
                state->fB8 |= 0x8000;
            }
        }
        func_L00_00703160(hero->f26E4, hero->f2F28->f4->f94, 0x20);
    }
    if (hero->f2662 == 0 && D_00171DB8.fA8[hero->f2F10] == 2 && hero->f25CC != 0x99 && hero->f25CC != 0x31) {
        hero->f634->f98 = hero->f634->f24->f10;
    }
    if (++hero->f2F1C > 100) {
        s32 kind = hero->f2F18;

        if (kind == 1 || kind == 3 || kind == 4 || kind == 2) {
            if (kind == 3) {
                hero->f2F18 = 5;
            } else if (kind == 4) {
                hero->f2F18 = 6;
            } else {
                hero->f2F18 = 0;
            }
        }
    }
    {
        vu0_q place = hero->fA0;

        hero->f2F04[0] = vec_x(place);
        hero->f2F04[1] = vec_y(place);
        hero->f2F04[2] = vec_z(place);
    }
    *func_00476F70(hero->f2EF0) = hero->f2E20;
    if (current_level == 0x36 || current_level == 0x4A) {
        if (hero->f2EF0 != 0 && !(match_rules.rules->f32 != 0 && match_rules.rules->f34 != 0 && hero->f2F14 == 1)) {
            func_0047F5F8(hero->f2EF0);
            if (hero->f22F0 != 0) {
                func_0047F5F8(hero->f22F0);
            }
            if (hero->f22F4 != 0) {
                func_0047F5F8(hero->f22F4);
            }
        }
    }
}
