#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/resident_data.h"

typedef struct {
    s32 flags;
    s32 time;
    s32 sender;
} PadEvent;

typedef struct {
    u8 pad00[0x266D];
    u8 active;
    u8 pad266E[0x26E4 - 0x266E];
    s32 inventory;
    u8 pad26E8[0x2FEA - 0x26E8];
    u8 player;
} Hero;

typedef struct {
    s32 kind;
    Hero *hero;
    u8 pad08[8];
    s32 f10;
    s32 f14;
    u8 pad18[0x14];
    s16 f2C;
    s16 f2E;
    u8 pad30[0x45];
    u8 f75;
    s16 f76;
    u8 pad78[4];
    s32 f7C;
    s32 f80;
    u8 pad84[4];
    s32 f88;
    s32 f8C;
} WeaponPadVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x53];
    u16 icon;
    u8 pad76[0x36];
    WeaponPadVars *data;
} Moby;

extern s32 *D_00220710;
extern s32 level_game_time[];
extern s32 D_002204B0;
extern s32 current_level;
extern s32 D_001F5EA8[];
u16 weapon_pad_mod_icons[4] = {0x20, 0x80, 0x10, 0x40};

extern void func_0053CB20(void *, void *, s32);
extern void func_L41_004463A8(Moby *);
extern void moby_update_bounds(void *);
extern void moby_set_state(void *, s32, s32);
extern void func_L41_004489F0(Moby *);
extern Hero *func_00510C58(u32);
extern void func_L41_00446848(Moby *, Hero *);
extern s32 func_L41_00446010(Hero *);
extern s32 func_L41_00445FA8(s32);
extern s32 omega_mod_allows_weapon(s32, s32);
extern void omega_mod_unlock(s32, s32, s32, s32);
extern void func_00496CB0(s32, s32);
extern void message_request_once(s32, s32, s32);
extern void message_request(s16, s16, s16, void *, f32, f32, f32, f32);
extern void func_L41_00446110(Moby *, s32);
extern void func_L41_00446150(Moby *, s32, s32);

static __inline__ u8 is_local(PadEvent *event) {
    u8 result;

    return result = event != NULL && event->sender == *D_00220710;
}

static __inline__ s32 has_bit(s32 mask, s32 bit) {
    return mask & (1 << bit);
}

/* Applies a network event to a pickup: state snapshot from its owner, or a claim, team, drop or move request. */
void func_L41_00447268(Moby *moby, PadEvent *event) {
    WeaponPadVars *pad = moby->data;

    if (is_local(event)) {
        if ((event->flags & 0xF) == 0) {
            f32 pos[3];
            s32 value80;
            s32 kind;
            s32 first;
            s32 second;

            func_0053CB20(event, pos, 0xC);
            func_0053CB20(event, &value80, 4);
            func_0053CB20(event, &kind, 4);
            func_0053CB20(event, &first, 4);
            func_0053CB20(event, &second, 4);
            func_L41_004463A8(moby);
            {
                f32 y = pos[1];

                moby->position = vu0_join(vu0_pair_mixed(pos[0], y), vu0_z_and_zero(pos[2]));
            }
            pad->f80 = value80;
            pad->kind = kind;
            pad->f10 = first;
            pad->f14 = second;
            moby_update_bounds(moby);
        }
    } else {
        u32 type = event->flags & 0xF;

        switch (type) {
        case 3: {
            s32 stamp;
            s32 team;

            func_0053CB20(event, &stamp, 4);
            func_0053CB20(event, &team, 4);
            if (moby->state != 2) {
                moby_set_state(moby, 2, -1);
            }
            func_L41_004489F0(moby);
            if (level_game_time[0] - pad->f7C >= 0xFA1) {
                if (pad->f88 == 0 || event->time < pad->f88) {
                    pad->f2E = team;
                    pad->f88 = event->time;
                    pad->f8C = stamp;
                }
            }
            break;
        }
        case 0:
            if (level_game_time[0] - pad->f7C >= 0x7D1) {
                s32 id;
                s32 value;
                Hero *hero;

                func_0053CB20(event, &id, 4);
                func_0053CB20(event, &value, 4);
                pad->f88 = 0;
                pad->f8C = D_002204B0;
                hero = func_00510C58(id);
                if ((u32)(pad->kind - 4) < 2) {
                    pad->f10 = value;
                }
                if (hero != NULL) {
                    func_L41_00446848(moby, hero);
                }
                pad->f2C = 1;
                pad->f7C = event->time;
                pad->hero = hero;
                pad->f76 = 0;
                if (hero != NULL && pad->kind == 5) {
                    s32 count = func_L41_00446010(hero);

                    if (count > 0) {
                        s32 weapon = func_L41_00445FA8(pad->f10);

                        moby->icon = weapon_pad_mod_icons[pad->f10];
                        if (weapon > 0 && omega_mod_allows_weapon(count, weapon)) {
                            omega_mod_unlock(hero->inventory, weapon, -1, count);
                            if (hero->active) {
                                s32 text = -1;
                                s32 sound = -1;
                                s32 voice = -1;

                                switch (weapon) {
                                case 1:
                                    text = 0x31F2;
                                    sound = 0x334D;
                                    voice = 0x798;
                                    break;
                                case 3:
                                    text = 0x31F3;
                                    sound = 0x3350;
                                    voice = 0x79B;
                                    break;
                                case 7:
                                    text = 0x31F1;
                                    sound = 0x334E;
                                    voice = 0x799;
                                    break;
                                case 5:
                                    text = 0x31F4;
                                    sound = 0x334F;
                                    voice = 0x79A;
                                    break;
                                }
                                if (text != -1) {
                                    func_00496CB0(hero->player, text);
                                }
                                if (!has_bit(D_001F5EA8[0], (current_level - 1) % 20)) {
                                    message_request_once(0x2F57, 0x638, 2);
                                } else if (sound != -1 && voice != -1) {
                                    message_request(sound, voice, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                                }
                            }
                        }
                    }
                }
            }
            break;
        case 1: {
            s32 a;
            s32 b;
            s32 c;

            func_0053CB20(event, &a, 4);
            func_0053CB20(event, &b, 4);
            func_0053CB20(event, &c, 4);
            func_L41_00446110(moby, a);
            func_L41_00446150(moby, b, c);
            pad->f75 = type;
            break;
        }
        case 2: {
            s32 b;
            s32 c;

            func_0053CB20(event, &b, 4);
            func_0053CB20(event, &c, 4);
            func_L41_00446150(moby, b, c);
            break;
        }
        }
    }
}
