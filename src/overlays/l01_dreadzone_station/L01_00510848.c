/* cflags: -mvu0-use-vf0-vf14 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q ahead;
    u8 pad20[0x10];
    vu0_q pos;
    u8 pad40[0x30];
    vu0_q turn;
} Cuboid;

typedef struct {
    Cuboid *cuboids;
} Places;

typedef struct {
    vu0_q at;
} Spot;

typedef struct {
    u8 pad00[3];
    u8 f3;
    s32 spot;
    u8 pad08[0xC];
    s32 f14;
    s32 scene;
    s32 timer;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
    u8 pad3C[4];
    vu0_q pos;
    vu0_q turn;
    u8 joint[0x60];
} Vars;

typedef struct {
    u8 pad00[0x10];
    s32 f10;
} Class;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[3];
    Class *class_;
    u8 pad28[9];
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u8 pad36[0x31];
    u8 mode;
    u8 pad68;
    u8 f69;
    u8 pad6A[0x2E];
    s32 f98;
    u8 pad9C[0x10];
    Vars *vars;
    u8 padB0[0xE];
    u8 flags;
    u8 padBF[0x31];
    vu0_q turn;
} Moby;

typedef struct {
    u8 pad000[0x1A4];
    s32 buttons;
} Pad;

typedef struct {
    u8 pad0000[0xA0];
    vu0_q pos;
    u8 pad00B0[0x30A];
    s16 f3BA;
    u8 pad03BC[0x2210];
    s32 state;
    u8 pad25D0[0x850];
    f32 health;
    u8 pad2E24[0xDC];
    Pad *pad;
} Hero;

typedef struct {
    s32 kind;
    u8 pad04[0x18];
} Slot;

typedef struct {
    u8 pad0[9];
    u8 tries;
    u8 padA[2];
} Entry;

typedef struct {
    Entry entries[64];
    u8 flags;
    u8 pad301[3];
} Row;

typedef struct {
    s32 (*f0)();
    s32 (*f4)();
    s32 f8[3];
    s32 (*f14)();
} Hook;

typedef struct {
    u8 pad00[0x14];
    s32 f14;
} Info;

typedef struct {
    u8 pad00[0x1D0];
    Moby *members[4];
} Squad;

typedef struct {
    u8 on;
} Flag;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Shown;

typedef struct {
    s32 f0;
    s32 f4;
} Pair;

extern u32 tip_seen_bits[];
extern Row level_progress[];
extern u8 D_0021DD2C;
extern s32 game_state;
extern s32 game_frame_count;
extern s32 current_level;
extern Shown D_0021DE20;
extern s32 D_0021E814;
extern s32 D_0021E824;
extern s32 D_0021E828;
extern Moby *D_0021EBD0;
extern Pair current_mission;
extern u8 D_0021EBF0;
extern u8 D_00220B60;
extern u8 D_00220B61;
s32 D_00222780 = -1;
extern Pair D_00222A70;
extern Places level_cuboids;
extern s32 D_0024AEF0[];
extern s32 D_00269940[];
extern Hero *hero_pointers[];
extern Slot D_003B6F78[];

extern s32 timer_tick(s32 *);
extern void func_0045C598(s32, s32, void *);
extern void func_0045CA60(s32, s32, s32);
extern void func_0045D108(void);
extern s32 challenge_pick_next(void);
extern Hook *class_vtable_get(s32, s32, s32);
extern s32 func_00472518(void *, s32, s32);
extern void moby_set_state(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern void moby_wobble(Moby *, f32 *, f32 *, f32, f32, f32);
extern s32 func_0047B7F8(s32, s32, s32);
extern Squad *func_0047D4E8(void);
extern void sound_stop_by_index(s32, Moby *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void hero_teleport(Hero *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32);
extern s32 func_0053F550(Hero *);
extern Info *func_0054A998(s32);
extern s32 func_0054AB08(s32, s32);
extern s32 func_L00_005A00F8(void);
extern void func_L00_005B2E18(void);
extern void chunk_switch(s32, s32);
extern void func_L00_005EE7E8(Moby *, f32 *, f32 *, f32, f32, f32);
extern void func_L00_0061E5D0(Moby *, s32, s32);
extern s32 func_L00_0061E6C0(s32);
extern void func_L00_0061E6E0(s32, s32);
extern s32 func_L00_0061E700(s32);
extern void func_L00_0061E888(Moby *, s32, s32);
extern void func_L00_00753168(s32);
extern s32 func_L01_005118B8(Moby *);
extern s32 func_L01_00511B50(Moby *);
extern void func_L01_00512928(void);
extern void func_L01_00512948(void);
extern void func_L01_00512A80(Moby *);
extern void func_L01_00591C70(Moby *, s32);
extern s32 func_L01_00593D50(Moby *, f32, f32, f32);
extern void joint_layer_update(Moby *, void *, s32, f32, f32);
extern void water_start_ripple_patch(s32, s32);
extern void func_L01_005D73D0(s32, s32);
extern s32 func_L01_00626740(s32, Moby *);

/* Whether the state has just been entered; marks it as seen. */
static inline s32 enter_state(Moby *moby) {
    s32 first = (moby->flags ^ 1) & 1;

    if (first != 0) {
        moby->flags |= 1;
        return 1;
    }
    return 0;
}

