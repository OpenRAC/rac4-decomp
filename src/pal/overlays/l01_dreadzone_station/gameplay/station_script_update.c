/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    s32 first_visit_id;
    s32 f4;
    u8 pad8[8];
    s32 f10;
    s32 f14;
    u8 pad18[8];
    s32 f20;
    u8 pad24[4];
    s32 second_visit_id;
    s32 ally_index;
    s32 encounter_index;
    u8 pad34[4];
    s32 f38;
    s32 f3C;
    s32 f40;
    u8 pad44[8];
    s32 f4C;
    s32 f50;
    u8 pad54[4];
    s32 third_visit_id;
    s32 fourth_visit_id;
    s32 fifth_visit_id;
    u8 pad64[8];
    s32 f6C;
    s32 switch_moby_index;
    s32 second_camera_scene;
    s32 second_scene_started;
    u8 pad7C[4];
    s32 arrival_timer;
    u8 pad84[4];
    s32 first_camera_scene;
    s32 f8C;
} StationScriptVars;

typedef struct {
    u8 pad0[0x688];
    u8 f688;
    u8 f689;
} AllyVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xF];
    u8 f30;
    u8 pad31[0x7B];
    void *vars;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF[0x41];
};

typedef struct {
    u8 pad0[0x23];
    s8 opacity;
} Shade;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x368];
    s16 f418;
    u8 pad41A[0x16C6];
    s32 view_mode;
    u8 pad1AE4[0x834];
    s32 weapon_id;
    u8 pad231C[0x3C8];
    u8 *inventory;
    u8 pad26E8[0x738];
    f32 health;
    f32 pickup_radius;
    f32 pickup_height;
    u8 pad2E2C[0xC4];
    Shade *moby;
    u8 pad2EF4[0x1C];
    s32 player_index;
    u8 pad2F14[0x10];
    f32 max_health;
} Player;

typedef struct {
    f32 health;
    s32 limit;
    u8 pad8[0x22];
    s16 f2A;
} Health;

typedef struct {
    u8 pad0[0x1D0];
    Moby *members[4];
    s32 f1E0;
    s32 f1E4;
} Squad;

typedef struct {
    f32 (*f0)(Moby *);
    s32 (*f4)(Moby *);
    s32 (*f8)(Moby *);
} Hook;

typedef struct {
    u16 count;
    u16 pad2;
    u32 time;
    u32 mask;
} Stat;

typedef struct {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[2];
    s16 wanted_bank0_id;
    u8 pad14[0xD];
    u8 f21;
    u8 f22;
    u8 f23;
    u8 f24;
    u8 f25;
    u8 pad26[0x10];
    s16 f36;
} PlayerProgress;

typedef struct {
    u8 pad0[8];
    u8 flags;
    u8 done;
    u8 padA[2];
} Goal;

typedef struct {
    Goal goals[64];
    u8 flags;
    u8 pad301[3];
} Progress;

extern PlayerProgress player_progress;
extern s32 D_00171C94[];
extern Stat message_records[];
extern Stat player_action_records[];
extern Progress level_progress[];
extern u32 play_time_frames;
extern s32 *hero_count_ptr[1];
extern s32 current_level;
extern s32 D_0021E8A4;
extern s32 coop_campaign_active;
extern s32 D_0021E97C;
extern s32 D_0021E980;
extern s32 current_mission;
extern s32 challenge_result;
extern Moby *moby_array[1];
extern s32 message_playback_state[];
extern s16 D_0024AE4C[];
extern s32 current_zone_index[];
extern Player *hero_pointers[];

