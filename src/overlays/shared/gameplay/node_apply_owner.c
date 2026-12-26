#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Class {
    u8 pad00[0x10];
    s32 collision;
    u8 pad14[0x30];
    u16 moby_flags;
} Class;

typedef struct Moby {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[3];
    Class *class_data;
    struct Moby *next_moby;
    u8 pad2C[8];
    u16 mode_bits;
    u8 pad36[0x98 - 0x36];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    void *pvars;
    u8 padB0[0xC];
    s16 class_id;
    u8 padBE[0x100 - 0xBE];
} Moby;

/* Handlers registered for a class of object. */
typedef struct Handler {
    void (*set_team)(Moby *, s32);
    void (*f4)(Moby *);
    void (*f8)(Moby *, s32);
} Handler;

typedef struct Lamp {
    u8 pad00[0xC];
    f32 progress;
    s16 team;
    s16 other_team;
} Lamp;

typedef struct Capture {
    f32 progress;
    s32 team;
    s32 other_team;
    s32 fC;
} Capture;

typedef struct Vehicle {
    u8 pad00[0x54];
    s32 f54;
    u8 f58;
    u8 f59;
    u8 f5A;
    u8 pad5B[0x21C - 0x5B];
    s32 team;
    s32 f220;
} Vehicle;

typedef struct Turret {
    u8 pad00[0x50];
    f32 health;
    s32 max_health;
    u8 pad58[0x31C - 0x58];
    s32 team;
    u8 pad320[0x34];
    s32 f354;
} Turret;

typedef struct Door {
    u8 pad00[0x44];
    s32 lamp_team;
    u8 pad48[0x134 - 0x48];
    s32 owner_team;
} Door;

typedef struct Vars {
    u8 pad00[0xC];
    Moby *capture_point;
    u8 pad10[0x10];
    Moby *lamp;
    Moby *f24;
    Moby *first_defense;
    Moby *second_defense;
    u8 pad30[0x2B8 - 0x30];
    s32 first_linked_index;
    s32 door_index;
    Moby *first_extra_turret;
    Moby *second_extra_turret;
    u8 pad2C8[8];
    s32 f2D0;
    s32 f2D4;
    s32 f2D8;
    u8 f2DC;
    u8 pad2DD[7];
    u8 team;
    u8 other_team;
    u8 previous_team;
    u8 is_home_point;
    u8 pad2E8[4];
    s32 f2EC;
    s32 f2F0;
    s32 spawner_index;
    s32 second_linked_index;
} Vars;

typedef struct Opts {
    u8 pad00[0xA];
    s8 f0A;
    u8 pad0B[2];
    s8 f0D;
    u8 pad0E[0x15];
    s8 f23;
} Opts;

typedef struct Tbl {
    u8 pad00[0x594];
    u8 a594[0x14];
    u8 a5A8[0x14];
} Tbl;

Handler *capture_linked_1388_interface = 0;
Handler *capture_linked_15ee_interface = 0;
Handler *capture_node_hooks = 0;

extern Opts *match_rules;
extern Moby *moby_array;
extern Moby *moby_active_list_head;
extern Tbl match_state;
extern s32 game_frame_count;

extern Handler *class_vtable_get(s32, s32, s32);
extern s32 overlay_voice_done_level(void *);
extern s32 node_turret_is_in_line(Moby *, Moby *);
extern void node_hide_or_spawn_drop_beam(void *);
extern void node_restore_state(void *);
extern void node_vehicle_respawn(void *);
extern void node_turret_respawn(void *);

/* Shows an object that was hidden. */
static __inline__ void show(Moby *m) {
    m->mode_bits &= 0xFFBE;
    m->mode_bits |= m->class_data->moby_flags & 0x1000;
    m->collision = m->class_data->collision;
}

/* Whether an object is one of the turrets that a team of this kind gets. */
static __inline__ s32 is_turret(Vars *vars, Moby *p) {
    u8 none = 10;

    if (vars->team != none && match_state.a594[vars->team] == 2) {
        return p->class_id == 0x2556;
    }
    return p->class_id == 0x1A63 || p->class_id == 0x2555 || p->class_id == 0x2556;
}

