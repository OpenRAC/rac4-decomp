/* cflags: -G16 -ffast-math @divpad -mvu0-use-vf0-vf4 -fno-thread-jumps */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x3C];
    void (*f3C)(Hero *, s32, s32, s32, s32);
    u8 pad40[0x4C - 0x40];
    s32 (*player_index)(Hero *);
} HeroMethods;

typedef struct {
    u8 pad0[0x10C];
    f32 f10C;
    u8 pad110[0x134 - 0x110];
    f32 f134;
    u8 pad138[0x13C - 0x138];
    f32 f13C;
} PadState;

typedef struct {
    u8 pad0[0x64];
    u8 f64;
    u8 f65;
} HeroMark;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *methods;
    u8 pad18[0x20 - 0x18];
    vu0_q f20;
    u8 pad30[0xA0 - 0x30];
    vu0_q position;
    u8 padB0[0x5F0 - 0xB0];
    Moby *auto_aim_target;
    u8 pad5F4[0x1848 - 0x5F4];
    Moby *gun_target;
    u8 pad184C[0x19FC - 0x184C];
    Moby *lock_target;
    u8 pad1A00[0x1A20 - 0x1A00];
    f32 lock_progress;
    u8 pad1A24[0x1A50 - 0x1A24];
    u16 view_flags;
    u8 pad1A52[0x1A90 - 0x1A52];
    f32 aim_distance;
    u8 pad1A94[0x1B08 - 0x1A94];
    f32 aim_marker_pulse_phase;
    s32 aim_marker_fade_frames;
    u8 pad1B10[0x2314 - 0x1B10];
    s32 weapon_equip_state;
    u8 pad2318[0x25CC - 0x2318];
    s32 state;
    u8 pad25D0[0x265A - 0x25D0];
    u8 is_firing;
    u8 pad265B[0x2665 - 0x265B];
    u8 f2665;
    u8 pad2666[0x266D - 0x2666];
    u8 is_local;
    u8 pad266E[0x2ECE - 0x266E];
    u8 crouch_throwing;
    u8 pad2ECF;
    u8 crouch_kept;
    u8 pad2ED1[0x2EF0 - 0x2ED1];
    HeroMark *moby;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    PadState *pad;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 player_index;
};

typedef struct {
    s16 was_scoped;
    s16 f2;
    f32 f4;
    f32 wide_angle;
    f32 zoom_angle;
    u8 pad10[0x2D - 0x10];
    u8 f2D;
    s16 f2E;
    s32 f30;
    u8 pad34[0x37 - 0x34];
    u8 f37;
    u8 pad38[0x40 - 0x38];
    Hero *hero;
    u8 pad44[0x60 - 0x44];
    u8 shown;
} ScopedRiflePvars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[2];
    u8 alpha;
    u8 pad24[0x31 - 0x24];
    u8 f31;
    u8 pad32[2];
    u16 mode_flags;
    u8 pad36[0x48 - 0x36];
    s32 f48;
    u8 pad4C[0x54 - 0x4C];
    u8 anim_id;
    u8 anim_flags;
    u8 pad56[0xAC - 0x56];
    ScopedRiflePvars *pvars;
};

typedef struct {
    u8 pad0[0x86];
    s16 mode_id;
} View;

typedef struct {
    u8 pad0[0x50];
    View *f50;
    u8 pad54[0x470 - 0x54];
} PlayerCameraRecord;

f32 D_00220FC0[4] = {0.03f, 0.03f, 0.03f, 0.03f};
f32 D_00220FD0[4] = {0.4f, 0.4f, 0.4f, 0.4f};
f32 D_00220FF0[4] = {0.0261799395f, 0.0261799395f, 0.0261799395f, 0.0261799395f};
extern f32 D_00222880[4];
extern f32 D_00222890[4];
extern f32 D_002228A0[4];
extern s32 current_level;
extern s32 multiplayer_match_mode;
extern s32 D_0021EC14;
extern u16 scoped_rifle_hint_record[];
extern u8 D_00220643;
extern u8 D_00220648[4];
extern s32 D_0024AEF0[];
typedef struct {
    u8 pad0[0xA8];
    u8 fA8[4];
} GameSettings;

extern GameSettings game_settings;
extern PlayerCameraRecord cameras[];
extern Hero *hero_pointers[];