/* Whether the station is shown. */
static inline u8 is_shown(Moby *moby) {
    Flag shown;

    shown.on = (moby->f34 & 1) == 0;
    return shown.on;
}

/* Whether a mission has been done. */
static inline u8 is_done(u32 mission) {
    return (tip_seen_bits[mission >> 5] & (1 << (mission & 0x1F))) != 0;
}

/* The saved progress of the current mission. */
static inline Entry *current_entry(void) {
    return (Entry *)(current_mission.f0 * sizeof(Entry) + (current_level - 1) % 20 * sizeof(Row) + (u8 *)level_progress);
}

/* Whether a mission has not been tried yet. */
static inline s32 is_untried(Entry *entry) {
    return entry->tries == 0;
}

/* Whether a flag of a world is set. */
static inline s32 is_set(s32 flags, s32 bit) {
    return (flags >> bit) & 1;
}

/* A place of the level. */
static inline Cuboid *cuboid_at(s32 index) {
    return &level_cuboids.cuboids[index];
}

/* Puts every hero in front of a place, on the ground there. */
static inline void place_heroes(Cuboid *place) {
    Spot spot;
    Hero *hero;
    s32 i;

    for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
        if (hero != 0) {
            vu0_q *at = &spot.at;
            f32 z;

            spot.at = place->pos;
            spot.at = vu0_add_xyz(spot.at, vu0_scale_xyz(place->ahead, vu0_lit_x(2.0f)));
            z = collision_ground_height(spot.at, 0, 0, 0.5f, 32.0f);
            spot.at = vu0_set_z(spot.at, vu0_float_x(z));
            hero_teleport(hero, at, &place->turn, -1, 1, 1, 0, 1);
        }
    }
}

/* What a player's slot is for. */
static inline s32 slot_kind(s32 player) {
    Slot *slot = &D_003B6F78[player];

    return slot->kind;
}

/* Puts every hero at a place. */
static inline void put_heroes(Cuboid *place) {
    Hero *hero;
    s32 i;

    for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
        if (hero != 0) {
            hero_teleport(hero, &place->pos, &place->turn, -1, 1, 1, 0, 1);
        }
    }
}

/* Keeps every hero from using the station again for a second. */
static inline void delay_heroes(void) {
    Hero *hero;
    s32 i;

    for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
        if (hero != 0) {
            water_start_ripple_patch(i, 60);
            hero->f3BA = 60;
        }
    }
}

/* Hides the station and what is drawn with it. */
static inline void hide(Moby *moby) {
    D_00222A70.f0 = 0;
    D_00222A70.f4 = 0;
    moby->f31 = 0;
    moby->f34 |= 1;
    moby->f98 = 0;
}

/* Updates the station where missions are picked: waits for a hero to use it, starts its scenes and brings everybody back
 * to it after a mission. */
