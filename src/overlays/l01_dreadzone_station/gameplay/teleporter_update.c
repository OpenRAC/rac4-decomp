/* cflags: @divpad -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Player Player;

typedef struct {
    u8 pad0[0x3C];
    void (*f3C)(Player *, s32, s32, s32, s32);
} PlayerVtbl;

typedef struct {
    u8 pad0[0x1A4];
    s32 pressed_buttons;
} PadState;

typedef struct Moby Moby;

struct Player {
    u8 pad0[0x14];
    PlayerVtbl *vt;
    u8 pad18[0xA0 - 0x18];
    vu0_q position;
    u8 padB0[0x2EC - 0xB0];
    Moby *f2EC;
    u8 pad2F0[0x2FE - 0x2F0];
    s16 airborne_frames;
    u8 pad300[0x3BA - 0x300];
    s16 input_lock_timer;
    u8 pad3BC[0x25CC - 0x3BC];
    s32 state;
    u8 pad25D0[0x2662 - 0x25D0];
    u8 hidden;
    u8 pad2663[0x2EF0 - 0x2663];
    void *moby;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    PadState *pad;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 player_index;
};

typedef struct {
    s32 destination;
    s32 target_moby_index;
    u8 pad8[0xC];
    f32 f14;
    f32 f18;
    f32 f1C;
    u8 pad20[4];
    f32 f24;
    s32 load_chunk;
    s32 f2C;
    f32 f30;
    s32 f34;
    u8 pad38[4];
    s32 blink_timer;
    u8 pad40[4];
    f32 flash;
    f32 f48;
    f32 f4C;
    s32 timer;
    s32 settle_timer;
    u8 pad58[8];
    f32 f60;
    u8 pad64[4];
    f32 f68;
    Player *traveler;
} TeleporterVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 pad31[0x60 - 0x31];
    s32 tint_color;
    u8 pad64[0xAC - 0x64];
    TeleporterVars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
    u8 padBF[0xF0 - 0xBF];
    vu0_q rot;
};

typedef struct {
    vu0_q rows[3];
} Damage;

typedef struct {
    s32 prompt_type;
    u8 pad4[0x18];
} PromptSlot;

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
} CameraShake;

extern s32 game_state;
extern s32 current_level;
extern s32 challenge_result;
extern u8 draw_callbacks[4];
extern s32 D_00222B50[2];
extern Moby *moby_array;
extern CameraShake cameras;
extern Player *hero_pointers[];
extern PromptSlot player_prompt_slots[];
extern f32 view_flash_intensity;

extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern void screen_fade_to_black(s32, s32);
extern s32 timer_tick(s32 *);
extern f32 math_sin(f32);
extern s32 color_mix(s32, s32, f32);
extern f32 rand_angle(void);
extern void moby_set_state(Moby *, s32, s32);
extern void damage_record_init(Damage *, Moby *, s32, vu0_q, f32);
extern f32 math_approach(f32 *, f32, f32);
extern s32 prompt_claim(s32, s32, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void hero_teleport(Player *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32);
extern s32 hero_get_teleport_state_kind(Player *);
extern s32 coll_test_sphere(vu0_q *, s32, void *, Damage *, f32);
extern void chunk_switch(s32, s32);
extern void teleporter_set_camera_blend(Moby *);
extern void teleporter_set_hero_alpha(Player *, f32);
extern void teleporter_restore_hero_alpha(Player *);
extern void teleporter_emit_rising_particle(Moby *);
extern void teleporter_emit_falling_particle(Moby *);
extern void teleporter_speck_spawn(Moby *, f32);
extern void moby_change_state_level(Moby *, s32, s32);
extern void water_start_ripple_patch(s32, s32);
extern void hero_begin_teleport(Player *, vu0_q *, s32, f32);

/* Whether the teleporter leads to a place in the same part of the level. */
static __inline__ s32 stays_here(TeleporterVars *vars) {
    return vars->f2C < 0;
}

/* Marks the state as entered; whether it was not yet. */
static __inline__ s32 entered(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ void set_point(vu0_q *v, vu0_q to) {
    *v = to;
}

/* Raises a point. */
static __inline__ void add_to_z(vu0_q *v, vu0_q z) {
    *v = vu0_add_z(*v, z);
}

/* The distance between two points on the ground plane. */
static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    a = vu0_sub_xyz(a, b);
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(a, a)), saved));
}

/* Updates a teleporter: waits for a player to step on it and press the button, fades the player out, moves the player to
 * the teleporter it leads to (after loading another part of the level when one is set) and fades the player in again. */
