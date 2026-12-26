/* cflags: @divpad -G16 -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;
typedef struct Player Player;

typedef struct {
    u8 pad0[0x3C];
    void (*f3C)(Player *, s32, s32, s32, s32);
} Methods;

typedef struct {
    u8 pad0[0x1A4];
    s32 pressed_buttons;
} PadState;

struct Player {
    u8 pad0[0x14];
    Methods *methods;
    u8 pad18[0xA0 - 0x18];
    vu0_q position;
    u8 padB0[0x2EC - 0xB0];
    Moby *vehicle;
    u8 pad2F0[0x2FE - 0x2F0];
    s16 airborne_frames;
    u8 pad300[0x3BA - 0x300];
    s16 input_lock_timer;
    u8 pad3BC[0x25CC - 0x3BC];
    s32 state;
    u8 pad25D0[0x2662 - 0x25D0];
    u8 hidden;
    u8 pad2663[0x2EF0 - 0x2663];
    Moby *moby;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    PadState *pad;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 player_index;
};

typedef struct {
    s32 next;
    s32 other;
    u8 pad8[0xC];
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    s32 load_chunk;
    s32 f2C;
    f32 f30;
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    f32 f44;
    f32 f48;
    f32 f4C;
    s32 f50;
    s32 settle_timer;
    u8 pad58[8];
    f32 f60;
    s32 f64;
    f32 f68;
    Player *player;
} TeleporterVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xF];
    u8 f30;
    u8 pad31[0x60 - 0x31];
    s32 color;
    u8 pad64[0xAC - 0x64];
    TeleporterVars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
    u8 padBF[0xF0 - 0xBF];
    f32 rot[4];
};

typedef struct {
    s32 prompt_type;
    u8 pad4[0x18];
} PromptSlot;

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
} Fade;

extern void moby_change_state_level(Moby *, s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern void prompt_claim_pal(s32, s32, s32);
extern s16 sound_play_moby_pal(s32, s32, Moby *);
extern f32 rand_angle_pal(void);
extern void hero_begin_teleport(Player *, vu0_q *, s32, f32);
extern void damage_record_init_pal(void *, Moby *, s32, vu0_q, f32);
extern s32 coll_test_sphere(vu0_q *, s32, Moby *, vu0_q *, f32);
extern s32 hero_get_teleport_state_kind(Player *);
extern void water_start_ripple_patch(s32, s32);
extern s32 timer_tick_pal(s32 *);
extern void teleporter_emit_rising_particle(Moby *);
extern void teleporter_emit_falling_particle(Moby *);
extern void teleporter_speck_spawn(Moby *, f32);
extern void teleporter_set_hero_alpha(Player *, f32);
extern void teleporter_restore_hero_alpha(Player *);
extern void teleporter_set_camera_blend();
extern s32 screen_fade_to_black(s32, s32);
extern void hero_teleport(Player *, vu0_q *, f32 *, s32, s32, s32, s32, s32);
extern f32 func_00476080(f32 *, f32, f32);
extern void callback_list_append_pal(void *, void (*)(), Moby *);
extern void chunk_switch(s32, s32);
extern f32 math_sin(f32);
extern s32 color_mix_pal(s32, s32, f32);

extern s32 game_state;
extern s32 current_level;
extern s32 D_0021F218;
extern s32 challenge_result;
extern Fade cameras;
extern PromptSlot D_003B6FB8[];
extern Player *hero_pointers[];
extern Moby *moby_array;
extern vu0_q D_00222C50;
extern s32 draw_callbacks;
extern f32 view_flash_intensity;

static __inline__ f32 distance_xy(vu0_q a, vu0_q b, vu0_q *saved) {
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

static __inline__ u8 is_new(Moby *moby) {
    return (moby->fBE & 1) == 0;
}

static __inline__ s32 first_time(Moby *moby) {
    if (is_new(moby)) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ void hold(TeleporterVars *vars) {
    vars->player->input_lock_timer = 4;
    water_start_ripple_patch(vars->player->player_index, 5);
}

static __inline__ void fade_out(TeleporterVars *vars) {
    if (vars->f44 >= 0.0f) {
        vars->f44 -= 0.05f;
        view_flash_intensity = vars->f44;
    }
}

static __inline__ void flash(TeleporterVars *vars) {
    vars->f44 = 0.6f;
    if (vars->load_chunk < 0 && vars->f2C < 0) {
        view_flash_intensity = 0.6f;
    }
    cameras.f20 = 0.1f;
    cameras.f28 = 0x21;
    cameras.f2C = 0;
}

/* The caller passes the address of the copy on, as the disc does. */
static __inline__ void copy_vec(vu0_q *d, const vu0_q *s) {
    *d = *s;
}

