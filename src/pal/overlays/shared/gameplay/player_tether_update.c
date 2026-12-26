/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;

/* One end of a spark. */
typedef struct {
    s32 near;
    s32 far;
    u8 f8;
    u8 pad9[3];
    s32 fC;
    vu0_q position;
    vu0_q pull;
    vu0_q pad30;
} End;

typedef struct {
    f32 reach;
    s32 time;
    s32 area;
    s32 inside_is_wrong;
    s32 punished; /* one bit for each player */
    s32 seconds;
    s32 left;
    u8 pad1C[4];
    End ends[2][2];
} Vars;

struct Moby {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 pad31[0x67 - 0x31];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 kind;
};

typedef struct {
    u8 pad000[0x2B0];
    Moby *body;
    u8 pad2B4[0x2C8 - 0x2B4];
    s32 detonate_time;
    u8 pad2CC[0x2E8 - 0x2CC];
    s32 f2E8;
} Vehicle;

typedef struct {
    u8 pad0000[0xA0];
    vu0_q position;
    u8 pad00B0[0x41E - 0xB0];
    s16 explode_timer;
    u8 pad0420[0x25CC - 0x420];
    s32 state;
    u8 pad25D0[4];
    s32 stance;
    u8 pad25D8[0x2E20 - 0x25D8];
    f32 health;
    u8 pad2E24[0x2EF4 - 0x2E24];
    Vehicle *vehicle;
} Player;

typedef struct {
    u8 pad00[0x86];
    s16 f86;
} Weapon;

typedef struct {
    u8 pad00[0x50];
    Weapon *weapon;
    u8 pad54[0x470 - 0x54];
} Slot;

typedef struct {
    u8 pad00[0x3C];
    f32 width;
} RibbonStyle;

extern s32 game_state;
extern s32 game_frame_count;
extern s32 multiplayer_match_mode;
extern s32 D_0021EE58;
extern s32 D_00221388;
extern u16 player_tether_hint_record[];
extern void *draw_callbacks;
extern Slot cameras[];
extern Player *hero_pointers_pal[];
extern s32 D_L01_0021EC5C;
extern u8 D_L01_00221D10;
extern RibbonStyle player_tether_ribbon_style[];

extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern void effect_pieces_randomize_motion(s32 *, End *, s32, RibbonStyle *, s32);
extern s32 timer_tick_pal(s32 *);
extern s32 color_mix_pal(s32, s32, f32);
extern s32 message_request_pal(s16, s16, s16, s32, f32, f32, f32, f32);
extern void moby_delete_pal(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern s32 area_contains_point(vu0_q, s32);
extern void sound_stop_by_index(s32, Moby *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void hero_take_damage(Player *, f32);
extern s32 hero_vehicle_is_wrecked(Player *);
extern s32 func_L00_005A1078(void);
extern void player_tether_draw_countdown(Moby *, Player *, Player *);
extern void player_tether_draw(Moby *);
extern s32 sound_voice_is_active(s32, Moby *);

/* The length of a vector in the ground plane. */
static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Whether a player is where the game does not count the pair. */
static __inline__ s32 is_outside(Vars *vars, Player *player) {
    s32 outside = 0;

    if ((vars->inside_is_wrong != 0 && area_contains_point(player->position, vars->area) != 0)
        || (vars->inside_is_wrong == 0 && area_contains_point(player->position, vars->area) == 0)) {
        outside = 1;
    }
    return outside;
}

/* Whether a player hangs, slides or does something like it. */
static __inline__ s32 is_held(Player *player) {
    s32 held = 0;

    if (player->stance == 0xF || player->state == 0x27 || player->state == 0x28 || player->state == 0x29
        || player->state == 0x2A || player->state == 0x3E || player->state == 0x3F) {
        held = 1;
    }
    return held;
}

/* Whether two players are farther from each other than a length, or twice of it. */
static __inline__ u8 is_far(Player **players, f32 reach, s32 riding) {
    vu0_q second = players[1]->position;
    f32 distance = flat_length(vu0_sub_xyz(players[0]->position, second));

    if (riding != 0) {
        return reach * 2.0f < distance;
    }
    return reach < distance;
}

/* Whether the first player of the pair has not got the penalty yet. */
static __inline__ s32 is_first_alive(u8 punished) {
    return !(punished & 1);
}

/* Keeps two players together: once they are too far from each other a time runs, and at its end both die. */
void player_tether_update(Moby *moby) {
    Player *players[2];
    Vars *vars;
    s32 i;
    s32 active;
    s32 riding;
    f32 seconds, part;
    Player *player;

    if (multiplayer_match_mode != 0 || D_0021EE58 != 1) {
        moby_delete_pal(moby);
        return;
    }
    vars = moby->vars;
    if (moby->state == 0) {
        s32 spark, end;

        moby->f30 = 0xFF;
        vars->seconds = -1;
        vars->left = (f32)vars->time * 50.0f;
        for (spark = 0; spark < 2; spark++) {
            effect_pieces_randomize_motion(&D_00221388, vars->ends[spark], 2, player_tether_ribbon_style, 1);
            for (end = 0; end < 2; end++) {
                vars->ends[spark][end].f8 = 0;
                vars->ends[spark][end].fC = 0;
            }
        }
        func_00474368(moby, 1, -1);
    }
    active = 1;
    if (game_frame_count <= 4) {
        active = 0;
    }
    riding = 0;
    for (i = 0, player = hero_pointers_pal[0]; i < 10; i++, player = hero_pointers_pal[i]) {
        if (player != 0) {
            players[i] = player;
            if (vars->area != -1) {
                if (is_outside(vars, player)) {
                    active = 0;
                }
            }
            if (game_state == 1 || game_state == 2 || cameras[0].weapon->f86 == 0x13 || func_L00_005A1078() != 0) {
                active = 0;
            }
            if (player->health <= 0.0f || player->state == 0x39 || player->state == 0x68 || player->state == 0x6A
                || player->state == 0x76 || player->state == 0x7A || player->state == 0x7B || player->state == 0x7E
                || player->state == 0x7F || player->state == 0x94 || player->state == 0x99 || hero_vehicle_is_wrecked(player) != 0) {
                active = 0;
            }
            if (D_L01_0021EC5C != 0) {
                active = 0;
            }
            if (player->vehicle != 0 && player->vehicle->body != 0 && player->vehicle->body->kind != 0x263E) {
                riding = 1;
            }
            if (is_held(player)) {
                active = 0;
            }
        }
    }
    if (active != 0 && is_far(players, vars->reach, riding)) {
        s32 spark, end;

        seconds = (f32)vars->left / 50.0f;
        part = seconds / 10.0f;
        for (spark = 0; spark < 2; spark++) {
            for (end = 0; end < 2; end++) {
                vars->ends[spark][end].near = color_mix_pal(0x803030F0, 0x80F03030, part);
                vars->ends[spark][end].far = color_mix_pal(0x803030F0, 0x80F03030, part);
            }
        }
        player_tether_ribbon_style[0].width = (1.0f - part) * 0.07f;
        if (sound_voice_is_active(0, moby) == 0) {
            sound_play_moby_pal(0, 4, moby);
        }
        if (timer_tick_pal(&vars->left) != 0) {
            s32 which, bit;

            for (which = 0, bit = 1; which < 2; which++) {
                if (((vars->punished >> which) & 1) == 0) {
                    if (players[which]->health <= 0.0f) {
                        vars->punished |= bit << which;
                    }
                    if (players[which]->vehicle != 0 && players[which]->vehicle->body != 0) {
                        players[which]->vehicle->body->f67 = 9;
                        players[which]->vehicle->detonate_time = 0;
                        players[which]->vehicle->f2E8 = 0;
                    } else {
                        D_L01_00221D10 = 1;
                        hero_take_damage(players[which], 1000.0f);
                        players[which]->explode_timer = 1;
                    }
                }
            }
        }
        if (is_first_alive(vars->punished) || !(vars->punished & 2)) {
            player_tether_draw_countdown(moby, players[0], players[1]);
            callback_list_append_pal(&draw_callbacks, player_tether_draw, moby);
            if (player_tether_hint_record[0] == 0) {
                message_request_pal(0x2F53, 0x634, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
            }
        }
    } else {
        sound_stop_by_index(0, moby);
        vars->punished = 0;
        vars->seconds = -1;
        vars->left = (f32)vars->time * 50.0f;
    }
}