void teleporter_update(Moby *moby) {
    TeleporterVars *vars = moby->vars;

    if (game_state == 2 && moby->state != 8) {
        moby_change_state_level(moby, 1, -1);
    }
    switch (moby->state) {
    case 0:
        moby->f30 = 255;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (vars->flash >= 0.0f) {
            vars->flash -= 0.05f;
            view_flash_intensity = vars->flash;
        }
        if (vars->destination != -1) {
            s32 i;
            Player *player;

            for (i = 0, player = hero_pointers[0]; i < 10; i++, player = hero_pointers[i]) {
                if (player != 0 && player->f2EC == moby && player->airborne_frames == 0 && player->state != 20 &&
                    distance_xy(moby->pos, player->position) < 1.5f && player->state != 125) {
                    prompt_claim(i, 12, 0x255B);
                    if ((player->pad->pressed_buttons & 0x10) && player_prompt_slots[i].prompt_type == 12 && game_state != 2) {
                        Damage damage;

                        sound_play_moby(0, 0, moby);
                        vars->f48 = rand_angle();
                        vars->f4C = 0.029088823f;
                        vars->f14 = 0.3f;
                        vars->f60 = 0.8f;
                        vars->f18 = 0.8f;
                        vars->f1C = 1.0f;
                        vars->f68 = 1.0f;
                        hero_begin_teleport(player, &moby->pos, 0, *((f32 *)&moby->rot + 2));
                        damage_record_init(&damage, moby, 0x800, *(vu0_q *)D_00222B50, 20.0f);
                        coll_test_sphere(&moby->pos, 0x800, player->moby, &damage, 1.5f);
                        vars->traveler = player;
                        vars->settle_timer = 6;
                        moby_set_state(moby, 2, -1);
                    }
                }
            }
        }
        break;
    case 2: {
        s32 status = hero_get_teleport_state_kind(vars->traveler);

        vars->traveler->input_lock_timer = 5;
        water_start_ripple_patch(vars->traveler->player_index, 5);
        if (status == 2 || timer_tick(&vars->settle_timer)) {
            vars->f24 = 1.95f;
            vars->timer = 60;
            moby_set_state(moby, 4, -1);
        } else if (status == 0) {
            moby_set_state(moby, 5, -1);
        }
        break;
    }
    case 4:
        vars->traveler->input_lock_timer = 5;
        water_start_ripple_patch(vars->traveler->player_index, 5);
        if (vars->timer != 0) {
            timer_tick(&vars->timer);
            if (vars->timer % 10 == 0) {
                {
                    s32 i;

                    for (i = 0; i < 200; i++) {
                        teleporter_emit_rising_particle(moby);
                    }
                }
            }
            {
                s32 i;

                for (i = 0; i < (90 - vars->timer) / 8; i++) {
                    teleporter_speck_spawn(moby, 1.0f);
                }
            }
            teleporter_speck_spawn(moby, 1.0f);
            teleporter_set_hero_alpha(vars->traveler, vars->timer / 60.0f);
            if (vars->timer == 0) {
                vars->flash = 0.6f;
                if (vars->load_chunk < 0 && vars->f2C < 0) {
                    view_flash_intensity = 0.6f;
                }
                cameras.f20 = 0.1f;
                cameras.f28 = 40;
                cameras.f2C = 0;
                vars->traveler->hidden = 1;
                vars->traveler->vt->f3C(vars->traveler, 0, 1, 0, 1);
                vars->timer = 80;
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 3:
        vars->traveler->input_lock_timer = 5;
        water_start_ripple_patch(vars->traveler->player_index, 5);
        if (vars->flash >= 0.0f) {
            vars->flash -= 0.05f;
            view_flash_intensity = vars->flash;
        }
        if (vars->timer != 0) {
            {
                s32 i;

                for (i = 0; i < (vars->timer - 8) / 8; i++) { teleporter_speck_spawn(moby, vars->timer / 80.0f); }
            }
            vars->traveler->vt->f3C(vars->traveler, 0, 1, 0, 1);
            vars->traveler->hidden = 1;
            timer_tick(&vars->timer);
        } else {
            vars->traveler->hidden = 1;
            if (vars->load_chunk >= 0 || vars->f2C >= 0) {
                moby_set_state(moby, 6, -1);
                if (current_level == 1 || current_level == 21) {
                    /* FAKEMATCH: the disc tests the level here and does nothing with it. Only an insn in the arm keeps
                     * jump2 from sending the first branch past the arm's jump once cross-jumping has emptied the block. */
                    __asm__("");
                }
            } else {
                vu0_q pos;
                Moby *target = &moby_array[vars->destination];
                TeleporterVars *there;

                if (vars->target_moby_index != -1) {
                    target = &moby_array[vars->target_moby_index];
                }
                there = target->vars;
                set_point(&pos, target->pos);
                screen_fade_to_black(16, 0);
                pos = vu0_add_z(pos, vu0_const_x(0x3E4CCCCD));
                hero_teleport(vars->traveler, &pos, &target->rot, 0, 1, 1, 0, 1);
                vars->f24 = 1.95f;
                sound_play_moby(1, 0, target);
                there->f24 = 0.0f;
                there->f48 = vars->f48;
                there->f4C = vars->f4C;
                there->f60 = vars->f60;
                there->f14 = vars->f14;
                there->f18 = vars->f18;
                there->f1C = vars->f1C;
                there->traveler = vars->traveler;
                target->state = 5;
                target->vars->timer = 60;
                teleporter_restore_hero_alpha(vars->traveler);
                moby_set_state(moby, 1, -1);
            }
        }
        break;
    case 5:
        if (vars->f24 < 1.95f) {
            if (vars->timer != 0) {
                vars->traveler->vt->f3C(vars->traveler, 0, 1, 0, 1);
                vars->traveler->hidden = 1;
                timer_tick(&vars->timer);
                if (vars->timer % 10 == 0) {
                    {
                        s32 i;

                        for (i = 0; i < 200; i++) {
                            teleporter_emit_falling_particle(moby);
                        }
                    }
                }
                {
                    s32 i;

                    for (i = 0; i < (90 - vars->timer) / 8; i++) {
                        teleporter_speck_spawn(moby, 1.0f);
                    }
                }
                if (vars->timer == 0) {
                    teleporter_restore_hero_alpha(vars->traveler);
                    vars->flash = 0.6f;
                    if (vars->load_chunk < 0 && vars->f2C < 0) {
                        view_flash_intensity = 0.6f;
                    }
                    cameras.f20 = 0.1f;
                    cameras.f28 = 40;
                    cameras.f2C = 0;
                    vars->traveler->hidden = 0;
                    vars->traveler->vt->f3C(vars->traveler, 0, 1, 0, 1);
                    moby_set_state(moby, 1, -1);
                }
            }
            math_approach(&vars->f24, 1.95f, 0.016666668f);
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 7:
        vars->traveler->input_lock_timer = 5;
        water_start_ripple_patch(vars->traveler->player_index, 5);
        if (entered(moby)) {
            vars->f30 = 0.0f;
        }
        vars->f30 += 0.02f;
        vars->traveler->hidden = 1;
        if (vars->f30 >= 1.2f) {
            vars->traveler->vt->f3C(vars->traveler, 0, 1, 0, 1);
            vars->timer = 80;
            moby_set_state(moby, 5, -1);
            vars->f24 = 0.0f;
            sound_play_moby(1, 0, moby);
        }
        callback_list_append(draw_callbacks, teleporter_set_camera_blend, moby);
        break;
    case 6:
        vars->traveler->input_lock_timer = 5;
        water_start_ripple_patch(vars->traveler->player_index, 5);
        if (entered(moby)) {
            vars->f30 = 1.0f;
            if (vars->f2C >= 0) {
                challenge_result = 1;
                moby_set_state(moby, 8, -1);
                break;
            }
        }
        if (stays_here(vars)) {
            vars->f30 -= 0.02f;
            vars->traveler->hidden = 1;
            if (vars->f30 <= -0.2f) {
                vu0_q pos;
                Moby *target = &moby_array[vars->destination];

                target->vars->traveler = vars->traveler;
                target->state = 7;
                moby_set_state(moby, 1, -1);
                vars->f24 = 1.95f;
                if (vars->f34 >= 0) {
                    if (vars->load_chunk >= 0) {
                        chunk_switch(vars->load_chunk, vars->f34);
                    }
                } else if (vars->load_chunk >= 0) {
                    chunk_switch(vars->load_chunk, 0);
                }
                pos = target->pos;
                add_to_z(&pos, vu0_const_x(0x3E4CCCCD));
                hero_teleport(vars->traveler, &pos, &target->rot, -1, 1, 1, 0, 1);
                moby_set_state(moby, 1, -1);
            }
            callback_list_append(draw_callbacks, teleporter_set_camera_blend, moby);
        }
        break;
    }
    if (timer_tick(&vars->blink_timer)) {
        vars->blink_timer = 60;
    }
    moby->tint_color = color_mix(0x80B0B0B0, 0x80505050, math_sin(vars->blink_timer * 6.2831855f / 60.0f) * 0.5f + 0.5f);
}
