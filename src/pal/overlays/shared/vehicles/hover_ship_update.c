/* PAL counterpart of func_L05_0046A0A0. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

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
extern void func_00474368(u8 *object, s32 new_state, s32 param);
extern void moby_delete_pal(void *);
extern void hover_ship_init(void *);
extern void camera_end_scripted_mode(s32, s32);
extern void callback_list_append_pal(void *, void *, s32);
extern void vehicle_draw_effects_ntsc(void);
extern void vehicle_spawn_hover_dust(void *);
extern void timer_tick_byte(u8*);
extern s32 func_L00_005A1078(void);
extern void overlay_open_with_callback(s32, s32, void *);
extern void func_L02_004C3F68(void);
extern void vehicle_update_sounds(void *);
extern void *local_hero_get_pal(s32);
extern void message_request_after_delay(s32, s32, s32, s32);
extern s32 mission_hint_request(s16 a0, s16 a1, s32 a2);
extern void message_request_once_pal();
extern s32 hud_icon_feed_push_level(s32);
extern s32 text_get(s32 arg0);
extern void recent_weapons_try_add_level(s32, s32, s32);
extern s32 D_L05_00222ABC;
extern s32 D_L05_00222AC4;
extern s32 D_L05_00222AC8;
extern s32 D_00221878;
s32 D_0022187C = 1;
extern s32 D_L05_0022299C;
extern u8 local_is_host[];
extern u8 D_00171DBD[];
extern s32 game_state;
extern s32 current_level;
extern s32 current_challenge_id;
extern s32 D_0021EFC0;
extern s32 is_multiplayer_l05, local_play_mode_l05;
extern u32 play_time_frames;
extern u8 *D_L05_00363038[];
extern Stat message_records[];

static inline void stat_add(s32 id) {
    Stat *s = &message_records[id];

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
        func_00474368((u8 *)moby, 1, -1);
    }
    if (v->f8B != 0) {
        moby_delete_pal(moby);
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
                    if (D_L05_00222ABC != 0) {
                        D_L05_00222AC8 = 2;
                    }
                    D_L05_00222AC4 = 0;
                    camera_end_scripted_mode(v->camera_index, 0);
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
            callback_list_append_pal(&D_L05_0022299C, vehicle_draw_effects_ntsc, (s32)moby);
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
        timer_tick_byte(v->f1F0);
        break;
    }
    if (func_L00_005A1078() == 0 && game_state != 2 && is_multiplayer_l05 != 1 && body != 0 && body->driver != 0) {
        if (message_records[1776].count == 0) {
            if (message_records[1776].time == 0) {
                if (message_records[1776].time < play_time_frames) {
                    message_records[1776].time = play_time_frames;
                }
            } else if (play_time_frames - message_records[1776].time >= 0x1A) {
                if (message_records[1776].time < play_time_frames) {
                    message_records[1776].time = play_time_frames;
                }
                D_0021EFC0 = 1;
                if (is_multiplayer_l05 == 0 && local_play_mode_l05 == 1) {
                    overlay_open_with_callback(0x3272, 2, func_L02_004C3F68);
                } else {
                    overlay_open_with_callback(0x3271, 2, func_L02_004C3F68);
                }
                stat_add(1776);
                m = D_L05_00363038[0];
                for (i = 0; i < 10;) {
                    if (m != 0) {
                        *(s16 *)(m + 0x3BA) = 0x19;
                    }
                    i++;
                    m = D_L05_00363038[i];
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
            if (D_L05_00222ABC != 0) {
                if (D_00221878 != 0) {
                    D_L05_00222AC8 = 2;
                } else if (D_0022187C != 0) {
                    D_L05_00222AC8 = 2;
                    D_L05_00222AC4 = 2;
                } else {
                    D_L05_00222AC8 = 0;
                }
            }
        }
        if (body->gunner != 0 && body->gunner->f266D != 0) {
            if (D_L05_00222ABC != 0) {
                if (D_00221878 != 0) {
                    D_L05_00222AC8 = 2;
                } else if (D_0022187C != 0) {
                    D_L05_00222AC8 = 2;
                    D_L05_00222AC4 = 2;
                } else {
                    D_L05_00222AC8 = 0;
                }
            }
        }
    }
    if (v->f1F2 != 0) {
        locked_hero = local_hero_get_pal(v->f1F2 - 1);
        if (locked_hero != 0 && locked_hero->f25D4 != 0x14 && (locked_hero->f2F0 != 0 || (locked_hero->vehicle != 0 && locked_hero->vehicle != v->body))) {
            v->f1F2 = 0;
            if (D_L05_00222ABC != 0) {
                D_L05_00222AC8 = 2;
            }
            D_L05_00222AC4 = 0;
        } else {
            if (D_L05_00222ABC != 0) {
                if (D_00221878 != 0) {
                    D_L05_00222AC8 = 2;
                } else if (D_0022187C != 0) {
                    D_L05_00222AC8 = 2;
                    D_L05_00222AC4 = 2;
                } else {
                    D_L05_00222AC8 = 0;
                }
            }
        }
    }
    if (is_multiplayer_l05 == 0 && local_play_mode_l05 == 0) {
        if (body == 0) {
            return;
        }
        if (current_level == 0xB && current_challenge_id == 2) {
            if (body->driver != 0) {
                v->f1DE = 0;
            } else if (v->f1DE != 0) {
                message_request_after_delay(0x2828, 0x1A8, 0x5DC, 2);
            }
            if (body->driver != 0) {
                if (v->warning_frames < 0x32) {
                    v->warning_frames++;
                    if (v->warning_frames == 0x32) {
                        mission_hint_request(0x2829, 0x1A9, 2);
                    }
                }
            }
        }
    }
    if (body != 0 && (driver = body->driver) != 0 && v->health_copy < (f32)(v->max_health / 2)) {
        if (is_multiplayer_l05 != 1) {
            message_request_once_pal(0x2FA0, 0x675, 2);
        } else if (D_00171DBD[0] != 0 && v->health_copy > 0.0f && driver->f266D != 0) {
            if (hud_icon_feed_push_level(driver->methods->get_view_index(driver)) & 0x20) {
                if (message_records[2015].count == 0) {
                    recent_weapons_try_add_level(driver->methods->get_view_index(driver), text_get(0x339B), 0x96);
                    if (message_records[2015].count < 0xFFFF) {
                        message_records[2015].count++;
                    }
                }
            }
        }
    }
}