/* State machine of a transporter pad: waits for a player on it, holds the player while they fade out, and sends them to the linked pad. */
void teleporter_update(Moby *moby) {
    vu0_q saved[2];
    TeleporterVars *vars = moby->vars;

    if (game_state == 2 && moby->state != 8) {
        moby_change_state_level(moby, 1, -1);
    }
    switch (moby->state) {
    case 0:
        moby->f30 = 0xFF;
        func_00474368(moby, 1, -1);
        break;
    case 1:
        fade_out(vars);
        if (vars->next != -1) {
            Player *player;
            s32 i;
            for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
                if (player != NULL && player->vehicle == moby && player->airborne_frames == 0 && player->state != 0x14) {
                    if (distance_xy(moby->pos, player->position, saved) < 1.5f && player->state != 0x7D) {
                        prompt_claim_pal(i, 0xC, 0x255B);
                        if ((player->pad->pressed_buttons & 0x10) && D_003B6FB8[i].prompt_type == 0xC && game_state != 2) {
                            vu0_q way[3];
                            sound_play_moby_pal(0, 0, moby);
                            vars->f48 = rand_angle_pal();
                            vars->f4C = 0.03490659f;
                            vars->f14 = 0.3f;
                            vars->f60 = 0.8f;
                            vars->f18 = 0.8f;
                            vars->f1C = 1.0f;
                            vars->f68 = 1.0f;
                            hero_begin_teleport(player, &moby->pos, 0, moby->rot[2]);
                            damage_record_init_pal(way, moby, 0x800, D_00222C50, 20.0f);
                            coll_test_sphere(&moby->pos, 0x800, player->moby, way, 1.5f);
                            vars->player = player;
                            vars->settle_timer = 5;
                            func_00474368(moby, 2, -1);
                        }
                    }
                }
            }
        }
        break;
    case 2: {
        s32 result = hero_get_teleport_state_kind(vars->player);
        hold(vars);
        if (result == 2 || timer_tick_pal(&vars->settle_timer)) {
            vars->f50 = 50;
            vars->f24 = 1.95f;
            func_00474368(moby, 4, -1);
        } else if (result == 0) {
            func_00474368(moby, 5, -1);
        }
        break;
    }
    case 4: {
        s32 i;
        hold(vars);
        if (vars->f50 != 0) {
            timer_tick_pal(&vars->f50);
            if (vars->f50 % 10 == 0) {
                for (i = 199; i >= 0; i--) {
                    teleporter_emit_rising_particle(moby);
                }
            }
            for (i = 0; i < (90 - vars->f50) / 8; i++) {
                teleporter_speck_spawn(moby, 1.0f);
            }
            teleporter_speck_spawn(moby, 1.0f);
            teleporter_set_hero_alpha(vars->player, vars->f50 / 60.0f);
            if (vars->f50 == 0) {
                flash(vars);
                vars->player->hidden = 1;
                vars->player->methods->f3C(vars->player, 0, 1, 0, 1);
                vars->f50 = 67;
                func_00474368(moby, 3, -1);
            }
        }
        break;
    }
    case 3:
        hold(vars);
        fade_out(vars);
        if (vars->f50 != 0) {
            s32 i;
            for (i = 0; i < (vars->f50 - 8) / 8; i++) teleporter_speck_spawn(moby, vars->f50 / 80.0f);
            vars->player->methods->f3C(vars->player, 0, 1, 0, 1);
            vars->player->hidden = 1;
            timer_tick_pal(&vars->f50);
        } else {
            vars->player->hidden = 1;
            if (vars->load_chunk >= 0 || vars->f2C >= 0) {
                func_00474368(moby, 6, -1);
                /* Nothing depends on this in the build; the disc keeps the test of `current_level` only. */
                if ((current_level == 1 || current_level == 0x15) && (D_0021F218 == 0x10 || D_0021F218 == 0x19)) {
                    break;
                }
            } else {
                Moby *other = &moby_array[vars->next];
                TeleporterVars *there;
                vu0_q pos;
                if (vars->other != -1) {
                    other = &moby_array[vars->other];
                }
                there = other->vars;
                copy_vec(&pos, &other->pos);
                screen_fade_to_black(0xD, 0);
                pos = vu0_add_z(pos, vu0_const_x(0x3E4CCCCD));
                hero_teleport(vars->player, &pos, other->rot, 0, 1, 1, 0, 1);
                vars->f24 = 1.95f;
                sound_play_moby_pal(1, 0, other);
                there->f24 = 0.0f;
                there->f48 = vars->f48;
                there->f4C = vars->f4C;
                there->f60 = vars->f60;
                there->f14 = vars->f14;
                there->f18 = vars->f18;
                there->f1C = vars->f1C;
                there->player = vars->player;
                other->state = 5;
                other->vars->f50 = 50;
                teleporter_restore_hero_alpha(vars->player);
                func_00474368(moby, 1, -1);
            }
        }
        break;
    case 5:
        if (vars->f24 < 1.95f) {
            if (vars->f50 != 0) {
                s32 i;
                vars->player->methods->f3C(vars->player, 0, 1, 0, 1);
                vars->player->hidden = 1;
                timer_tick_pal(&vars->f50);
                if (vars->f50 % 10 == 0) {
                    for (i = 199; i >= 0; i--) {
                        teleporter_emit_falling_particle(moby);
                    }
                }
                for (i = 0; i < (90 - vars->f50) / 8; i++) {
                    teleporter_speck_spawn(moby, 1.0f);
                }
                if (vars->f50 == 0) {
                    teleporter_restore_hero_alpha(vars->player);
                    flash(vars);
                    vars->player->hidden = 0;
                    vars->player->methods->f3C(vars->player, 0, 1, 0, 1);
                    func_00474368(moby, 1, -1);
                }
            }
            func_00476080(&vars->f24, 1.95f, 0.020000001f);
        } else {
            func_00474368(moby, 1, -1);
        }
        break;
    case 7:
        hold(vars);
        if (first_time(moby)) {
            vars->f30 = 0.0f;
        }
        vars->f30 += 0.02f;
        vars->player->hidden = 1;
        if (vars->f30 >= 1.2f) {
            vars->player->methods->f3C(vars->player, 0, 1, 0, 1);
            vars->f50 = 67;
            func_00474368(moby, 5, -1);
            vars->f24 = 0.0f;
            sound_play_moby_pal(1, 0, moby);
        }
        callback_list_append_pal(&draw_callbacks, teleporter_set_camera_blend, moby);
        break;
    case 6:
        hold(vars);
        if (first_time(moby)) {
            vars->f30 = 1.0f;
            if (vars->f2C > -1) {
                challenge_result = 1;
                func_00474368(moby, 8, -1);
                break;
            }
        }
        if (vars->f2C < 0) {
            vars->f30 -= 0.02f;
            vars->player->hidden = 1;
            if (vars->f30 <= -0.2f) {
                Moby *other = &moby_array[vars->next];
                vu0_q pos;
                other->vars->player = vars->player;
                other->state = 7;
                func_00474368(moby, 1, -1);
                vars->f24 = 1.95f;
                if (vars->f34 >= 0) {
                    if (vars->load_chunk >= 0) {
                        chunk_switch(vars->load_chunk, vars->f34);
                    }
                } else if (vars->load_chunk >= 0) {
                    chunk_switch(vars->load_chunk, 0);
                }
                copy_vec(&pos, &other->pos);
                pos = vu0_add_z(pos, vu0_const_x(0x3E4CCCCD));
                hero_teleport(vars->player, &pos, other->rot, -1, 1, 1, 0, 1);
                func_00474368(moby, 1, -1);
            }
            callback_list_append_pal(&draw_callbacks, teleporter_set_camera_blend, moby);
        }
        break;
    }
    if (timer_tick_pal(&vars->f3C)) {
        vars->f3C = 50;
    }
    moby->color = color_mix_pal(0x80B0B0B0, 0x80505050, math_sin(vars->f3C * 6.2831855f / 50.0f) * 0.5f + 0.5f);
}