/* Takes the owner of a node from its capture point, and gives the node's vehicles, turrets, doors and lamps that owner. */
void node_apply_owner(Moby *node) {
    Vars *vars = node->pvars;
    Moby *other;
    f32 progress;
    s32 i;

    vars->previous_team = vars->team;
    if (vars->capture_point == NULL) {
        for (other = moby_active_list_head; other != NULL; other = other->next_moby) {
            if (other->class_id == 0x253A || other->class_id == 0x1A27) {
                Capture *capture = other->pvars;

                if (capture->fC == overlay_voice_done_level(node)) {
                    vars->capture_point = other;
                    if (match_rules->f23 != 0) {
                        node_hide_or_spawn_drop_beam(node);
                    }
                    if (match_rules->f0A != 0) {
                        if (vars->capture_point->state != 0) {
                            node_restore_state(node);
                        } else {
                            vars->capture_point = NULL;
                        }
                    }
                }
            }
        }
    }
    if (vars->capture_point != NULL) {
        Capture *capture = vars->capture_point->pvars;

        if ((u8)match_rules->f0A == 0 || vars->is_home_point == 0 || capture->team != 10) {
            vars->team = capture->team;
            vars->other_team = capture->other_team;
        }
        progress = capture->progress;
        if (vars->team != 10) {
            progress = (progress + 1.0f) * 0.5f;
            if (vars->other_team < vars->team) {
                progress = 1.0f - progress;
            }
        } else {
            if (progress < 0.0f) {
                progress = -progress;
            }
        }
    } else {
        if ((u8)match_rules->f0A == 0 || vars->is_home_point == 0) {
            vars->other_team = vars->team = 10;
        }
        progress = 0.0f;
    }
    {
        Lamp *lamp = vars->lamp->pvars;

        lamp->team = vars->team;
        lamp->other_team = vars->other_team;
        lamp->progress = progress;
    }
    if (vars->first_defense != NULL) {
        if (vars->first_defense->class_id == 0x1A63 || vars->first_defense->class_id == 0x2555 || vars->first_defense->class_id == 0x2556) {
            ((Turret *)vars->first_defense->pvars)->team = vars->team;
            ((Turret *)vars->second_defense->pvars)->team = vars->team;
        } else if (vars->first_defense->class_id == 0x20C7 || vars->first_defense->class_id == 0x2107 || vars->first_defense->class_id == 0x2557) {
            ((Vehicle *)vars->first_defense->pvars)->team = vars->team;
            ((Vehicle *)vars->second_defense->pvars)->team = vars->team;
        }
    } else {
        for (other = moby_active_list_head; other != NULL; other = other->next_moby) {
            u8 none = 10;
            u8 land = 1;
            u8 both = 2;

            if (vars->team != none && match_state.a5A8[vars->team] == land) {
                if ((vars->f2DC & 4) && (other->class_id == 0x20C7 || other->class_id == 0x2107 || other->class_id == 0x2557)) {
                    Vehicle *v = other->pvars;
                    f32 health = 50.0f;
                    s32 time = 20;

                    if (match_state.a594[vars->team] == both) {
                        health = 70.0f;
                        time = 30;
                    }
                    if (v->f220 == overlay_voice_done_level(node) && vars->first_defense == NULL) {
                        vars->first_defense = other;
                        v->f54 = health + health;
                        v->f5A = v->f59 = v->f58 = time;
                        node_vehicle_respawn(vars->first_defense);
                        v->team = vars->team;
                    } else if (v->f220 == overlay_voice_done_level(node) && vars->second_defense == NULL) {
                        vars->second_defense = other;
                        v->f54 = health + health;
                        v->f5A = v->f59 = v->f58 = time;
                        node_vehicle_respawn(vars->second_defense);
                        v->team = vars->team;
                    }
                }
            } else if (is_turret(vars, other)) {
                Turret *t = other->pvars;

                if (t->f354 == overlay_voice_done_level(node) && !node_turret_is_in_line(node, other) && vars->first_defense == NULL &&
                    other != vars->first_extra_turret && other != vars->second_extra_turret) {
                    vars->first_defense = other;
                    t->max_health = 40;
                    node_turret_respawn(vars->first_defense);
                    t->team = vars->team;
                } else if (t->f354 == overlay_voice_done_level(node) && !node_turret_is_in_line(node, other) && vars->second_defense == NULL &&
                           other != vars->first_extra_turret && other != vars->second_extra_turret) {
                    vars->second_defense = other;
                    t->max_health = 40;
                    node_turret_respawn(vars->second_defense);
                    t->team = vars->team;
                }
            }
        }
    }
    if (vars->first_extra_turret != NULL && vars->second_extra_turret != NULL) {
        if (vars->first_extra_turret->class_id == 0x1A63 || vars->first_extra_turret->class_id == 0x2555 || vars->first_extra_turret->class_id == 0x2556) {
            ((Turret *)vars->first_extra_turret->pvars)->team = vars->team;
            ((Turret *)vars->second_extra_turret->pvars)->team = vars->team;
        }
    } else if (vars->f2DC & 1) {
        Moby *q;

        for (q = moby_active_list_head; q != NULL; q = q->next_moby) {
            if (q->class_id == 0x1A63 || q->class_id == 0x2555 || q->class_id == 0x2556) {
                Turret *t = q->pvars;

                if (t->f354 == overlay_voice_done_level(node) && node_turret_is_in_line(node, q) && vars->first_extra_turret == NULL &&
                    q != vars->first_defense && q != vars->second_defense) {
                    vars->first_extra_turret = q;
                    t->max_health = 70;
                    t->health = 70.0f;
                } else if (t->f354 == overlay_voice_done_level(node) && node_turret_is_in_line(node, q) && vars->second_extra_turret == NULL &&
                           q != vars->first_defense && q != vars->second_defense) {
                    vars->second_extra_turret = q;
                    t->max_health = 70;
                    t->health = 70.0f;
                } else {
                    continue;
                }
                t->team = vars->team;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        s32 idx = i == 0 ? vars->first_linked_index : vars->second_linked_index;

        if (idx != -1 && match_rules->f0D != 0) {
            Moby *q = moby_array + idx;
            Handler *handler = class_vtable_get(q->class_id, 7, 12);

            if (handler != NULL) {
                handler->set_team(q, vars->team);
                if (match_rules->f0A != 0 && match_rules->f0D != 0 && vars->is_home_point == 0 && vars->team != 10) {
                    handler->f4(q);
                    show(q);
                }
            }
        }
    }
    if ((game_frame_count & 3) == (((s32)node >> 8) & 3)) {
        if (vars->f2D4 != -1) {
            Moby *q = moby_array + vars->f2D4;

            if (q != NULL && q->class_id == 0x1388 && capture_linked_1388_interface != NULL && capture_linked_1388_interface->set_team != NULL) {
                capture_linked_1388_interface->set_team(q, vars->team);
            }
        }
        if (vars->f2D0 != -1) {
            Moby *q = moby_array + vars->f2D0;

            if (q != NULL && q->class_id == 0x15EE && capture_linked_15ee_interface != NULL && capture_linked_15ee_interface->set_team != NULL) {
                capture_linked_15ee_interface->set_team(q, vars->team);
            }
        }
        if (vars->door_index != -1) {
            Moby *q = moby_array + vars->door_index;

            if (q != NULL && q->class_id == 0x10C2) {
                ((Door *)q->pvars)->owner_team = vars->team;
            }
        }
        if (vars->f2EC != -1) {
            Moby *q = moby_array + vars->f2EC;

            if (q != NULL && q->class_id == 0x10C3) {
                ((Door *)q->pvars)->lamp_team = vars->team;
            }
        }
        if (vars->spawner_index != -1) {
            Moby *q = moby_array + vars->spawner_index;

            if (q != NULL && q->class_id == 0x261E && capture_node_hooks != NULL && capture_node_hooks->f8 != NULL) {
                capture_node_hooks->f8(q, vars->team);
            }
        }
    }
}