void func_L01_00510848(Moby *moby) {
    Vars *vars = moby->vars;

    func_L01_00593D50(moby, 32.0f, -1.0f, 0.0f);
    if (func_L01_005118B8(moby)) {
        return;
    }
    switch (moby->f69) {
    case 0:
        if (moby->state == 1 && is_shown(moby)) {
            moby_set_state(moby, 8, -1);
        }
        break;
    case 1:
        if (moby->state == 1 && (moby->f34 & 1)) {
            if (game_frame_count < 5) {
                moby->f34 &= 0xFFBE;
                moby_set_state(moby, 1, -1);
            } else {
                moby_set_state(moby, 5, -1);
            }
        }
        break;
    }
    if (moby->state == 1 && is_shown(moby) && !func_L01_00626740(1, moby)) {
        sound_play_moby(1, 4, moby);
    } else if (moby->state != 1 || (moby->f34 & 1)) {
        if (func_L01_00626740(1, moby)) {
            sound_stop_by_index(1, moby);
        }
    }
    switch (moby->state) {
    case 1: {
        Hero *hero;
        s32 i;

        if (is_shown(moby)) {
            func_L00_0061E888(moby, 14, -1);
        }
        if (moby->f34 & 1) {
            break;
        }
        if (enter_state(moby)) {
            vars->timer = 60;
            if (is_done(0x81) && D_0021DE20.f1 == 0) {
                D_0021DE20.f1 = 1;
            } else if (is_done(0x7F) && D_0021DE20.f2 == 0) {
                D_0021DE20.f2 = 1;
            } else if (is_done(0x7A) && D_0021DE20.f3 == 0) {
                D_0021DE20.f3 = 1;
            }
        }
        func_L01_00512A80(moby);
        if (challenge_pick_next() != -1) {
            func_L00_0061E5D0(moby, 0x11, -1);
        }
        if (timer_tick(&vars->timer)) {
            if (D_0021EBF0 != 0) {
                moby_set_state(moby, 9, -1);
            }
            if (is_done(0x7F) && D_0021DE20.f2 == 0) {
                D_0021DE20.f2 = 1;
            }
            for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
                if (hero != 0 && !(hero->health <= 0.0f) && hero->state != 0x39 && hero->state != 0x68 && hero->state != 0x6A &&
                    hero->state != 0x76 && hero->state != 0x7A && hero->state != 0x7B && hero->state != 0x7E &&
                    hero->state != 0x7F && hero->state != 0x94 && hero->state != 0x99 && !func_0053F550(hero) &&
                    !func_L00_005A00F8() && game_state != 2 && D_0021E814 != 2 && game_state != 1 && D_0021E814 != 1 &&
                    func_00472518(&hero->pos, vars->spot, 0)) {
                    func_0047B7F8(i, 11, 0x2559);
                    if ((hero->pad->buttons & 0x10) && slot_kind(i) == 11 && game_state != 2 && hero->f3BA == 0) {
                        moby_set_state(moby, 3, -1);
                        break;
                    }
                }
            }
            if (moby->state == 3) {
                delay_heroes();
            }
        }
        break;
    }
    case 3:
        func_0045D108();
        if (is_set(level_progress[13].flags, 3)) {
            D_00222780 = -1;
            func_0045C598(0x329B, 5, func_L01_00512928);
            moby_set_state(moby, 16, -1);
        } else {
            func_L00_0061E6E0(0, 0);
            moby_set_state(moby, 9, -1);
        }
        break;
    case 4:
        if (enter_state(moby)) {
            if (func_L00_0061E6C0(0) != 1) {
                func_L00_0061E6E0(0, 1);
            }
            place_heroes(cuboid_at(vars->f14));
        }
        moby_set_state(moby, 1, -1);
        break;
    case 5:
    case 6:
    case 7:
        if (enter_state(moby)) {
            Cuboid *place = 0;

            if (vars->f30 != -1 && is_done(0x81) && D_0021DE20.f1 == 0) {
                place = &level_cuboids.cuboids[vars->f30];
                D_0021DE20.f1 = 1;
            } else if (vars->f34 != -1 && is_done(0x7F) && D_0021DE20.f2 == 0) {
                place = &level_cuboids.cuboids[vars->f34];
                D_0021DE20.f2 = 1;
            } else if (vars->f38 != -1 && is_done(0x7A) && D_0021DE20.f3 == 0) {
                place = &level_cuboids.cuboids[vars->f38];
                D_0021DE20.f3 = 1;
            }
            if (place != 0) {
                place_heroes(place);
                moby_set_state(moby, 1, -1);
            } else {
                Hook *hook = class_vtable_get(0xF6E, 0, 8);

                if (hook != 0 && hook->f0 != 0) {
                    vars->scene = hook->f0(0x8C, 1, 0, 0, 0, -1);
                }
            }
        } else {
            Hook *hook;

            D_00220B60 = 0;
            if (game_state == 2) {
                hide(moby);
            }
            hook = class_vtable_get(0xF6E, 0x14, 8);
            if (vars->scene == 0 || (hook != 0 && hook->f4 != 0 && hook->f4(vars->scene))) {
                moby->f31 = 1;
                moby->f34 &= 0xFFFE;
                moby->f98 = moby->class_->f10;
                func_L00_00753168(0);
                if (moby->state == 6) {
                    moby_set_state(moby, 4, -1);
                } else {
                    moby_set_state(moby, 1, -1);
                }
            }
        }
        break;
    case 8:
    case 9:
    case 10:
        if (enter_state(moby)) {
            Hook *hook = class_vtable_get(0xF6E, 0, 8);

            if (hook != 0 && hook->f0 != 0) {
                if (moby->state != 10) {
                    vars->scene = hook->f0(!is_done(0x93) ? 0x93 : 0x8D, 1, 0, 0, 0, -1);
                } else {
                    vars->scene = hook->f0(0x92, 1, 0, 0, 0, -1);
                }
            }
        } else {
            Hook *hook;

            if (game_state == 2) {
                hide(moby);
            }
            hook = class_vtable_get(0xF6E, 0x14, 8);
            if (vars->scene == 0 || (hook != 0 && hook->f4 != 0 && hook->f4(vars->scene))) {
                moby->f31 = 0;
                moby->f34 |= 1;
                moby->f98 = 0;
                if (moby->state == 9) {
                    func_L00_005B2E18();
                    func_L00_00753168(0);
                    moby_set_state(moby, 11, -1);
                } else if (moby->state == 10) {
                    Entry *entry = current_entry();

                    if (entry->tries < 0xFF) {
                        entry->tries++;
                    }
                    func_0045CA60(D_0021E824 == 0 && D_0021E828 == 1 ? 0x23 : 0xF, 1, -1);
                } else {
                    moby_set_state(moby, 1, -1);
                }
            }
        }
        break;
    case 11:
        if (enter_state(moby)) {
            D_00220B60 = 1;
            func_L00_005B2E18();
            if (D_0021EBF0 != 0) {
                Flag first;

                first.on = 0;
                moby_set_state(D_0021EBD0, 16, -1);
                D_0021EBF0 = 0;
                if (func_0054A998(func_0054AB08(current_level, current_mission.f0))->f14 == 0) {
                    first.on = is_untried(current_entry());
                }
                D_00220B61 = first.on;
                moby_set_state(moby, 18, -1);
                break;
            }
            if (challenge_pick_next() != -1) {
                current_mission.f4 = 1;
                D_00220B61 = 1;
                moby_set_state(moby, 18, -1);
                break;
            }
            D_00220B61 = 0;
            if (vars->f3 == 0) {
                moby_set_state(moby, 14, -1);
                break;
            }
            func_L01_00591C70(moby, 0);
        }
        if (moby->mode == 7) {
            moby_set_state(moby, 14, -1);
        }
        break;
    case 12:
        moby_set_state(moby, 6, -1);
        break;
    case 13:
        if (enter_state(moby)) {
            if (vars->f3 == 0 || challenge_pick_next() != -1) {
                moby_set_state(moby, 14, -1);
                break;
            }
            func_L01_00591C70(moby, 4);
        }
        D_0024AEF0[0] = 1;
        if (func_L00_0061E6C0(0)) {
            func_L00_0061E6E0(0, 0);
        }
        if (moby->mode == 7) {
            moby_set_state(moby, 14, -1);
        }
        break;
    case 14:
        if (enter_state(moby)) {
            func_L01_005D73D0(0, 14);
        }
        if (D_0021DD2C != 0) {
            moby_set_state(moby, 15, -1);
            break;
        }
        D_0024AEF0[0] = 1;
        if (func_L00_0061E700(0) != 14 && current_mission.f4 == 0) {
            Hook *hook = class_vtable_get(0x20A3, 0x10, 0x1C);
            s32 i;

            if (hook != 0 && hook->f14 != 0 && (hook->f14() || current_mission.f0 >= 8)) {
                break;
            }
            func_L00_005B2E18();
            moby->pos = vars->pos;
            moby->turn = vars->turn;
            put_heroes(cuboid_at(vars->spot));
            for (i = 0; i < 4; i++) {
                Moby *member = func_0047D4E8()->members[i];

                if (member != 0) {
                    member->f31 = 1;
                    member->f34 &= 0xFFFC;
                }
            }
            chunk_switch(0, 0);
            if (D_00269940[0] == 0) {
                moby_set_state(moby, 12, -1);
            }
        }
        break;
    case 15:
        if (game_state == 0 && D_0021E814 == -2 && D_0021DD2C == 0) {
            moby_set_state(moby, 14, -1);
        }
        break;
    case 16:
        if (D_00222780 == 2) {
            func_0045C598(0x354E, 3, func_L01_00512948);
            moby_set_state(moby, 17, -1);
        } else if (D_00222780 == 1) {
            func_L00_0061E6E0(0, 0);
            moby_set_state(moby, 9, -1);
        } else if (D_00222780 == 0) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 17:
        if (D_00222780 == 1) {
            func_L00_0061E6E0(0, 0);
            moby_set_state(moby, 10, -1);
        } else if (D_00222780 == 0) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 18:
        func_L00_005B2E18();
        break;
    }
    if (!func_L01_00511B50(moby)) {
        func_L00_005EE7E8(moby, &vars->f20, &vars->f24, 0.05f, 0.043633234f, vu0_lane_z(vars->pos));
        moby_wobble(moby, &vars->f28, &vars->f2C, 0.05235988f, 0.0058177644f, 0.008726647f);
    }
    joint_layer_update(moby, vars->joint, 0, 0.0001f, 0.0001f);
}
