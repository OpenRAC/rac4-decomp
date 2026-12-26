/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Class {
    u8 pad00[0x10];
    s32 collision;
    u8 pad14[0x30];
    u16 moby_flags;
} Class;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Class *class_data;
    u8 pad28[8];
    union {
        u64 all;
        struct {
            u8 f30;
            u8 pad31;
            s16 f32;
            u16 f34;
        } s;
    } f30;
    u8 pad38[0x64 - 0x38];
    u8 f64;
    u8 f65;
    u8 pad66;
    u8 f67;
    u8 pad68[0x74 - 0x68];
    s16 f74;
    u8 pad76[0x98 - 0x76];
    s32 collision;
    s32 f9C;
    u8 padA0[0xAC - 0xA0];
    void *pvars;
    u8 padB0[8];
    struct Moby *parent;
    s16 class_id;
    u8 fBE;
    u8 padBF;
    vu0_q basis[3];
    vu0_q fF0;
} Moby;

/* Handlers registered for a class of object. */
typedef struct Handler {
    f32 (*get_progress)(Moby *);
    void (*f4)(Moby *);
    void (*f8)(Moby *);
} Handler;

typedef struct Spawner {
    s32 (*f0)(vu0_q, s32);
    u8 pad04[8];
    void (*fC)(Moby *, s32);
    void (*f10)(Moby *, s32);
} Spawner;

typedef struct Notifier {
    u8 pad00[0x18];
    void (*f18)(void);
} Notifier;

typedef struct Side {
    f32 f0;
    u8 pad04[0xC];
    s32 f10;
    u8 pad14[0x14];
    f32 f28;
    u8 pad2C[0x4C];
    s32 f78;
} Side;

typedef struct Lamp {
    u8 pad00[0xC];
    f32 lamp_progress;
    s16 f10;
    s16 f12;
    u8 pad14[8];
    f32 f1C;
} Lamp;

typedef struct Link {
    u8 pad00[0x40];
    s32 f40;
} Link;

typedef struct Turret {
    u8 pad00[0x324];
    s32 f324;
    u8 pad328[0x18];
    f32 f340;
    u8 pad344[8];
    f32 f34C;
} Turret;

typedef struct Health {
    f32 health;
    s32 max_health;
    u8 f8;
    u8 f9;
    u8 fA;
} Health;

typedef struct Door {
    u8 pad00[0x2D0];
    s32 f2D0;
    u8 pad2D4[0x14];
    s32 f2E8;
} Door;

typedef struct Vars {
    f32 initial_progress;
    s32 f4;
    u8 pad08[4];
    Moby *core;
    Handler *progress_methods;
    f32 node_color_phase;
    f32 linked_color_phase;
    s32 prompt_delay;
    Moby *lamp;
    Moby *f24;
    Moby *defense_a;
    Moby *defense_b;
    u8 pad30[0x2B0 - 0x30];
    f32 first_defense_phase;
    f32 second_defense_phase;
    s32 first_linked_index;
    s32 door_index;
    Moby *extra_a;
    Moby *extra_b;
    f32 first_extra_phase;
    f32 second_extra_phase;
    s32 f2D0;
    s32 f2D4;
    s32 f2D8;
    u8 spawned_flags;
    u8 f2DD;
    u8 f2DE;
    u8 pad2DF;
    s32 spawn_step;
    u8 team;
    u8 other_team;
    u8 counted_team;
    u8 is_home_point;
    u8 f2E8;
    u8 f2E9;
    u8 f2EA;
    u8 capture_announced;
    s32 f2EC;
    s32 volume_slot;
    s32 spawner_index;
    s32 second_linked_index;
    s32 restore_timer;
} Vars;

typedef struct Opts {
    u8 pad00[9];
    s8 f09;
    s8 f0A;
    u8 pad0B[2];
    s8 f0D;
    u8 pad0E[8];
    s8 f16;
    u8 pad17[0xC];
    s8 f23;
    u8 pad24[6];
    u8 f2A;
    u8 pad2B[4];
    s8 f2F;
    u8 pad30[0x10];
    u8 capture_points_value;
    u8 loss_points_value;
    u8 home_capture_value;
    u8 home_loss_value;
} Opts;

typedef struct Spots {
    u8 pad00[0x180];
    s32 home_point_index[2];
} Spots;

typedef struct Tbl {
    u8 pad00[0x64];
    s32 f64;
    s32 total_node_count;
    u8 pad6C[0x490 - 0x6C];
    u8 a490[0x580 - 0x490];
    u16 a580[10];
    u8 a594[10];
    u8 a59E[10];
    u8 a5A8[0x5DC - 0x5A8];
    s16 a5DC[10];
    u8 a5F0[12];
    f32 a5FC[(0x658 - 0x5FC) / 4];
    Spots *f658;
} Tbl;

typedef struct Player Player;

