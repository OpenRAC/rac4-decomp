#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;

typedef struct Vt {
    u8 pad0[0x4C];
    s32 (*get_view_index)(void *);
} Vt;

typedef struct Actor {
    u8 pad0[0x14];
    Vt *methods;
    u8 pad18[0x266D - 0x18];
    u8 f266D;
} Actor;

typedef struct Ride {
    u8 pad0[0x278];
    f32 f278;
    u8 pad27C[0x2B8 - 0x27C];
    Actor *driver;
    Actor *gunner;
    u8 pad2C0[0x2D8 - 0x2C0];
    u32 flags;
    u8 pad2DC[0x2E8 - 0x2DC];
    f32 health;
    u8 pad2EC[0x308 - 0x2EC];
    s32 f308;
} Ride;

typedef struct Vars {
    u8 pad0[0x50];
    f32 health_copy;
    s32 max_health;
    u8 pad58[0x8B - 0x58];
    u8 f8B;
    u8 pad8C[0x170 - 0x8C];
    Ride *body;
    u8 pad174[0x1D5 - 0x174];
    u8 f1D5;
    u8 pad1D6[0x1DC - 0x1D6];
    u8 f1DC;
    u8 pad1DD;
    u8 f1DE;
    u8 warning_frames;
    u8 pad1E0[0x1F0 - 0x1E0];
    u8 f1F0[2];
    u8 f1F2;
    u8 pad1F3[0x22C - 0x1F3];
    f32 f22C;
    u8 pad230[0x264 - 0x230];
    u8 camera_index;
} Vars;

typedef struct Obj {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x34 - 0x21];
    u8 f34;
    u8 pad35[0xAC - 0x35];
    Vars *pvars;
} Obj;

typedef struct Found {
    u8 pad0[0x2F0];
    s32 f2F0;
    u8 pad2F4[0x25D4 - 0x2F4];
    s32 f25D4;
    u8 pad25D8[0x2EF4 - 0x25D8];
    void *vehicle;
} Found;

typedef struct Stat {
    u16 count;
    u16 pad2;
    u32 time;
    u32 mask;
} Stat;

extern s32 vehicle_assign_seats(Type1 *arg0, s32 arg1, s32 arg2);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern void func_L00_005DD4A0(void *);
extern void hover_ship_init(void *);
extern void func_L01_00520C50(s32, s32);
extern void func_L00_005B0038(void *, void *, s32);
extern void vehicle_draw_effects(void);
extern void vehicle_spawn_hover_dust(void *);
extern void func_L00_005BCA18(u8*);
extern s32 func_L00_005A00F8(void);
extern void func_L00_005C8308(s32, s32, void *);
extern void func_0046A060(void);
extern void vehicle_update_sounds(void *);
extern void *func_0063BE80(s32);
extern void func_L00_005C99D8(s32, s32, s32, s32);
extern s32 mission_hint_request(s16 a0, s16 a1, s32 a2);
extern void func_L00_005C97D8();
extern s32 func_005ADC50(s32);
extern s32 func_L00_005C9F50(s32 arg0);
extern void func_005AD9A0(s32, s32, s32);

extern s32 D_002229BC;
extern s32 D_002229C4;
extern s32 D_002229C8;
extern s32 D_002217C8;
s32 D_002217CC = 1;
extern s32 draw_callbacks;
extern u8 local_is_host[];
extern u8 D_00171D3D[];
extern s32 game_state;
extern s32 current_level;
extern s32 current_challenge_id;
extern s32 D_0021EF20;
extern s32 is_multiplayer, local_play_mode;
extern u32 play_time_frames;
extern u8 *hero_list[];
extern Stat message_records_short[];

static inline void stat_add(s32 id) {
    Stat *s = &message_records_short[id];

    if (s->count < 0xFFFF) {
        s->count++;
    }
    if (play_time_frames > s->time) {
        s->time = play_time_frames;
    }
    s->mask = s->mask | (1 << ((current_level - 1) % 20)) | 0x80000000;
}

/* Per-frame update of a two-seat vehicle: runs its state, sounds, seat camera flags and lock-on
   holder, counts first-time and low-health events, and shows the matching messages. */