extern s32 game_is_challenge_mode(void);
extern s32 message_request_pal(s16, s16, s16, s32, f32, f32, f32, f32);
extern s32 message_is_pending(s16);
extern s32 message_request_once_pal(s16, s16, s32);
extern s32 message_request_once_after_delay(s16, s16, u32, s32);
extern s32 message_request_after_delay(s16, s16, u32, s32);
extern void streamed_texture_bank_switch(s32);
extern Hook *class_vtable_get_pal(s32, s32, s32);
extern s32 cuboid_contains_point(void *, s32, s32);
extern void func_00474368(void *, s32, s32);
extern Health *moby_get_damage_vars_pal(void *);
extern Squad *squad_get_pal(void);
extern s32 sound_play_class_on_moby_pal(s32, s32, Moby *, s32);
extern Player *local_hero_get_pal(s32);
extern s32 weapon_has_ammo_pal(u8 *, s32);
extern void camera_follow_override_distance(s32, s32, f32, f32);
extern void camera_follow_override_height(s32, f32, f32);
extern s32 help_message_show_with_cooldown(s16, s16, u32, s32);
extern void ui_menu_enter_pending_page_level(s32, s32, s32);
extern void hero_add_alpha(Player *, s32);
extern void hero_teleport_effect_update(Moby *, Player *);
extern void camera_set_look_height(s32, s32, f32, f32);
extern void camera_scene_start(s32);
extern s32 camera_scene_is_running(s32);
extern s32 camera_scene_chain_is_done(s32);
extern s32 encounter_is_finished(void *);
extern void message_cancel_pal(s16, s32);
extern void moby_call_switch_callback(Moby *, s32);
extern s32 level_asset_load_get_current(void);

/* Tells how often a line has been counted. */
static __inline__ s32 stat_count(s32 id) {
    return message_records[id].count;
}

/* Forgets how often a line has been counted. */
static __inline__ void stat_clear(s32 id) {
    message_records[id].count = 0;
}

/* Counts one more use of a line, with its time and level. */
static __inline__ void stat_add(s32 id) {
    Stat *s = &message_records[id];

    if (s->count < 0xFFFF) {
        s->count++;
    }
    if (play_time_frames > s->time) {
        s->time = play_time_frames;
    }
    s->mask = s->mask | (1 << ((current_level - 1) % 20)) | 0x80000000;
}

static __inline__ s32 bit(s32 flags, s32 n) {
    return (flags >> n) & 1;
}

static __inline__ u8 is_clear(u8 flags) {
    return !(flags & 1);
}


/* Joins the halves of a vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* The distance of two points on the ground. */
static __inline__ f32 flat_distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q v = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

#define EACH_PLAYER(i, p) for (i = 0, p = D_003660F8[0]; i < 10; p = D_003660F8[++i])