typedef struct PlayerVTable {
    u8 pad00[0x4C];
    s32 (*f4C)(Player *);
} PlayerVTable;

struct Player {
    u8 pad00[0x14];
    PlayerVTable *methods;
    u8 pad18[0xA0 - 0x18];
    vu0_q position;
    u8 padB0[0x2EF4 - 0xB0];
    s32 vehicle;
    u8 pad2EF8[0x2F10 - 0x2EF8];
    s32 player_index;
    s32 team;
    u8 pad2F18[0x2FEA - 0x2F18];
    u8 net_slot;
    u8 pad2FEB[0x31F0 - 0x2FEB];
};

typedef struct Hero {
    u8 pad00[0x2EC];
    Moby *f2EC;
    u8 pad2F0[0x25CC - 0x2F0];
    s32 state;
} Hero;

typedef struct Options {
    u8 pad00[5];
    u8 f05;
    u8 pad06[0xA2];
    u8 aA8[0x20];
} Options;

typedef struct Stat {
    u16 count;
    u16 pad2;
    u32 f4;
    u32 level_mask;
} Stat;

typedef struct Colors {
    s32 f0;
    s32 f4;
} Colors;

extern vu0_q capture_point_lamp_offset[];
vu0_q *capture_point_lamp_offset_ptr[1] = {capture_point_lamp_offset};
void *capture_linked_1388_interface = 0;
void *capture_linked_15ee_interface = 0;
Spawner *capture_node_hooks = 0;
void *capture_part_2628_interface = 0;

extern Opts *match_rules[1];
extern Moby *D_002214F4;
extern Moby *D_L01_00222E30;
extern Tbl match_state;
extern s32 multiplayer_match_mode[1];
extern s32 guber_uid_none;
extern Hero *hero_pointers_pal[10];
extern Player hero_list_full_pal[];
extern s32 *hero_count_ptr;
extern s32 game_frame_count;
extern s32 current_level;
extern u32 play_time_frames;
extern Options game_settings;
extern Stat message_records[];
extern s32 session_host_client_id[];
extern Colors D_L01_003BDDC8[];

extern s32 timer_tick_pal(void *);
extern s32 color_mix_pal(s32, s32, f32);
extern s32 message_request_pal(s16, s16, s16, s32, f32, f32, f32, f32);
extern s32 message_request_once_pal(s16, s16, s32);
extern s32 text_get(s32);
extern Moby *moby_spawn_pal(s32, s32);
extern void moby_delete_pal(void *);
extern void *class_vtable_get_pal(s32, s32, s32);
extern void func_00474368(void *, u8, s32);
extern void *moby_get_damage_vars_pal(void *);
extern void moby_copy_placement(void *, void *);
extern void hud_popup_show_text_id(s32, s32);
extern void sound_stop_by_index(s32, void *);
extern void sound_stop_moby_voices(void *, s32);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern void vehicle_event_send(void *, u32, u16, s32);
extern s32 overlay_voice_done_level(void *);
extern void func_L01_005AC970(void *, s32, s32);
extern void func_L01_005DBEC8(s32, s32, s32);
extern s32 func_L01_005DC178(s32);
extern Moby *capture_point_spawn_bolt_crank(void *, s32, s32, f32, f32);
extern void capture_point_hide_links(void *);
extern void capture_point_spawn_corner_mobys(void *);
extern void node_defense_destroy(void *);
extern s32 node_defenses_all_destroyed(void *);
extern void node_marker_update_joints(void *);
extern void node_apply_owner(void *);
extern s32 capture_point_find_nearest_volume(void *);
extern s32 node_defenses_can_respawn(void *);
extern void node_show(void *, s32);
extern void node_hide_or_spawn_drop_beam(void *);
extern void node_restore_state(void *);
extern void node_vehicle_respawn(void *);
extern void node_turret_respawn(void *);
extern void node_turret_set_scale(void *, f32);
extern void message_cancel_pal(s16, s32);
extern void moby_value_set(void *, s32);
extern s32 func_L01_0058A760(void *);
extern void pad_store_pulse_color(void *, void *, s32, s32, f32);
extern s32 sound_voice_is_active(s32, void *);
extern void *vehicle_find_by_moby(void *);
extern s32 moby_make_guber(void *, s32, s32);

#define IS_HIDDEN(m) (((m)->f30.all & ((u64)0x8208 << 29)) != ((u64)0x8200 << 23) || (m)->collision != 0)

static __inline__ void show(Moby *m) {
    m->f30.s.f34 &= 0xFFBE;
    m->f30.s.f34 |= m->class_data->moby_flags & 0x1000;
    m->collision = m->class_data->collision;
}

static __inline__ void hide(Moby *m) {
    m->collision = 0;
    m->f30.s.f34 = (m->f30.s.f34 | 0x41) & 0xEFFF;
    sound_stop_moby_voices(m, 1);
}

