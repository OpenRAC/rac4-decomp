/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    s32 collision;
    u8 pad14[0x44 - 0x14];
    u16 moby_flags;
} Class;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Class *class_data;
    u8 pad28[0x30 - 0x28];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 flags;
    u16 f36;
    u8 pad38[0x48 - 0x38];
    f32 anim_speed;
    u8 pad4C[0x54 - 0x4C];
    u8 anim;
    u8 anim_flags;
    u8 pad56[0x60 - 0x56];
    u32 color;
    u8 f64;
    u8 f65;
    u8 pad66[0x6A - 0x66];
    u16 state_frames;
    u8 pad6C[0x74 - 0x6C];
    u16 f74;
    u8 pad76[0x98 - 0x76];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    struct NodeTurretVars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 id;
    u8 fBE;
    u8 padBF;
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct {
    u8 pad00[0x70];
    f32 f70;
    u8 pad74[0xC];
} Joint;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Timer;

typedef struct NodeTurretVars {
    u8 pad000[0x7E];
    s16 f7E;
    u8 pad080[0x170 - 0x80];
    Joint joints[3];
    Timer timer;
    f32 far_reach;
    f32 f300;
    s32 f304;
    f32 f308;
    s32 f30C;
    s32 target;
    s32 f314;
    u8 pad318[4];
    s32 team;
    s32 deployed;
    s32 f324;
    s32 f328;
    f32 f32C;
    u8 pad330[0x33C - 0x330];
    s32 team_source;
    f32 f340;
    f32 f344;
    Moby *head;
    f32 f34C;
    u8 pad350[8];
    s32 f358;
    f32 f35C;
    s32 f360;
} NodeTurretVars;

typedef struct {
    u32 f0;
    u8 pad04[0x28 - 4];
    s32 f28;
    u8 pad2C[0x2B8 - 0x2C];
    void *f2B8;
    void *f2BC;
} TurretGuber;

typedef struct {
    u8 pad00[0x1C];
    s32 f1C;
} LinkVars;

typedef struct {
    u8 pad00[0x60];
    u32 color;
    u8 pad64[0xAC - 0x64];
    LinkVars *vars;
    u8 padB0[0x100 - 0xB0];
} Link;

typedef struct {
    u8 pad00[0x80];
    s32 f80[8];
} Teams;

typedef struct {
    u8 red, green, blue;
} Color;

typedef struct {
    u8 pad0[0xF];
    u8 fF;
} Match;

typedef struct {
    s32 value;
} Setting;

extern void fill_words(void *, s32, s32);
extern f32 angle_add(f32, f32);
extern void moby_delete(Moby *);
extern f32 rand_range(f32, f32);
extern void moby_set_anim_frame(Moby *, s32, f32);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern void sound_stop_moby_voices(Moby *, s32);
extern TurretGuber *moby_get_guber(s32);
extern s32 hero_help_message_was_shown(void *, s32);
extern void mp_help_queue_message(void *, s32);
extern s32 coll_test_sphere(vu0_q *, s32, Moby *, void *, f32);
extern void autoaim_table_add_moby(Moby *, s32);
extern s32 moby_is_class_0cbe(Link *);
extern s32 moby_is_class_1a47(Link *);
extern void node_turret_reset_aim(Moby *);
extern void node_turret_respawn(Moby *);
extern s32 node_turret_get_team_color(NodeTurretVars *);
extern void node_turret_fire(Moby *);
extern void node_turret_update_joints(Moby *, NodeTurretVars *);
extern void node_turret_aim(Moby *, NodeTurretVars *);
extern s32 turret_slot_find_free(void);
extern TurretGuber *moby_make_guber(Moby *, s32, s32);
extern Match *match_rules;
extern Setting multiplayer_match_mode;
extern u32 guber_uid_type_shift;
extern u32 guber_uid_type_mask;
extern s32 guber_uid_none;
extern Link *moby_array;
extern s32 level_game_time[];
extern Teams *D_0038F118[];
extern Color D_003BDBB0[];

