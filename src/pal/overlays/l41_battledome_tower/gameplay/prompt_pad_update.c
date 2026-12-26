/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Player Player;

typedef struct {
    s32 part;
    u8 pad04[0x3C];
    s32 f40;
    s32 team;
    s32 prompts;
    s32 light;
    Player *standing[8];
    s32 timer[10];
    s32 target[10];
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xF];
    union {
        u64 all;
        struct {
            u8 update_dist;
            u8 pad31[5];
            u16 color;
        } part;
    } flags;
    u8 pad38[0x6A - 0x38];
    u16 age;
    u8 pad6C[0x98 - 0x6C];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 padBE[0xE0 - 0xBE];
    vu0_q up;
} Moby;

typedef struct {
    u8 pad000[0x27B];
    u8 f27B;
} Seat;

typedef struct {
    u8 pad00[0xF8];
    f32 fF8;
} Gun;

typedef struct {
    u8 pad000[0x1A4];
    s32 pressed;
} Pad;

struct Player {
    u8 pad0000[0x2EC];
    Moby *ground;
    u8 pad02F0[0x2FE - 0x2F0];
    s16 air_time;
    u8 pad0300[0x25CC - 0x300];
    s32 state;
    u8 pad25D0[0x2DF0 - 0x25D0];
    s32 f2DF0;
    u8 pad2DF4[0x2E20 - 0x2DF4];
    f32 health;
    u8 pad2E24[0x2EE8 - 0x2E24];
    void *carried_moby;
    u8 pad2EEC[4];
    Gun *gun;
    u8 pad2EF4[8];
    Seat *seat;
    Pad *pad;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 index;
    s32 team;
    u8 pad2F18[0x2FEA - 0x2F18];
    u8 slot;
};

typedef struct {
    s32 kind;
    s32 f4;
    s32 f8;
    u8 pad0C[0x10];
} Slot;

typedef struct {
    u8 pad000[0x64];
    s32 f64;
    u8 pad068[0x5F0 - 0x68];
    u8 f5F0[10];
} Board;

extern s32 *hero_count_ptr;
extern u8 *match_rules;
extern s32 is_multiplayer;
extern vu0_q coll_hit_point;
extern Player *hero_list_full[];
extern Board match_player_stats;
extern Slot player_prompt_slots[];