/* Runs the station's script: the lines and tasks of each visit, by the player's place and progress. */
void station_script_update(Moby *moby) {
    StationScriptVars *vars = moby->vars;

    switch (moby->state) {
    case 0:
        stat_clear(0x810);
        moby->f30 = 0xFF;
        if (vars->first_visit_id != -1 && level_asset_load_get_current() == vars->first_visit_id) {
            if (D_0021E8A4 == 0 && coop_campaign_active == 0) {
                Hook *hook = class_vtable_get_pal(0xF6E, 0x14, 8);

                if (hook && hook->f4 && !hook->f4(&moby_array[0][vars->f10])) {
                    ui_menu_enter_pending_page_level(0, 8, 0);
                }
            } else if (stat_count(0x696) == 0 && !message_is_pending(0x2FC2)) {
                s32 i;

                for (i = 0; i < *hero_count_ptr[0]; i++) {
                    ui_menu_enter_pending_page_level(i, 8, 0);
                }
            }
        }
        if (current_mission != 37 && current_mission > 8 && current_mission < 40) {
            {
                s32 i;
                Player *p;

                EACH_PLAYER(i, p) {
                    if (p) {
                        hero_add_alpha(p, 0);
                    }
                }
            }
            vars->arrival_timer = -50;
            sound_play_class_on_moby_pal(0x1A, 0x110, moby, 0x23F7);
        }
        streamed_texture_bank_switch(player_progress.wanted_bank0_id);
        stat_clear(0x668);
        func_00474368(moby, 1, -1);
        break;
    case 1:
        if (vars->arrival_timer != 0) {
            {
                s32 i;
                Player *p;

                EACH_PLAYER(i, p) {
                    if (p) {
                        hero_teleport_effect_update(moby, p);
                        if (p->moby->opacity >= 0) {
                            hero_add_alpha(p, 3);
                        }
                    }
                }
            }
            vars->arrival_timer++;
        }
        {
            s32 i;

            for (i = 0; i < 4; i++) {
                Moby *member = squad_get_pal()->members[i];

                if (member) {
                    ((AllyVars *)member->vars)->f688 = 1;
                }
            }
        }
        if (current_mission < 8) {
            s32 i;

            for (i = 0; i < *hero_count_ptr[0]; i++) {
                ui_menu_enter_pending_page_level(i, 1, 0);
                ui_menu_enter_pending_page_level(i, 2, 0);
                local_hero_get_pal(i)->health = local_hero_get_pal(i)->max_health;
            }
        }
        if (current_mission < 8 && current_zone_index[0] == 0) {
            s32 i;
            Player *p;

            EACH_PLAYER(i, p) {
                if (p) {
                    p->f418 = 8;
                }
            }
        } else if (current_mission > 8) {
            s32 i;
            Player *p;

            EACH_PLAYER(i, p) {
                if (p && p->view_mode == 0) {
                    camera_follow_override_distance(p->player_index, 0, 8.0f, 0.003f);
                    camera_follow_override_height(p->player_index, 3.0f, 0.003f);
                    camera_set_look_height(p->player_index, 0, 2.0f, 0.005f);
                }
            }
        }
        if (current_mission == 16 || current_mission == 25) {
            local_hero_get_pal(0)->pickup_radius *= 10.0f;
            local_hero_get_pal(0)->pickup_height *= 10.0f;
            D_0021E97C = 10;
        }
        if (vars->first_visit_id != -1 && level_asset_load_get_current() == vars->first_visit_id) {
            {
                Hook *hook = class_vtable_get_pal(0xF6E, 0x14, 8);

                if (hook && hook->f4 && hook->f4(&moby_array[0][vars->f4])) {
                    message_request_once_pal(0x2C40, 0x585, 2);
                    if (D_0021E8A4 == 0 && coop_campaign_active == 0) {
                        Hook *hook = class_vtable_get_pal(0xF6E, 0x14, 8);

                        if (hook && hook->f4 && !hook->f4(&moby_array[0][vars->f10])) {
                            if (!message_request_once_pal(0x2F38, 0x61B, 2)) {
                                message_request_after_delay(0x2F84, 0x65B, 2250, 2);
                            }
                            D_0021E980 = 10;
                        } else if (hook && hook->f4 && hook->f4(&moby_array[0][vars->f10])) {
                            message_cancel_pal(0x2F38, 1);
                            message_cancel_pal(0x2F84, 1);
                        }
                    }
                }
            }
            if (D_0021E8A4 == 0 && coop_campaign_active == 1) {
                if (message_records[0x696].count == 0) {
                    Hook *hook = class_vtable_get_pal(0xF6E, 0x14, 8);

                    if (hook && hook->f4 && hook->f4(&moby_array[0][vars->f14])) {
                        message_request_once_pal(0x2FC2, 0x696, 2);
                    }
                }
            } else {
                Hook *hook = class_vtable_get_pal(0xF6E, 0x14, 8);

                if (hook && hook->f4 && hook->f4(&moby_array[0][vars->f10])) {
                    {
                        Hook *hook = class_vtable_get_pal(0xF6E, 0x14, 8);

                        if (hook && hook->f4 && !hook->f4(&moby_array[0][vars->f14])) {
                            s32 i;
                            Player *p;

                            EACH_PLAYER(i, p) {
                                if (p && cuboid_contains_point(&p->position, vars->f8C, 0)) {
                                    message_request_once_pal(0x2B68, 0x4BB, 2);
                                    message_request_once_pal(0x2B69, 0x4BC, 2);
                                    help_message_show_with_cooldown(0x2FC5, 0x699, 3000, 2);
                                }
                            }
                        } else {
                            message_cancel_pal(0x2FC5, 1);
                        }
                    }
                    {
                        Hook *hook = class_vtable_get_pal(0xF6E, 0x13, 0xC);

                        if (hook && hook->f8 && hook->f8(&moby_array[0][vars->f14])) {
                            message_cancel_pal(0x2FC5, 1);
                        }
                    }
                }
            }
            {
                Hook *hook = class_vtable_get_pal(0xF6E, 0x14, 8);

                if (hook && hook->f4 && hook->f4(&moby_array[0][vars->f14]) &&
                    ((D_0021E8A4 == 0 && coop_campaign_active == 1) || hook->f4(&moby_array[0][vars->f10]))) {
                    {
                        Hook *hook = class_vtable_get_pal(0x2126, 0x13, 0xC);

                        if (hook && hook->f4) {
                            hook->f4(&moby_array[0][vars->f20]);
                        }
                    }
                }
            }
            {
                Hook *hook = class_vtable_get_pal(0x2126, 0x13, 0xC);

                if (hook && hook->f8 && hook->f8(&moby_array[0][vars->f20])) {
                    s32 i;
                    Player *p;

                    EACH_PLAYER(i, p) {
                        if (p && cuboid_contains_point(&p->position, vars->f8C, 0)) {
                            help_message_show_with_cooldown(0x2C41, 0x586, 2000, 2);
                        }
                    }
                }
            }
        } else if (vars->second_visit_id != -1 && level_asset_load_get_current() == vars->second_visit_id) {
            {
                s32 i;
                Player *p;

                EACH_PLAYER(i, p) {
                    if (p && !weapon_has_ammo_pal(p->inventory, p->weapon_id)) {
                        message_request_once_pal(0x28F3, 0x26B, 2);
                    }
                }
            }
            message_request_once_pal(0x265B, 0x10, 2);
            {
                s32 i;

                for (i = 0; i < 4; i++) {
                    Moby *member = squad_get_pal()->members[i];

                    if (member) {
                        AllyVars *ally = member->vars;
                        Health *health = moby_get_damage_vars_pal(member);

                        if (health && health->health > 0.0f) {
                            if (ally->f689 == 0 || !(member->fBE & 4)) {
                                health->limit = 10000;
                                health->health = 10000.0f;
                                health->f2A = 5000;
                            }
                        }
                    }
                }
            }
            if (D_0021E8A4 == 0 && coop_campaign_active == 0 && stat_count(0x694) == 0 && !message_is_pending(0x2FC0)) {
                ((AllyVars *)moby_array[0][vars->ally_index].vars)->f689 = 1;
                if (encounter_is_finished(moby_array[0][vars->encounter_index].vars)) {
                    moby_array[0][vars->ally_index].position =
                        join(vu0_xy_const(0x44204000, 0x44553852), vu0_z_const(0x43FDC000));
                    moby_array[0][vars->ally_index].fBE |= 4;
                    message_request_once_pal(0x2FC0, 0x694, 2);
                }
            } else if (D_0021E8A4 == 0 && coop_campaign_active == 0) {
                Squad *squad = squad_get_pal();

                if (((squad->f1E0 & 1) || (squad->f1E4 & 1)) && !camera_scene_is_running(vars->first_camera_scene) && !camera_scene_chain_is_done(vars->first_camera_scene)) {
                    camera_scene_start(vars->first_camera_scene);
                }
                ((AllyVars *)moby_array[0][vars->ally_index].vars)->f689 = 0;
                if (D_0021E8A4 == 0 && coop_campaign_active == 0 && vars->second_scene_started == 0 &&
                    (camera_scene_chain_is_done(vars->first_camera_scene) || !camera_scene_is_running(vars->first_camera_scene)) &&
                    encounter_is_finished(moby_array[0][vars->encounter_index].vars) && is_clear(squad->f1E0) && is_clear(squad->f1E4) &&
                    play_time_frames - message_records[0x694].time > 250 && message_playback_state[0] != 1 && D_0024AE4C[0] <= 0) {
                    camera_scene_start(vars->second_camera_scene);
                    if (vars->switch_moby_index != -1) {
                        moby_call_switch_callback(&moby_array[0][vars->switch_moby_index], 1);
                    }
                    vars->second_scene_started = 1;
                }
                if (D_0021E8A4 == 0 && coop_campaign_active == 0 && vars->second_scene_started == 1 && camera_scene_chain_is_done(vars->second_camera_scene)) {
                    message_request_once_pal(0x2FBF, 0x693, 2);
                }
            } else if (D_0021E8A4 == 0 && coop_campaign_active == 1) {
                if (vars->second_scene_started == 0 && encounter_is_finished(moby_array[0][vars->encounter_index].vars)) {
                    camera_scene_start(vars->second_camera_scene);
                    if (vars->switch_moby_index != -1) {
                        moby_call_switch_callback(&moby_array[0][vars->switch_moby_index], 1);
                    }
                    vars->second_scene_started = 1;
                }
            }
            {
                Hook *hook = class_vtable_get_pal(0x2075, 5, 0x10);

                if (stat_count(0x62B) == 0) {
                    s32 i;
                    Player *p;

                    EACH_PLAYER(i, p) {
                        if (p && flat_distance(p->position, moby_array[0][vars->f3C].position) < 10.0f) {
                            message_request_once_pal(0x2F49, 0x62B, 2);
                        }
                    }
                } else if (D_0021E8A4 == 0 && coop_campaign_active == 1) {
                    if (hook && hook->f0 && hook->f0(&moby_array[0][vars->f3C]) < 1.0f) {
                        message_request_after_delay(0x2F49, 0x62B, 1500, 2);
                    }
                }
                if ((player_action_records[3].count == 0 || play_time_frames - player_action_records[3].time > 1000) && hook && hook->f0 &&
                    hook->f0(&moby_array[0][vars->f3C]) < 1.0f) {
                    {
                        s32 i;
                        Player *p;

                        EACH_PLAYER(i, p) {
                            if (p && cuboid_contains_point(&p->position, vars->f38, 0)) {
                                message_request_once_pal(0x2F9C, 0x672, 2);
                            }
                        }
                    }
                }
            }
            stat_add(0x299);
            if (stat_count(0x62D) == 0) {
                s32 i;
                Player *p;

                EACH_PLAYER(i, p) {
                    if (p && cuboid_contains_point(&p->position, vars->f40, 0)) {
                        message_request_once_pal(0x2F4B, 0x62D, 2);
                    }
                }
            }
            if (stat_count(0x632) == 0) {
                s32 i;
                Player *p;

                EACH_PLAYER(i, p) {
                    if (p && cuboid_contains_point(&p->position, vars->f40, 0)) {
                        message_request_once_pal(0x2F50, 0x632, 2);
                    }
                }
            }
            if (stat_count(0x632) != 0) {
                if (D_0021E8A4 == 0 && coop_campaign_active == 0) {
                    if (challenge_result != 1) {
                        message_request_once_pal(0x2F45, 0x627, 2);
                    } else {
                        message_cancel_pal(0x2F45, 1);
                    }
                } else if (challenge_result != 1) {
                    message_request_once_pal(0x3544, 0x814, 2);
                    message_request_once_pal(0x25B5, 7, 2);
                } else {
                    message_cancel_pal(0x25B5, 1);
                    message_cancel_pal(0x3544, 1);
                }
            }
            if (challenge_result == 1) {
                message_request_once_pal(0x2F44, 0x626, 2);
            }
        } else if (vars->third_visit_id != -1 && level_asset_load_get_current() == vars->third_visit_id) {
            {
                Hook *hook = class_vtable_get_pal(0x208A, 0x13, 0xC);

                if (!hook) {
                    hook = class_vtable_get_pal(0x2766, 0x13, 0xC);
                }
                if (hook && hook->f8 && hook->f4 && !hook->f8(&moby_array[0][vars->f4C])) {
                    s32 i;
                    Player *p;

                    EACH_PLAYER(i, p) {
                        if (p && cuboid_contains_point(&p->position, vars->f50, 0)) {
                            hook->f4(&moby_array[0][vars->f4C]);
                        }
                    }
                }
            }
            {
                Hook *hook = class_vtable_get_pal(0x208A, 0x14, 8);

                if (!hook) {
                    hook = class_vtable_get_pal(0x2766, 0x14, 8);
                }
                if (hook && hook->f4 && hook->f4(&moby_array[0][vars->f4C])) {
                    s32 i;
                    Player *p;

                    EACH_PLAYER(i, p) {
                        if (p && cuboid_contains_point(&p->position, vars->f50, 0)) {
                            message_request_once_pal(0x2963, 0x2DA, 2);
                        }
                    }
                }
            }
            if (stat_count(0x783) != 0) {
                message_request_after_delay(0x2F51, 0x633, 7500, 2);
            }
        } else if (vars->fourth_visit_id != -1 && level_asset_load_get_current() == vars->fourth_visit_id) {
            if (D_0021E8A4 == 0 && coop_campaign_active == 0) {
                message_request_once_pal(0x2FC6, 0x69A, 2);
            }
        } else if (vars->fifth_visit_id != -1 && level_asset_load_get_current() == vars->fifth_visit_id) {
            if (D_0021E8A4 == 0 && coop_campaign_active == 0 && message_records[0x69A].count < 2) {
                message_request_pal(0x2FC6, 0x69A, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
            }
        }
        if (current_mission == 15) {
            message_request_once_after_delay(0x3390, 0x7DB, 250, 2);
        }
        if (current_mission < 8) {
            s32 warned;

            if (bit(level_progress[1].flags, 0) && D_0021E8A4 == 0 && coop_campaign_active == 0 && message_records[0x2DC].count == 0) {
                s32 i;
                Player *p;

                EACH_PLAYER(i, p) {
                    if (p && cuboid_contains_point(&p->position, vars->f6C, 0)) {
                        message_request_once_pal(0x2F2E, 0x613, 2);
                    }
                }
            }
            if (bit(level_progress[13].flags, 3) && (D_00171C94[0] & 0x20000000)) {
                s32 i;
                Player *p;

                EACH_PLAYER(i, p) {
                    if (p && cuboid_contains_point(&p->position, vars->f8C, 0)) {
                        message_request_after_delay(0x2962, 0x2D9, 15000, 2);
                    }
                }
            }
            if (game_is_challenge_mode()) {
                message_request_once_pal(0x2971, 0x2E8, 2);
            }
            warned = 0;
            if (player_progress.fC >= 15000 && player_progress.f23 >= 4) {
                message_request_once_pal(0x2F43, 0x625, 2);
                if (player_progress.f36 <= 0) {
                    warned = 1;
                    message_request_after_delay(0x3327, 0x772, 6000, 2);
                } else {
                    if (D_0021E8A4 == 0 && coop_campaign_active == 0 && message_records[0x690].count == 0) {
                        s32 i;
                        Player *p;

                        EACH_PLAYER(i, p) {
                            if (p && cuboid_contains_point(&p->position, vars->f8C, 0)) {
                                message_request_once_after_delay(0x2FBC, 0x690, 1000, 2);
                            }
                        }
                    }
                    message_cancel_pal(0x3327, 1);
                }
            }
            if (player_progress.fC >= 50000 && player_progress.f21 >= 2) {
                message_request_once_pal(0x2F4A, 0x62C, 2);
                if (player_progress.f36 < 2) {
                    warned = 1;
                    message_request_after_delay(0x3327, 0x772, 6000, 2);
                } else {
                    message_cancel_pal(0x3327, 1);
                }
            }
            if (player_progress.fC >= 100000 && player_progress.f24 >= 2) {
                message_request_once_pal(0x2FA2, 0x677, 2);
                if (player_progress.f36 < 3) {
                    warned = 1;
                    message_request_after_delay(0x3327, 0x772, 6000, 2);
                } else {
                    message_cancel_pal(0x3327, 1);
                }
            }
            if (player_progress.fC >= 150000 && player_progress.f25 >= 2) {
                message_request_once_pal(0x2F91, 0x667, 2);
                if (player_progress.f36 < 4) {
                    warned = 1;
                    message_request_after_delay(0x3327, 0x772, 6000, 2);
                } else {
                    message_cancel_pal(0x3327, 1);
                }
            }
            {
                s32 found = 0;

                if (current_mission > 0 && !warned) {
                    s32 i;

                    for (i = 9; i < 45; i++) {
                        if (bit((level_progress[(current_level - 1) % 20].goals + i)->flags, 2) && !(level_progress[(current_level - 1) % 20].goals + i)->done) {
                            found = 1;
                            break;
                        }
                    }
                    if (found) {
                        if (player_progress.f36 > 0 && message_request_once_pal(0x2C42, 0x587, 2)) {
                            stat_add(0x810);
                        }
                        help_message_show_with_cooldown(0x3540, 0x810, 6000, 2);
                    }
                }
            }
        }
        break;
    }
}