static __inline__ s32 first_time(Moby *m) {
    if ((m->fBE ^ 1) & 1) {
        m->fBE |= 1;
        return 1;
    }
    return 0;
}

#define IS_GUN(m) ((m)->class_id == 0x1A63 || (m)->class_id == 0x2555 || (m)->class_id == 0x2556)

#define IS_LAUNCHER(m) ((m)->class_id == 0x20C7 || (m)->class_id == 0x2107 || (m)->class_id == 0x2557)

static __inline__ void count_up(s32 index) {
    if (message_records[index].count <= 0xFFFE) {
        message_records[index].count++;
    }
}

static __inline__ void record(s32 index) {
    Stat *e = &message_records[index];
    u32 v;

    if (e->count <= 0xFFFE) {
        e->count++;
    }
    v = play_time_frames;
    if (e->f4 < v) {
        e->f4 = v;
    }
    e->level_mask = e->level_mask | (1 << ((current_level - 1) % 20)) | 0x80000000;
}

static __inline__ void attach_lamp(Moby *moby, Vars *vars) {
    vars->lamp = moby_spawn_pal(0xE49, 0x30);
    vars->lamp->parent = moby;
    vars->lamp->position = vu0_turn(*capture_point_lamp_offset_ptr[0], moby->basis);
    vars->lamp->position = vu0_add_xyz(vars->lamp->position, moby->position);
    vars->lamp->fF0 = moby->fF0;
    vars->lamp->f30.s.f30 = 0xFF;
}