void hover_ship_update(Obj *moby) {
    Vars *v = moby->pvars;
    Ride *body;
    s32 x;
    Found *locked_hero;
    Actor *driver;
    s32 i;
    u8 *m;

    if (moby->state == 2) {
        x = 0;
        if (v->f1DC == 0xFF || v->f1D5 == 0xFF) {
            x = 1;
        }
        if (vehicle_assign_seats((Type1 *)moby, x, 0) == 0) {
            return;
        }
        moby_set_state_level((u8 *)moby, 1, -1);
    }
    if (v->f8B != 0) {
        func_L00_005DD4A0(moby);
        return;
    }
    body = v->body;
    if (body != 0) {
        v->health_copy = body->health;
    }
    switch (moby->state) {
    case 0:
        hover_ship_init(moby);
        break;
    case 1:
        if (body->gunner == 0) {
            if (v->camera_index != 0x40) {
                if (v->camera_index != 0x7F) {
                    if (D_002229BC != 0) {
                        D_002229C8 = 2;
                    }
                    D_002229C4 = 0;
                    func_L01_00520C50(v->camera_index, 0);
                }
                v->camera_index = 0x40;
                if (body->driver == 0) {
                    body->flags &= 0xFFFFFFF7;
                    if (local_is_host[0] != 0) {
                        body->flags |= 6;
                    } else {
                        body->flags |= 0x20;
                    }
                }
            }
        }
        if ((moby->f34 ^ 1) & 1) {
            func_L00_005B0038(&draw_callbacks, vehicle_draw_effects, (s32)moby);
            if (v->f22C == -1.0f) {
                f32 d;
                /* do-while(0), twice: gives the constant a register of its own, as retail has it. */
                do {
                    do {
                        d = 2.5f;
                    } while (0);
                } while (0);
                v->f22C = body->f278 - d;
            }
            if (v->f22C > 0.0f) {
                vehicle_spawn_hover_dust(moby);
            }
        }
        func_L00_005BCA18(v->f1F0);
        break;
    }
    if (func_L00_005A00F8() == 0 && game_state != 2 && is_multiplayer != 1 && body != 0 && body->driver != 0) {
        if (message_records_short[1776].count == 0) {
            if (message_records_short[1776].time == 0) {
                if (message_records_short[1776].time < play_time_frames) {
                    message_records_short[1776].time = play_time_frames;
                }
            } else if (play_time_frames - message_records_short[1776].time >= 0x1F) {
                if (message_records_short[1776].time < play_time_frames) {
                    message_records_short[1776].time = play_time_frames;
                }
                D_0021EF20 = 1;
                if (is_multiplayer == 0 && local_play_mode == 1) {
                    func_L00_005C8308(0x3272, 2, func_0046A060);
                } else {
                    func_L00_005C8308(0x3271, 2, func_0046A060);
                }
                stat_add(1776);
                m = hero_list[0];
                for (i = 0; i < 10;) {
                    if (m != 0) {
                        *(s16 *)(m + 0x3BA) = 0x1E;
                    }
                    i++;
                    m = hero_list[i];
                }
            }
        }
    }
    vehicle_update_sounds(moby);
    if (body != 0) {
        if (body->f308 != 0) {
            v->f1F2 = body->f308;
            body->f308 = 0;
        }
        if (body->driver != 0 && body->driver->f266D != 0) {
            if (D_002229BC != 0) {
                if (D_002217C8 != 0) {
                    D_002229C8 = 2;
                } else if (D_002217CC != 0) {
                    D_002229C8 = 2;
                    D_002229C4 = 2;
                } else {
                    D_002229C8 = 0;
                }
            }
        }
        if (body->gunner != 0 && body->gunner->f266D != 0) {
            if (D_002229BC != 0) {
                if (D_002217C8 != 0) {
                    D_002229C8 = 2;
                } else if (D_002217CC != 0) {
                    D_002229C8 = 2;
                    D_002229C4 = 2;
                } else {
                    D_002229C8 = 0;
                }
            }
        }
    }
    if (v->f1F2 != 0) {
        locked_hero = func_0063BE80(v->f1F2 - 1);
        if (locked_hero != 0 && locked_hero->f25D4 != 0x14 && (locked_hero->f2F0 != 0 || (locked_hero->vehicle != 0 && locked_hero->vehicle != v->body))) {
            v->f1F2 = 0;
            if (D_002229BC != 0) {
                D_002229C8 = 2;
            }
            D_002229C4 = 0;
        } else {
            if (D_002229BC != 0) {
                if (D_002217C8 != 0) {
                    D_002229C8 = 2;
                } else if (D_002217CC != 0) {
                    D_002229C8 = 2;
                    D_002229C4 = 2;
                } else {
                    D_002229C8 = 0;
                }
            }
        }
    }
    if (is_multiplayer == 0 && local_play_mode == 0) {
        if (body == 0) {
            return;
        }
        if (current_level == 0xB && current_challenge_id == 2) {
            if (body->driver != 0) {
                v->f1DE = 0;
            } else if (v->f1DE != 0) {
                func_L00_005C99D8(0x2828, 0x1A8, 0x708, 2);
            }
            if (body->driver != 0) {
                if (v->warning_frames < 0x3C) {
                    v->warning_frames++;
                    if (v->warning_frames == 0x3C) {
                        mission_hint_request(0x2829, 0x1A9, 2);
                    }
                }
            }
        }
    }
    if (body != 0 && (driver = body->driver) != 0 && v->health_copy < (f32)(v->max_health / 2)) {
        if (is_multiplayer != 1) {
            func_L00_005C97D8(0x2FA0, 0x675, 2);
        } else if (D_00171D3D[0] != 0 && v->health_copy > 0.0f && driver->f266D != 0) {
            if (func_005ADC50(driver->methods->get_view_index(driver)) & 0x20) {
                if (message_records_short[2015].count == 0) {
                    func_005AD9A0(driver->methods->get_view_index(driver), func_L00_005C9F50(0x339B), 0xB4);
                    if (message_records_short[2015].count < 0xFFFF) {
                        message_records_short[2015].count++;
                    }
                }
            }
        }
    }
}