/* Builds the moby's three basis rows from three angles. */
static __inline__ void euler_basis(Moby *moby, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q q;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    q = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sx = sc[0];
    cx = sc[1];
    q = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sy = sc[0];
    cy = sc[1];
    q = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    moby->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    moby->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    moby->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

/* Returns 1 the first time it is called in the current state and marks it done. */
static __inline__ s32 first_run(Moby *moby) {
    u8 f = moby->fBE;

    if ((f ^ 1) & 1) {
        moby->fBE = f | 1;
        return 1;
    }
    return 0;
}

/* Switches to an animation if it is not already playing, at normal speed. */
static __inline__ void play(Moby *moby, s32 anim, s32 frames) {
    if (moby->anim != anim) {
        moby_set_anim(moby, anim, frames, 0.0f);
    }
    moby->anim_speed = 1.0f;
}

/* Hides the moby and clears its collision. */
static __inline__ void hide(Moby *moby) {
    moby->collision = 0;
    moby->flags = (moby->flags | 0x41) & 0xEFFF;
    sound_stop_moby_voices(moby, 1);
}

/* Makes a hidden moby visible and solid again. */
static __inline__ void show(Moby *moby) {
    moby->flags &= 0xFFBE;
    moby->flags |= moby->class_data->moby_flags & 0x1000;
    moby->collision = moby->class_data->collision;
}

/* Clears the moby's collision. */
static __inline__ void sleep(Moby *moby) {
    moby->collision = 0;
    moby->flags &= 0xEFFF;
}

/* Restores the moby's collision. */
static __inline__ void wake(Moby *moby) {
    moby->flags |= 0x1000;
    moby->collision = moby->class_data->collision;
}

/* Hides the turret's head. */
static __inline__ void hide_head(NodeTurretVars *vars) {
    vars->head->flags |= 0x41;
    vars->head->flags &= 0xEFFF;
    vars->head->collision = 0;
    sound_stop_moby_voices(vars->head, 1);
}

/* Shows the turret's head again. */
static __inline__ void show_head(NodeTurretVars *vars) {
    vars->head->flags &= 0xFFBE;
    vars->head->flags |= vars->head->class_data->moby_flags & 0x1000;
    vars->head->collision = vars->head->class_data->collision;
}

/* Returns whether the class is 0x2555 or 0x2556. */
static __inline__ s32 stands_up(Moby *moby) {
    return moby->id == 0x2555 || moby->id == 0x2556;
}

/* Returns the object for an id when its type field is 0, else 0. */
static __inline__ TurretGuber *player_of(s32 id) {
    TurretGuber *object = moby_get_guber(id);
    TurretGuber *player = 0;

    if (object != 0) {
        player = ((object->f0 & guber_uid_type_mask) >> guber_uid_type_shift) == 0 ? object : 0;
    }
    return player;
}

/* Updates a turret that belongs to a node: sets it up, unfolds it, lets it aim, fire and fall silent, and colors it and
 * its head in the colors of the team that owns the node. */
void node_turret_update(Moby *moby) {
    NodeTurretVars *pvars = moby->vars;
    TurretGuber *guber;
    s32 team;

    if (moby->state_frames < 0xFFFF) {
        moby->state_frames++;
    }
    team = node_turret_get_team_color(pvars);
    moby->anim_flags |= 0x10;
    if (moby->state != 0) {
        guber = moby_get_guber((s32)moby);
        pvars->team = team;
        guber->f28 = team;
        if (team == 0) {
            moby->fBE = (moby->fBE | 0x10) & 0xF7;
        } else if (team == 1) {
            moby->fBE = (moby->fBE | 8) & 0xEF;
        } else {
            moby->fBE &= 0xE7;
        }
    }
    if ((moby->f36 & 0x8000) && team != -2) {
        moby->f36 = (moby->f36 & 0x87FF) | (team << 11);
    }
    switch (moby->state) {
    case 0: {
        Timer *timer;
        f32 range, offset, near, far;
        s32 distance;

        if (match_rules->fF == 0) {
            moby_delete(moby);
            return;
        }
        guber = moby_make_guber(moby, -1, 1);
        pvars->team = -2;
        guber->f28 = team;
        pvars->target = 0;
        pvars->f360 *= 1000;
        if (multiplayer_match_mode.value == 1) {
            pvars->f358 = turret_slot_find_free();
            if (pvars->f358 >= 0) {
                autoaim_table_add_moby(moby, pvars->f358);
            }
        }
        timer = &pvars->timer;
        pvars->timer.f0 = guber_uid_none;
        timer->f4 = 0;
        timer->f8 = 0;
        pvars->f314 = 0;
        pvars->f308 = 0.0f;
        if (pvars->f324 == 0) {
            pvars->f324 = 3;
        }
        if (pvars->f328 == 0) {
            pvars->f328 = 0x14;
            if (moby->id == 0x2556) {
                pvars->f328 = 6;
            }
        }
        if (pvars->f32C == 0.0f) {
            pvars->f32C = 75.0f;
        }
        if (pvars->f340 == 0.0f) {
            pvars->f340 = 16.0f;
        }
        if (pvars->f34C == 0.0f) {
            if (pvars->deployed != 0) {
                pvars->f34C = 128.0f;
            } else {
                pvars->f34C = 16.0f;
            }
        }
        range = pvars->f340 < pvars->f34C ? pvars->f34C : pvars->f340;
        distance = (s32)range + 15;
        if (moby->f30 < distance) {
            moby->f30 = distance < 256 ? distance : 255;
        }
        if (moby->f32 < moby->f30) {
            moby->f32 = moby->f30;
        }
        offset = 0.0f;
        if (moby->id == 0x1A63) {
            offset = 1.5707964f;
        }
        moby->angle[2] = angle_add(moby->angle[2], offset);
        euler_basis(moby, moby->angle);
        pvars->f35C = moby->angle[2];
        near = pvars->f340 * 0.75f;
        far = pvars->f34C * 0.75f;
        pvars->f30C = -1;
        pvars->f344 = near * near;
        pvars->far_reach = far * far;
        if (pvars->deployed != 0) {
            moby_set_anim_frame(moby, 2, 0.0f);
            moby->anim_speed = 1.0f;
            moby_set_state(moby, 3, -1);
        } else {
            moby_set_state(moby, 1, -1);
            moby_set_anim_frame(moby, 0, 0.0f);
            moby->anim_speed = 1.0f;
        }
        if (stands_up(moby)) {
            moby->f74 = 0;
            moby->f36 = (moby->f36 & 0xD7FF) | 0xD000;
        }
        moby->f64 = 10;
        moby->f65 = 0x19;
        fill_words(&pvars->joints[0], 0, 0x80);
        fill_words(&pvars->joints[1], 0, 0x80);
        fill_words(&pvars->joints[2], 0, 0x80);
        pvars->joints[0].f70 = 1.0f;
        pvars->joints[1].f70 = 1.0f;
        pvars->joints[2].f70 = 1.0f;
        sleep(moby);
        break;
    }
    case 1:
        if (pvars->deployed == 0) {
            pvars->f7E = team;
            if (first_run(moby)) {
                sleep(moby);
                if (moby->anim != 0 && moby->anim != 4) {
                    moby_set_anim(moby, 4, 5, 0.0f);
                }
                if (stands_up(moby)) {
                    pvars->f304 = 0;
                    pvars->f300 = pvars->f35C;
                }
            }
            if (moby->anim == 4 && (moby->anim_flags & 2)) {
                moby_set_anim_frame(moby, 0, 0.0f);
                moby->anim_speed = 1.0f;
                if (stands_up(moby)) {
                    node_turret_reset_aim(moby);
                }
                if (pvars->head != 0) {
                    hide(moby);
                    show_head(pvars);
                } else {
                    moby->f74 = 0;
                }
            }
            node_turret_update_joints(moby, pvars);
        } else {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (first_run(moby)) {
            if (pvars->head != 0) {
                hide_head(pvars);
                show(moby);
            } else {
                moby->f74 |= 3;
            }
            play(moby, 2, 1);
        }
        break;
    case 9:
        if ((level_game_time[0] & 0x1F) == 0) {
            if (coll_test_sphere(&moby->position, 1, 0, 0, 0.75f) == 0) {
                node_turret_respawn(moby);
                if (pvars->deployed != 0) {
                    moby_set_state(moby, 3, -1);
                } else {
                    play(moby, 0, 1);
                    moby_set_state(moby, 1, -1);
                }
            }
        }
        break;
    case 2:
        if (first_run(moby)) {
            wake(moby);
            node_turret_aim(moby, pvars);
            if (pvars->head != 0) {
                hide_head(pvars);
                show(moby);
            } else {
                moby->f74 |= 3;
            }
            play(moby, 1, 5);
        }
        if (moby->anim_flags & 2) {
            play(moby, 2, 1);
            moby_set_state(moby, 4, -1);
        }
        node_turret_update_joints(moby, pvars);
        break;
    case 4:
        if (first_run(moby)) {
            wake(moby);
        }
        node_turret_aim(moby, pvars);
        if ((moby->anim_flags & 2) || moby->state_frames >= 11) {
            node_turret_fire(moby);
        }
        node_turret_update_joints(moby, pvars);
        if (moby->id == 0x2556 && moby->anim == 3) {
            moby->anim_flags &= 0xEF;
        }
        if (moby->id == 0x1A63) {
            TurretGuber *player = player_of(pvars->target);

            if (player == 0) {
                break;
            }
            if (hero_help_message_was_shown(player, 0x1D) != 0) {
                break;
            }
            mp_help_queue_message(player, 0x1D);
        } else if (moby->id == 0x1BBD) {
            void *player;

            guber = moby_get_guber(pvars->target);
            if (guber == 0) {
                break;
            }
            if (((guber->f0 & guber_uid_type_mask) >> guber_uid_type_shift) != 2) {
                break;
            }
            player = guber->f2B8;
            if (player == 0) {
                player = guber->f2BC;
                if (player == 0) {
                    break;
                }
            }
            if (hero_help_message_was_shown(player, 0x20) != 0) {
                break;
            }
            mp_help_queue_message(player, 0x20);
        }
        break;
    case 5:
        node_turret_aim(moby, pvars);
        node_turret_update_joints(moby, pvars);
        if (first_run(moby)) {
            wake(moby);
            play(moby, 3, 2);
        }
        if (moby->id == 0x2556 && moby->anim == 3) {
            moby->anim_flags &= 0xEF;
        }
        if (moby->anim_flags & 2) {
            if (moby->id != 0x2556) {
                play(moby, 2, 1);
            }
            moby->state = 4;
            pvars->f308 = rand_range(-0.15f, 0.05f);
        }
        break;
    case 6:
    case 7:
        if (first_run(moby)) {
            sleep(moby);
            moby_set_anim_frame(moby, 0, 0.0f);
            if (stands_up(moby)) {
                node_turret_reset_aim(moby);
            }
        }
        if (!(moby->flags & 1) || (pvars->head != 0 && !(pvars->head->flags & 1))) {
            hide(moby);
            if (pvars->head != 0) {
                hide_head(pvars);
            }
        }
        break;
    case 8:
        if (first_run(moby)) {
            sleep(moby);
            if (stands_up(moby)) {
                node_turret_reset_aim(moby);
            }
        }
        if (!(moby->flags & 1) || (pvars->head != 0 && !(pvars->head->flags & 1))) {
            hide(moby);
            if (pvars->head != 0) {
                hide_head(pvars);
            }
        }
        break;
    }
    if (pvars->team_source >= 0) {
        if (moby_is_class_0cbe(&moby_array[pvars->team_source])) {
            s32 color = D_0038F118[0]->f80[moby_array[pvars->team_source].vars->f1C];

            if (color >= 0) {
                moby->color = 0x80000000 | (D_003BDBB0[color].blue << 16) | (D_003BDBB0[color].green << 8) | D_003BDBB0[color].red;
            } else {
                moby->color = 0x80FFFFFF;
            }
        } else if (moby_is_class_1a47(&moby_array[pvars->team_source])) {
            moby->color = moby_array[pvars->team_source].color;
        }
    }
    if (pvars->head != 0) {
        pvars->head->color = moby->color;
    }
}