/* Runs the capture point: sets up its parts, then each frame its turrets, doors, team colours and prompts. */
void capture_point_update(Moby *moby) {
    Vars *vars = moby->pvars;

    if (vars == NULL) {
        if (moby->state == 0) {
            moby->state++;
        }
        return;
    }
    if (vars->f2E9 != 0 && vars->progress_methods != NULL) {
        if (vars->progress_methods->get_progress != NULL && vars->progress_methods->get_progress(vars->core) < 1.0f && sound_voice_is_active(1, moby) == 0) {
            sound_play_moby_pal(1, 4, moby);
        } else if (vars->progress_methods != NULL && vars->progress_methods->get_progress != NULL && vars->progress_methods->get_progress(vars->core) >= 1.0f &&
                   sound_voice_is_active(1, moby) != 0) {
            sound_stop_by_index(1, moby);
        }
    }
    switch (moby->state) {
    case 0:
        if (multiplayer_match_mode[0] != 1) {
            s32 done = 0;
            s32 flag;
            Notifier *n;

            if (func_L01_0058A760(moby) != 0) {
                vars->initial_progress = 1.0f;
                done = 1;
                n = class_vtable_get_pal(0x2682, 0, 0x28);
                if (n != NULL && n->f18 != NULL) {
                    n->f18();
                }
            }
            moby->f30.s.f30 = 0xFF;
            moby->f9C |= 1;
            flag = 0;
            if (!done) {
                flag = vars->f2E8 != 0;
            }
            vars->core = capture_point_spawn_bolt_crank(moby, vars->f4, flag, 3.5f, vars->initial_progress);
            if (vars->f2E9 != 0) {
                Lamp *lamp;

                attach_lamp(moby, vars);
                lamp = vars->lamp->pvars;
                lamp->f10 = 4;
                lamp->f12 = 2;
                lamp->lamp_progress = vars->initial_progress;
            }
            if (vars->core == NULL) {
                func_00474368(moby, 2, -1);
                return;
            }
            vars->progress_methods = class_vtable_get_pal(vars->core->class_id, 5, 0x10);
        } else {
            if (capture_linked_1388_interface == NULL) {
                capture_linked_1388_interface = class_vtable_get_pal(0x1388, 0, 4);
            }
            if (capture_linked_15ee_interface == NULL) {
                capture_linked_15ee_interface = class_vtable_get_pal(0x15EE, 0, 4);
            }
            if (capture_node_hooks == NULL) {
                capture_node_hooks = class_vtable_get_pal(0x261E, 0, 0x14);
            }
            if (capture_part_2628_interface == NULL) {
                capture_part_2628_interface = class_vtable_get_pal(0x2628, 0, 0x20);
            }
            if ((u8)match_rules[0]->f09 == 0) {
                capture_point_hide_links(moby);
                if ((u8)match_rules[0]->f2F == 0 && vars->spawner_index != -1) {
                    Moby *p = D_002214F4 + vars->spawner_index;

                    if (p != NULL && p->class_id == 0x261E && capture_node_hooks != NULL && capture_node_hooks->fC != NULL) {
                        capture_node_hooks->fC(p, 0x261F);
                    }
                }
                moby_delete_pal(moby);
                return;
            }
            moby_make_guber(moby, -1, 1);
            vars->f2D8 = guber_uid_none;
            vars->f2DD = match_rules[0]->f23 != 0;
            if (match_rules[0]->f2A == 1) {
                moby->f74 = 1;
                moby->f9C = 0;
            } else {
                moby->f9C = 1;
            }
        }
        vars->f24 = moby_spawn_pal(0x20BB, 0x80);
        moby_copy_placement(vars->f24, moby);
        moby->f30.s.f34 &= 0xFFBF;
        if (multiplayer_match_mode[0] == 1) {
            Lamp *lamp;

            moby->f30.s.f30 = 0xFF;
            moby->f30.s.f32 = 0xFF;
            moby->f64 = 0xF;
            moby->f65 = 0x1E;
            attach_lamp(moby, vars);
            lamp = vars->lamp->pvars;
            lamp->f10 = 10;
            lamp->f12 = 10;
            lamp->lamp_progress = vars->initial_progress;
            vars->restore_timer = 0;
            if (vars->spawner_index <= 0) {
                if (capture_node_hooks != NULL && capture_node_hooks->f0 != NULL) {
                    Moby *found = (Moby *)capture_node_hooks->f0(moby->position, overlay_voice_done_level(moby));

                    if (found != NULL) {
                        Moby *p;
                        s32 n;

                        for (p = D_002214F4, n = 0; p != D_L01_00222E30; n++, p++) {
                            if (p == found) {
                                Link *link = p->pvars;

                                if (link != NULL && link->f40 == overlay_voice_done_level(moby)) {
                                    vars->spawner_index = n;
                                    break;
                                }
                            }
                        }
                    }
                }
            } else {
                Moby *p = D_002214F4 + vars->spawner_index;

                if (p != NULL && p->class_id == 0x261E) {
                    Link *link = p->pvars;

                    if (link != NULL) {
                        link->f40 = overlay_voice_done_level(moby);
                    }
                }
            }
            capture_point_hide_links(moby);
            if ((u8)match_rules[0]->f2F == 0 && vars->spawner_index != -1) {
                Moby *p = D_002214F4 + vars->spawner_index;

                if (p != NULL && p->class_id == 0x261E && capture_node_hooks != NULL && capture_node_hooks->fC != NULL) {
                    capture_node_hooks->fC(p, 0x261F);
                }
            }
            if (vars->volume_slot == -1) {
                vars->volume_slot = capture_point_find_nearest_volume(moby);
            }
            vars->team = 10;
            vars->other_team = 10;
            vars->counted_team = 10;
            if (match_rules[0]->f23 != 0) {
                node_hide_or_spawn_drop_beam(moby);
            }
            if (match_rules[0]->f0A != 0) {
                {
                s32 i;

                for (i = 0; i < 2; i++) {
                    if (match_state.f658->home_point_index[i] != -1 && moby == D_002214F4 + match_state.f658->home_point_index[i]) {
                        vars->is_home_point = 1;
                        vars->team = vars->other_team = vars->counted_team = i;
                        match_state.a5F0[i] = 1;
                    }
                }
                }
            }
        }
        func_00474368(moby, 1, -1);
        break;
    case 1:
        if (multiplayer_match_mode[0] == 1) {
            if (vars->f2DD == 0 && IS_HIDDEN(moby)) {
                if (match_rules[0]->f23 != 0) {
                    if (vars->team == 10) {
                        func_L01_005AC970(moby, 0x13, -1);
                    } else {
                        func_L01_005AC970(moby, 0x10, vars->team);
                    }
                } else {
                    func_L01_005AC970(moby, 0x10, vars->team != 10 ? vars->team : -1);
                }
            }
        } else {
            s32 near = 0;
            f32 progress;

            {
            Hero *hero;
            s32 i;

            for (i = 0, hero = hero_pointers_pal[0]; i < 10; i++, hero = hero_pointers_pal[i]) {
                if (hero != NULL && hero->f2EC == moby && hero->state != 0x37 &&
                    vars->progress_methods->get_progress(vars->core) < 1.0f) {
                    if (vars->prompt_delay == 0) {
                        hud_popup_show_text_id(i, 0xC13);
                    }
                    near = 1;
                    timer_tick_pal(&vars->prompt_delay);
                }
            }
            }
            if (!near) {
                vars->prompt_delay = 0x64;
            }
            progress = vars->progress_methods->get_progress(vars->core);
            if (vars->core != NULL && vars->f2EA != 0 && progress < 1.0f) {
                func_L01_005AC970(moby, 0x11, -1);
            }
        }
        if (multiplayer_match_mode[0] == 1) {
            s32 low;
            s32 high;
            f32 progress;

            if (first_time(moby)) {
                capture_point_spawn_corner_mobys(moby);
                if (match_rules[0]->f23 != 0) {
                    node_hide_or_spawn_drop_beam(moby);
                }
                if (match_rules[0]->f0A != 0) {
                    node_restore_state(moby);
                }
            }
            if (vars->restore_timer > 0) {
                timer_tick_pal(&vars->restore_timer);
                if (vars->restore_timer <= 0) {
                    node_show(moby, 1);
                    if (!(vars->spawned_flags & 0x10) && vars->spawn_step == 1) {
                        vars->spawn_step = 6;
                    }
                }
            }
            node_apply_owner(moby);
            if (game_settings.f05 != 0 && (game_frame_count & 3) == (((s32)moby >> 8) & 3) && match_rules[0]->f2A == 1 &&
                vars->f2DD == 0 && IS_HIDDEN(moby) && node_defenses_all_destroyed(moby) == 1) {
                {
                Player *p;
                s32 i;

                for (i = 0, p = hero_list_full_pal; i < *hero_count_ptr; i++, p = &hero_list_full_pal[i]) {
                    if (func_L01_005DC178(p->methods->f4C(p)) & 0x20) {
                        if (game_settings.aA8[p->player_index] == 0) {
                            if (message_records[0x610].count == 0 && vars->team != p->team && p->vehicle == 0) {
                                vu0_q distance[1];
                                vu0_q delta = vu0_sub_xyz(p->position, moby->position);

                                distance[0] = vu0_reduce_xyz(vu0_square(delta), vu0_ones());
                                if (vu0_read_x(distance[0]) < 100.0f) {
                                    message_request_once_pal(0x3341, 0x78C, 2);
                                    func_L01_005DBEC8(p->net_slot, text_get(0x2E9F), 0x96);
                                    count_up(0x610);
                                }
                            }
                        } else {
                            if (message_records[0x60E].count == 0 && vars->team != p->team && p->vehicle == 0) {
                                vu0_q distance[1];
                                vu0_q delta = vu0_sub_xyz(p->position, moby->position);

                                distance[0] = vu0_reduce_xyz(vu0_square(delta), vu0_ones());
                                if (vu0_read_x(distance[0]) < 100.0f) {
                                    message_request_once_pal(0x2F78, 0x659, 2);
                                    func_L01_005DBEC8(p->net_slot, text_get(0x2E9D), 0x96);
                                    count_up(0x60E);
                                }
                            }
                        }
                    }
                }
                }
            }
            if (node_defenses_can_respawn(moby) == 1 && vars->spawn_step == 1) {
                vars->spawn_step = 7;
            }
            if (vars->core != NULL) {
                progress = *(f32 *)vars->core->pvars;
                if (vars->team != 10) {
                    progress = (progress + 1.0f) * 0.5f;
                    if (vars->other_team < vars->team) {
                        progress = 1.0f - progress;
                    }
                } else if (progress < 0.0f) {
                    progress = -progress;
                }
            } else {
                progress = 0.0f;
            }
            if (vars->team != 10) {
                if ((u8)match_rules[0]->f0A == 0) {
                    if (vars->extra_a == NULL && match_state.a594[vars->team] == 1 && ((vars->spawned_flags ^ 1) & 1)) {
                        if (vars->spawn_step == 1) {
                            vars->spawn_step = 2;
                        }
                    } else if (vars->extra_a != NULL && match_state.a594[vars->team] == 1 && ((vars->spawned_flags ^ 1) & 1)) {
                        vars->extra_a->f30.s.f34 &= 0xFFBE;
                        vars->extra_a->f30.s.f34 |= vars->extra_a->class_data->moby_flags & 0x1000;
                        vars->extra_a->collision = vars->extra_a->class_data->collision;
                        vars->extra_b->f30.s.f34 &= 0xFFBE;
                        vars->extra_b->f30.s.f34 |= vars->extra_b->class_data->moby_flags & 0x1000;
                        vars->extra_b->collision = vars->extra_b->class_data->collision;
                        vars->spawned_flags |= 1;
                    } else if (vars->extra_a != NULL && match_state.a594[vars->team] != 1 && (vars->spawned_flags & 1)) {
                        vars->extra_a->f30.s.f34 |= 0x41;
                        vars->extra_a->f30.s.f34 &= 0xEFFF;
                        vars->extra_a->collision = 0;
                        sound_stop_moby_voices(vars->extra_a, 1);
                        vars->extra_b->f30.s.f34 |= 0x41;
                        vars->extra_b->f30.s.f34 &= 0xEFFF;
                        vars->extra_b->collision = 0;
                        sound_stop_moby_voices(vars->extra_b, 1);
                        vars->spawned_flags &= 0xFE;
                    }
                    if (match_state.a594[vars->team] == 2 && match_state.a5A8[vars->team] != 1 && vars->defense_a != NULL &&
                        vars->defense_a->class_id != 0x2556 && vars->spawn_step == 1) {
                        node_defense_destroy(vars->defense_a);
                        node_defense_destroy(vars->defense_b);
                        vars->defense_a = NULL;
                        vars->defense_b = NULL;
                        if (!(vars->spawned_flags & 2)) {
                            vars->spawn_step = 3;
                        }
                    }
                    if (match_state.a594[vars->team] != 2 && vars->defense_a != NULL && vars->defense_a->class_id == 0x2556) {
                        node_defense_destroy(vars->defense_a);
                        node_defense_destroy(vars->defense_b);
                        vars->defense_a = NULL;
                        vars->defense_b = NULL;
                    }
                    if (vars->defense_a != NULL && IS_GUN(vars->defense_a)) {
                        s32 health = 0x28;
                        s8 rate = 8;
                        f32 range = 16.0f;
                        f32 scale = 1.0f;
                        Health *h;
                        Turret *t;

                        if (match_state.a594[vars->team] == 2) {
                            health = 0x50;
                            range = 20.0f;
                            rate = 0x14;
                        } else if (match_state.a594[vars->team] == 1) {
                            health = 0x46;
                        }
                        h = moby_get_damage_vars_pal(vars->defense_a);
                        if (h->max_health != health) {
                            h->max_health = health;
                            if (h->health > 0.0f) {
                                h->health = health;
                            }
                            h->f8 = rate;
                            h->f9 = rate;
                            h->fA = rate;
                            h = moby_get_damage_vars_pal(vars->defense_b);
                            h->max_health = health;
                            if (h->health > 0.0f) {
                                h->health = health;
                            }
                            h->f8 = rate;
                            h->f9 = rate;
                            h->fA = rate;
                            node_turret_set_scale(vars->defense_a, scale);
                            node_turret_set_scale(vars->defense_b, scale);
                            t = vars->defense_a->pvars;
                            t->f324 = rate;
                            t->f34C = range;
                            t->f340 = range;
                            t = vars->defense_b->pvars;
                            t->f324 = rate;
                            t->f34C = range;
                            t->f340 = range;
                        }
                    }
                    {
                    s32 i;

                    for (i = 0; i < 2; i++) {
                        s32 idx = i == 0 ? vars->first_linked_index : vars->second_linked_index;

                        if (idx != -1 && match_rules[0]->f0D != 0) {
                            Moby *p = D_002214F4 + idx;
                            Handler *h = class_vtable_get_pal(p->class_id, 7, 0xC);

                            if (h != NULL) {
                                if (match_state.a59E[vars->team] == 1 || match_rules[0]->f23 != 0) {
                                    h->f4(p);
                                } else {
                                    h->f8(p);
                                }
                            }
                        }
                    }
                    }
                    if (vars->f2EC != -1) {
                        Moby *p = D_002214F4 + vars->f2EC;

                        if (p != NULL && p->class_id == 0x10C3) {
                            if (match_state.a59E[vars->team] == 2) {
                                show(p);
                            } else {
                                hide(p);
                            }
                        }
                    }
                    if (vars->core != NULL && match_rules[0]->f2A == 0 && vars->core->class_id == 0x1A27) {
                        Side *side = vars->core->pvars;

                        if (side->f10 == -1) {
                            f32 speed = match_state.a59E[vars->team] == 3 ? 5.0f : 3.0f;

                            side->f28 = speed * 0.5f;
                        }
                    }
                    if (match_state.a59E[vars->team] == 4) {
                        if (!(vars->spawned_flags & 8) && vars->spawn_step == 1) {
                            vars->spawn_step = 5;
                        }
                        if (vars->spawner_index != -1) {
                            Moby *p = D_002214F4 + vars->spawner_index;

                            if (p != NULL && p->class_id == 0x261E && capture_node_hooks != NULL && capture_node_hooks->f10 != NULL) {
                                capture_node_hooks->f10(p, 0x2628);
                            }
                        }
                    }
                    if (match_state.a59E[vars->team] != 4 && vars->spawner_index != -1) {
                        Moby *p = D_002214F4 + vars->spawner_index;

                        if (p != NULL && p->class_id == 0x261E && capture_node_hooks != NULL && capture_node_hooks->fC != NULL) {
                            capture_node_hooks->fC(p, 0x2628);
                        }
                    }
                    if (match_state.a5A8[vars->team] == 1 && vars->defense_a != NULL && IS_GUN(vars->defense_a) && vars->spawn_step == 1) {
                        node_defense_destroy(vars->defense_a);
                        node_defense_destroy(vars->defense_b);
                        vars->defense_a = NULL;
                        vars->defense_b = NULL;
                        if (!(vars->spawned_flags & 4)) {
                            vars->spawn_step = 4;
                        }
                    }
                    if (match_state.a5A8[vars->team] != 1 && vars->defense_a != NULL && IS_LAUNCHER(vars->defense_a)) {
                        node_defense_destroy(vars->defense_a);
                        node_defense_destroy(vars->defense_b);
                        vars->defense_a = NULL;
                        vars->defense_b = NULL;
                    }
                    if (vars->f2D4 != -1) {
                        Moby *p = D_002214F4 + vars->f2D4;

                        if (match_state.a5A8[vars->team] == 2) {
                            show(p);
                        } else {
                            hide(p);
                        }
                    }
                    if (vars->f2D0 != -1) {
                        Moby *p = D_002214F4 + vars->f2D0;

                        if (match_state.a5A8[vars->team] == 4) {
                            show(p);
                        } else {
                            hide(p);
                        }
                    }
                    if (vars->door_index != -1) {
                        Moby *p = D_002214F4 + vars->door_index;

                        if (match_state.a5A8[vars->team] == 3) {
                            if (p->f67 == 8) {
                                Door *door;

                                p->f67 = 7;
                                door = vehicle_find_by_moby(p);
                                if (door != NULL) {
                                    door->f2D0 = 1;
                                }
                            }
                        } else if (p->f67 == 7) {
                            p->f67 = 8;
                        } else if (p->f67 != 8) {
                            Door *door = vehicle_find_by_moby(p);

                            if (door != NULL) {
                                door->f2E8 = 0;
                                if (p->f67 != 9 && p->f67 != 10 && p->f67 != 11) {
                                    vehicle_event_send(door, -1, 6, session_host_client_id[0]);
                                }
                            }
                        }
                    }
                }
                if (vars->team != 10 && match_rules[0]->f0A != 0) {
                    if (vars->defense_a == NULL && vars->is_home_point != 0 && vars->spawn_step == 1 && !(vars->spawned_flags & 4)) {
                        vars->spawn_step = 4;
                    }
                    if (vars->extra_a == NULL && vars->is_home_point != 0 && vars->spawn_step == 1 && ((vars->spawned_flags ^ 1) & 1)) {
                        vars->spawn_step = 2;
                    }
                }
            }
            if (vars->core != NULL && vars->core->f67 != 0 && vars->counted_team != vars->team && match_state.f64 == 0) {
                Side *side;

                if (vars->counted_team != 10) {
                    if ((u8)match_rules[0]->f0A == 0 || vars->is_home_point != 0) {
                        match_state.a5F0[vars->counted_team]--;
                    }
                    if (match_rules[0]->f16 != 0 && match_state.total_node_count > 0) {
                        match_state.a5FC[vars->counted_team] = (f32)match_state.a5F0[vars->counted_team] / (f32)match_state.total_node_count;
                    }
                }
                if (vars->team != 10) {
                    if ((u8)match_rules[0]->f0A == 0 || vars->is_home_point != 0) {
                        match_state.a5F0[vars->team]++;
                    }
                    if (match_rules[0]->f16 != 0 && match_state.total_node_count > 0) {
                        match_state.a5FC[vars->team] = (f32)match_state.a5F0[vars->team] / (f32)match_state.total_node_count;
                    }
                }
                if (vars->counted_team != 10) {
                    if (vars->is_home_point != 0) {
                        match_state.a580[vars->counted_team] -= match_rules[0]->home_loss_value * 10;
                    } else {
                        match_state.a580[vars->counted_team] -= match_rules[0]->loss_points_value;
                    }
                    if (match_state.a5DC[vars->counted_team] > 0) {
                        match_state.a5DC[vars->counted_team]--;
                    }
                }
                if (vars->team != 10) {
                    if (vars->is_home_point != 0) {
                        match_state.a580[vars->team] += match_rules[0]->home_capture_value * 10;
                    } else {
                        match_state.a580[vars->team] += match_rules[0]->capture_points_value;
                    }
                    match_state.a5DC[vars->team]++;
                }
                side = vars->core->pvars;
                if (side != NULL && (u32)side->f10 < 10) {
                    match_state.a490[side->f10]++;
                }
                if (vars->defense_a != NULL) {
                    if (IS_GUN(vars->defense_a)) {
                        node_turret_respawn(vars->defense_a);
                        node_turret_respawn(vars->defense_b);
                    } else if (IS_LAUNCHER(vars->defense_a)) {
                        node_vehicle_respawn(vars->defense_a);
                        node_vehicle_respawn(vars->defense_b);
                    }
                }
                if (vars->extra_a != NULL && IS_GUN(vars->extra_a)) {
                    if (vars->team != 10 && match_state.a594[vars->team] == 1) {
                        node_turret_respawn(vars->extra_a);
                        node_turret_respawn(vars->extra_b);
                    } else {
                        node_defense_destroy(vars->extra_a);
                        node_defense_destroy(vars->extra_b);
                    }
                }
                if (vars->lamp != NULL) {
                    ((Lamp *)vars->lamp->pvars)->f1C = 1.0f;
                }
                {
                Player *p;
                s32 i;

                for (i = 0, p = hero_list_full_pal; i < *hero_count_ptr; i++, p = &hero_list_full_pal[i]) {
                    s32 sound = -1;

                    if (p->team == vars->team) {
                        s32 owner = -1;

                        side = vars->core->pvars;
                        if (side != NULL) {
                            owner = side->f10;
                        }
                        sound = 0x2312;
                        if (p->player_index == owner) {
                            s32 count = match_state.a490[p->player_index];

                            sound = 0x230E;
                            if ((u8)match_rules[0]->f0A == 0) {
                                if (count > 0) {
                                    if (message_records[0x315].count == 0) {
                                        message_request_once_pal(0x299E, 0x315, 2);
                                    } else if (message_records[0x63B].count == 0) {
                                        message_request_once_pal(0x2F5A, 0x63B, 2);
                                    } else {
                                        message_request_pal(0x299F, 0x316, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                                    }
                                }
                            } else {
                                message_request_pal(0x299F, 0x316, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                            }
                        }
                    } else if (p->team == vars->counted_team) {
                        sound = 0x2311;
                        message_request_pal(0x29A1, 0x318, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                    }
                    if (sound != -1) {
                        hud_popup_show_text_id(p->net_slot, sound);
                    }
                }
                }
                vars->core->f67 = 0;
            } else if (vars->core != NULL && vars->core->f67 != 0 && vars->counted_team == vars->team && match_state.f64 == 0) {
                vars->core->f67 = 0;
            }
            low = D_L01_003BDDC8[vars->team].f0;
            high = D_L01_003BDDC8[vars->team].f4;
            if (vars->defense_a != NULL) {
                pad_store_pulse_color(vars->defense_b, &vars->second_defense_phase, low, high, 0.09424779f);
                pad_store_pulse_color(vars->defense_a, &vars->first_defense_phase, low, high, 0.09424779f);
            }
            if (vars->extra_a != NULL) {
                pad_store_pulse_color(vars->extra_b, &vars->second_extra_phase, low, high, 0.09424779f);
                pad_store_pulse_color(vars->extra_a, &vars->first_extra_phase, low, high, 0.09424779f);
            }
            {
            s32 i;

            for (i = 0; i < 2; i++) {
                s32 idx = i == 0 ? vars->first_linked_index : vars->second_linked_index;

                if (idx != -1) {
                    Moby *p = D_002214F4 + idx;
                    s32 from;
                    s32 to;
                    f32 old;

                    if (vars->team != 10 && match_state.a59E[vars->team] == 1) {
                        to = high;
                        from = low;
                    } else {
                        to = color_mix_pal(high & 0xFF000000, high, 0.3f);
                        from = color_mix_pal(low & 0xFF000000, low, 0.3f);
                    }
                    old = vars->linked_color_phase;
                    pad_store_pulse_color(p, &vars->linked_color_phase, from, to, 0.09424779f);
                    if (old > 0.0f && vars->linked_color_phase < 0.0f) {
                        sound_play_moby_pal(0, 0, p);
                    }
                }
            }
            }
            if (vars->f2DD == 0) {
                pad_store_pulse_color(moby, &vars->node_color_phase, low, high, 0.12566371f);
            }
            if (vars->core != NULL) {
                node_marker_update_joints(moby);
            }
        } else {
            f32 progress = vars->progress_methods->get_progress(vars->core);
            s32 from;
            s32 to;

            if (current_level == 8 || current_level == 0x1C || current_level == 0x30 || current_level == 0x44 || current_level == 6 ||
                current_level == 0x1A || current_level == 0x2E || current_level == 0x42) {
                from = color_mix_pal(0xFF707080, 0xFF204080, progress);
                to = color_mix_pal(0x4F204070, 0x4F102040, progress);
            } else {
                from = color_mix_pal(0xFF804020, 0xFF204080, progress);
                to = color_mix_pal(0x4FFF8040, 0x4F102040, progress);
            }
            pad_store_pulse_color(moby, &vars->node_color_phase, from, to, 0.12566371f);
            if (vars->lamp != NULL) {
                ((Lamp *)vars->lamp->pvars)->lamp_progress = progress;
            }
            node_marker_update_joints(moby);
            if (vars->capture_announced == 0 && progress >= 1.0f) {
                if (current_level == 2 || current_level == 0x16) {
                    message_cancel_pal(0x2FBD, 1);
                    message_cancel_pal(0x31FF, 1);
                    record(0x691);
                    record(0x706);
                }
                if (((Side *)vars->core->pvars)->f78 != -1) {
                    Notifier *n = class_vtable_get_pal(0x2682, 0, 0x28);

                    if (n != NULL && n->f18 != NULL) {
                        n->f18();
                    }
                }
                if (vars->f2DE != 0) {
                    moby_value_set(moby, 1);
                }
                vars->capture_announced = 1;
                if (game_frame_count >= 6) {
                    sound_play_moby_pal(0, 0, moby);
                }
            }
        }
        break;
    }
}