extern void moby_delete_pal(Moby *);
extern void moby_make_guber(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern void prompt_pad_hero_effect_update(Moby *, Player *);
extern Player *local_hero_get_pal(s32);
extern s32 hero_vehicle_is_wrecked(Player *);
extern s32 func_L41_003DFD50(Moby *, s32);
extern void hud_popup_show_text_id(s32, s32);
extern s32 popup_queue_init_forward(s32);
extern s32 guber_event_exists_level(Moby *, s32);
extern void prompt_pad_send_event(Moby *, s32, vu0_q *, s32, s32, f32);
extern void prompt_pad_shot_hit(s32, u8 *, Moby *);
extern s32 prompt_pad_team_matches(s32, u8 *, u8 *);
extern void recent_weapons_try_add_level(s32, s32, void *, void *, s32, Moby *);
extern s32 match_get_team_lives_left(s32);
extern s32 text_get(s32);
extern void weapon_set_current_level(s32, s32);
extern void func_L00_00621748(s32, s32);
extern void quick_select_clear_weapon_override_level(s32);
extern void pad_store_pulse_color(Moby *, void *, s32, s32, f32);

#define IS_HIDDEN(m) (((m)->flags.all & ((u64)0x8208 << 29)) != ((u64)0x8200 << 23) || (m)->collision != 0)

static __inline__ void raise(vu0_q *p, vu0_q by) {
    *p = vu0_add_z(*p, by);
}

static __inline__ void set_z(vu0_q *p, f32 z) {
    *p = vu0_set_z(*p, vu0_float_x(z));
}

static __inline__ void clear(s32 *p) {
    *p = 0;
}

/* Gives an object the light of a team; 10 is no team. */
static __inline__ void set_team(Moby *moby, s32 team) {
    if (team != 10) {
        moby->flags.part.color = (moby->flags.part.color & 0x87FF) | (team << 11);
    }
}

/* Whether a player sits in a seat with the given state. */
static __inline__ s64 is_seated(Player *player, s32 state) {
    s64 seated = 0;

    if (player->seat != 0 && player->seat->f27B != 0) {
        s32 same = player->state == state;
        seated = same;
    }
    return seated;
}

/* Whether a point lies below a height. */
static __inline__ s32 is_below(vu0_q point, f32 height) {
    return vec_z(point) < height;
}

/* Updates a pad that players stand on: state 0 puts it on the ground; state 1 shows the prompt to every local player who
   stands on it and may use it, and sends the request when one presses the button. The two lines in do { } while (0) keep
   the slot table's address outside the loop, as on the disc. */
void prompt_pad_update(Moby *moby) {
    Vars *vars = moby->vars;

    if (moby->age < 0x7FFD) {
        moby->age++;
    }
    switch (moby->state) {
    case 0: {
        f32 height;
        s32 i;

        if (match_rules[0x11] == 0) {
            moby_delete_pal(moby);
            return;
        }
        moby_make_guber(moby, -1, 1);
        vars->f40 = 0;
        vars->team = 10;
        for (i = 0; i < 10; i++) {
            vars->timer[i] = 0;
            vars->target[i] = -1;
        }
        if (is_multiplayer == 1) {
            moby->flags.part.color = (moby->flags.part.color & 0xD7FF) | 0xD000;
        }
        vars->prompts = 0;
        height = collision_ground_height(moby->position, 0, 0, 1.0f, 32.0f);
        if ((u8)is_below(moby->position, height)) {
            set_z(&moby->position, height);
            raise(&moby->position, vu0_lit_x(0.2f));
        } else {
            vu0_q from = moby->position;
            vu0_q to = vu0_sub_xyz(from, vu0_scale_xyz(moby->up, vu0_lit_x(2.0f)));

            if (coll_test_line(&from, &to, 0x82, 0, 0) != 0) {
                moby->position = coll_hit_point;
                raise(&moby->position, vu0_lit_x(0.2f));
            }
        }
        func_00474368(moby, 1, -1);
        break;
    }
    case 1: {
        s32 team = vars->team;
        u8 *entry = 0;
        s32 i, j;

        moby->flags.part.update_dist = 0x40;
        for (j = 0; j < 10; j++) {
            if (hero_list_full[j] != 0) {
                prompt_pad_hero_effect_update(moby, hero_list_full[j]);
            }
        }
        if (IS_HIDDEN(moby)) {
            for (i = 0; i < *hero_count_ptr; i++) {
                Player *player = local_hero_get_pal(i);

                if (player != 0) {
                    vars->standing[player->slot] = 0;
                }
                if (player != 0 && player->ground == moby && !(player->health <= 0.0f || player->state == 0x39 || player->state == 0x68 || player->state == 0x6A ||
                      player->state == 0x76 || player->state == 0x7A || player->state == 0x7B || player->state == 0x7E ||
                      player->state == 0x7F || player->state == 0x94 || player->state == 0x99 || hero_vehicle_is_wrecked(player)) && !(is_seated(player, 0x31) & 0xFF) &&
                    player->air_time < 12 && player_prompt_slots[player->index].kind != 5 && (team == 10 || team == player->team) &&
                    !func_L41_003DFD50(moby, player->index)) {
                    Board *board = &match_player_stats;

                    if (board->f5F0[player->team] < 2) {
                        hud_popup_show_text_id(player->slot, 0x25F9);
                    } else if (!(popup_queue_init_forward(player->slot) & 0x10)) {
                        s32 busy;

                        do {
                            busy = player->carried_moby != 0;
                            vars->standing[player->slot] = player;
                        } while (0);
                        if (team == player->team && !busy) {
                            player_prompt_slots[player->index].kind = 4;
                            player_prompt_slots[player->index].f8 = 10;
                            clear(&player_prompt_slots[player->index].f4);
                            hud_popup_show_text_id(player->slot, 0x255B);
                            if (player->pad->pressed & 0x10) {
                                s32 part = vars->part;

                                if (part != -1) {
                                    vu0_q place;

                                    if (guber_event_exists_level(moby, player->index) != 0) {
                                        break;
                                    }
                                    if (player->state == 0x66) {
                                        break;
                                    }
                                    place = moby->position;
                                    raise(&place, vu0_lit_x(0.2f));
                                    prompt_pad_send_event(moby, player->index, &place, entry != 0, part, player->gun->fF8);
                                    vars->prompts &= ~(1 << player->slot);
                                } else if (board->f64 == 0) {
                                    recent_weapons_try_add_level(player->slot, 0x10, prompt_pad_shot_hit, prompt_pad_team_matches, 2, moby);
                                    if (match_get_team_lives_left(player->slot) >= 3) {
                                        weapon_set_current_level(player->slot, text_get(0x25FA));
                                    }
                                    func_L00_00621748(player->slot, text_get(0x25F8));
                                    vars->prompts |= 1 << player->slot;
                                }
                                break;
                            }
                        }
                    }
                } else if (player != 0 && ((vars->prompts >> player->slot) & 1)) {
                    if (!(player->ground != 0 && player->ground->class_id == 0x10C3 && !(is_seated(player, 0x31) & 0xFF) &&
                          player->f2DF0 == 0 && (vars->team == 10 || player->team == vars->team) &&
                          match_player_stats.f64 == 0) &&
                        (popup_queue_init_forward(player->slot) & 0x10)) {
                        quick_select_clear_weapon_override_level(player->slot);
                        vars->prompts &= ~(1 << player->slot);
                    }
                }
            }
        }
        break;
    }
    }
    if (is_multiplayer == 1 && IS_HIDDEN(moby)) {
        set_team(moby, vars->team);
        pad_store_pulse_color(moby, &vars->light, 0xFFA0A0A0, 0x4F505050, 0.12566371f);
    }
}