extern s32 message_request_once_after_delay(s32, s32, s32, s32);
extern void moby_set_anim_flags(Moby *, s32, s32, s32, f32);
extern void scoped_rifle_release_scope(Moby *, Hero *, ScopedRiflePvars *);
extern void scoped_rifle_update_aim(Moby *, Hero *);
extern s32 func_00525190(Hero *);
extern u32 hud_pulse_color(f32 *, s32 *, s32, f32);
extern void target_marker_add(s32, Moby *, u32, const vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void hero_find_moby_owner(Moby *, Hero **);
extern void scoped_rifle_init(Moby *, Hero *);
extern s32 hero_peek_weapon_event(Hero *, s32, s32, s32);
extern s32 hero_weapon_is_usable(Hero *, s32);
extern s32 moby_marker_add_level(s32);
extern void water_start_ripple_patch(s32, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void sound_stop_moby_voices(Moby *, s32);
extern void camera_set_fov(s32, s32, s32, f32, f32, f32, f32);
extern void lod_set_distances_for_zoom(s32);
extern void scoped_rifle_restore_view_angles(Hero *, s32);
extern void scoped_rifle_sight_beam_queue_draw(Moby *);
extern s32 hero_take_weapon_message(Hero *, s32, s32, u8 *);
extern void scoped_rifle_aim_and_fire(Moby *, Hero *, u8 *);
extern void scoped_rifle_play_release_sound(Moby *);
extern void scoped_rifle_stop_rumble(ScopedRiflePvars *, PadState *);
extern s32 timer_tick_seconds(f32 *);
extern void scoped_rifle_update_muzzle_light(Moby *, Hero *);

/* Whether there is a hero and the word at +0x2314 is 3. */
static inline s32 is_out(Hero *hero) {
    s32 out = 0;

    if (hero != 0) {
        out = hero->weapon_equip_state == 3;
    }
    return out;
}

/* Whether there is a hero in state 0x1D. */
static inline s32 is_busy(Hero *hero) {
    s32 busy = 0;

    if (hero != 0) {
        busy = hero->state == 0x1D;
    }
    return busy;
}

/* Whether the hero is in state 1 or 0x1D, or one of two aim bytes is set. */
static inline s32 is_aiming(Hero *hero) {
    s32 aiming = 0;

    if (hero->state == 1 || hero->state == 0x1D || hero->crouch_throwing != 0 || hero->crouch_kept != 0) {
        aiming = 1;
    }
    return aiming;
}

/* The zoom angle after a step of the pad's zoom, faster when the game mode is 1. */
static inline f32 turned(f32 angle, f32 zoom) {
    f32 rate = 0.15f;

    if (multiplayer_match_mode != 1) {
        rate = 0.02f;
    }
    angle -= zoom * rate;
    return angle;
}

/* Updates the scoped rifle of a hero: the marker on its target, the zoom from the pad, the scope's sounds and spread, and firing. */
void scoped_rifle_update(Moby *moby) {
    vu0_q scratch[3];
    vu0_q delta;
    u8 shot[0x50];
    ScopedRiflePvars *vars;
    Hero *hero;
    u8 shown;

    if (current_level != 1 && multiplayer_match_mode != 1 && scoped_rifle_hint_record[0] == 0) {
        message_request_once_after_delay(0x2F88, 0x65E, 0x28, 2);
        message_request_once_after_delay(0x2F2C, 0x611, 0x28, 2);
    }
    vars = moby->pvars;
    hero = vars->hero;
    shown = 0;
    if (moby->f31 != 0 && (f32)moby->alpha > 20.0f) {
        shown = 1;
    }
    vars->shown = shown;
    if (moby->anim_flags & 2) {
        if (moby->anim_id != 1) {
            moby_set_anim_flags(moby, 1, 2, 0, 0.0f);
        } else if (multiplayer_match_mode == 1) {
            moby->f48 = 0;
        }
    }
    if ((u8)is_out(hero)) {
        scoped_rifle_release_scope(moby, hero, vars);
        return;
    }
    if ((u8)is_busy(hero) && moby->state != 0) {
        scoped_rifle_update_aim(moby, hero);
    } else if (hero != 0) {
        if (func_00525190(hero) != 0) {
            Moby *target = hero->lock_target;
            s32 ahead = 0;
            u32 color;
            PlayerCameraRecord *slots;

            if (target != 0 && target->state != 0xFE && target->state != 0xFD && (target->mode_flags & 0x1000) && hero->lock_progress >= 1.0f) {
                delta = vu0_sub_xyz(target->position, hero->position);
                scratch[0] = vu0_dot_xyz(delta, hero->f20);
                ahead = 0.0f <= vu0_read_x(scratch[0]);
            }
            color = hud_pulse_color(&hero->aim_marker_pulse_phase, &hero->aim_marker_fade_frames, ahead, 150.0f);
            if (multiplayer_match_mode != 1) {
                slots = cameras;
                if (slots[hero->methods->player_index(hero)].f50->mode_id != 23 && slots[hero->methods->player_index(hero)].f50->mode_id != 19 && slots[hero->methods->player_index(hero)].f50->mode_id != 20 && hero->is_local != 0) {
                    target_marker_add(hero->methods->player_index(hero), moby, color, 0, 3, -1, 4, 0.75f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
                }
            }
        }
        if (hero != 0 && hero->is_local != 0) {
            D_0024AEF0[0] = 0;
        }
    }

    switch (moby->state) {
    case 0:
        hero_find_moby_owner(moby, &vars->hero);
        hero = vars->hero;
        scoped_rifle_init(moby, hero);
        break;
    case 1: {
        f32 zoom, ratio;
        s32 i, action;

        if (D_00220643 != 0 && hero != 0 && hero->is_local == 0 && hero_peek_weapon_event(hero, 0, 1, 0) == 0 && hero_weapon_is_usable(hero, 0) == 0) {
            D_00220648[3] = 1;
            return;
        }
        if (hero->state == 1 && !(hero->is_local != 0 && (moby_marker_add_level(hero->methods->player_index(hero)) & 0x10))) {
            hero->methods->f3C(hero, 0x1D, 1, 0, 1);
        }
        if ((u8)is_aiming(hero)) {
            if (vars->was_scoped == 0 && hero->is_local != 0) {
                D_0021EC14 = 0;
            }
            vars->was_scoped = 1;
            vars->f37 = 1;
        } else {
            vars->f37 = 0;
        }
        if (hero->auto_aim_target != 0) {
            hero->gun_target = hero->auto_aim_target;
        }
        if ((u8)is_aiming(hero)) {
            if (hero->is_local != 0) {
                water_start_ripple_patch(hero->methods->player_index(hero), 2);
            }
            if (game_settings.fA8[hero->player_index] != 0) {
                zoom = -hero->pad->f10C;
            } else {
                zoom = hero->pad->f134;
                if (zoom < hero->pad->f13C) {
                    zoom = -hero->pad->f13C;
                }
                if (zoom > 0.66f) {
                    zoom = 1.0f;
                }
                if (zoom < -0.66f) {
                    zoom = -1.0f;
                }
            }
            if (fabs_asm(zoom) >= 1.0f) {
                zoom += zoom;
            }
            if (zoom > 0.0f && vars->zoom_angle > 0.17453292f) {
                if (hero->is_local != 0 && vars->f2D == 1) {
                    sound_play_moby(2, 4, moby);
                    vars->f2D = 2;
                }
                vars->zoom_angle = turned(vars->zoom_angle, zoom);
            } else if (zoom < 0.0f && vars->zoom_angle < vars->wide_angle) {
                if (hero->is_local != 0 && vars->f2D == 1) {
                    sound_play_moby(3, 4, moby);
                    vars->f2D = 3;
                }
                vars->zoom_angle = turned(vars->zoom_angle, zoom);
            } else {
                sound_stop_moby_voices(moby, 1);
                vars->f2D = 1;
            }
            zoom = vars->wide_angle < vars->zoom_angle ? vars->wide_angle : vars->zoom_angle;
            zoom = zoom < 0.17453292f ? 0.17453292f : zoom;
            vars->zoom_angle = zoom;
            if (hero->is_local != 0) {
                camera_set_fov(hero->methods->player_index(hero), 0, 3, zoom, 0.02f, 0.2f, 0.0f);
            }
            if (hero->is_local != 0) {
                lod_set_distances_for_zoom(0);
                for (i = 0; i < 10; i++) {
                    if (hero_pointers[i] != 0 && hero_pointers[i] != hero && hero_pointers[i]->moby != 0) {
                        hero_pointers[i]->moby->f64 = 0xFF;
                        hero_pointers[i]->moby->f65 = 0xFF;
                    }
                }
            }
            vars->hero->aim_distance = 196.65f;
            vars->hero->view_flags |= 0x20;
        } else {
            sound_stop_moby_voices(moby, 1);
            if (vars->was_scoped != 0) {
                if (multiplayer_match_mode == 1) {
                    vars->zoom_angle = vars->wide_angle + (0.17453292f - vars->wide_angle) * 0.65f;
                } else {
                    vars->zoom_angle = vars->wide_angle + (0.17453292f - vars->wide_angle) * 0.25f;
                }
                scoped_rifle_restore_view_angles(hero, 1);
            }
            vars->hero->aim_distance = 75.0f;
            vars->hero->view_flags &= ~0x20;
        }
        scoped_rifle_sight_beam_queue_draw(moby);
        ratio = (vars->zoom_angle - 0.17453292f) / (vars->wide_angle - 0.17453292f);
        if (hero->is_local != 0) {
            i = hero->methods->player_index(hero);
            D_00222890[i] = (D_00220FC0[i] - 0.03f) * ratio + 0.03f;
            D_002228A0[i] = (D_00220FD0[i] - 0.4f) * ratio + 0.4f;
            D_00222880[i] = (D_00220FF0[i] - 0.010471975f) * ratio + 0.010471975f;
        }
        vars->f30 = 0;
        action = hero_take_weapon_message(hero, 0, 1, shot);
        if (action == 8) {
            scoped_rifle_aim_and_fire(moby, hero, shot);
        } else if (action == 4) {
            scoped_rifle_play_release_sound(moby);
        }
        if (action != 8 || hero->is_firing == 0) {
            scoped_rifle_stop_rumble(vars, hero->pad);
        }
        break;
    }
    case 2:
        hero->f2665 = 1;
        if (timer_tick_seconds(&vars->f4) != 0) {
            hero->f2665 = 0;
            moby->state = 1;
        }
        break;
    }
    scoped_rifle_update_muzzle_light(moby, hero);
}
