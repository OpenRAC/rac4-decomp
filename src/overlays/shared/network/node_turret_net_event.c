/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* A message: its kind and sender, the time and the owner. */
typedef struct {
    u32 flags;
    s32 f4;
    s32 owner;
} TurretEvent;

/* What the turret aims at and since when. */
typedef struct {
    u32 id;
    s32 f4;
    s32 time;
} Target;

/* The turret's own data. */
typedef struct NodeTurretVars {
    void *f0;
    u8 pad004[0x10 - 0x4];
    void *f10;
    u8 pad014[0x34 - 0x14];
    void *f34;
    u8 pad038[0x50 - 0x38];
    f32 health;
    s32 max_health;
    u8 f58;
    u8 f59;
    u8 f5A;
    u8 pad05B[0x64 - 0x5B];
    f32 f64;
    u8 pad068[0x8C - 0x68];
    u8 f8C;
    u8 pad08D[0xE0 - 0x8D];
    u8 fE0[0x10];
    u8 fF0[0x2F0 - 0xF0];
    Target target;
    u8 pad2FC[0x30C - 0x2FC];
    s32 f30C;
    s32 target_moby;
    u8 pad314[4];
    s32 f318;
    s32 team;
    s32 f320;
    s32 f324;
    s32 f328;
    f32 f32C;
    f32 f330;
    s32 f334;
    s32 f338;
    s32 f33C;
    f32 f340;
    u8 pad344[4];
    struct Moby *head_moby;
    f32 f34C;
    u8 pad350[4];
    s32 f354;
    u8 pad358[4];
    f32 f35C;
    s32 f360;
    s32 f364;
} NodeTurretVars;

/* The class of a moby; only its scale is read. */
typedef struct {
    u8 pad00[0x24];
    f32 scale;
} Class;

/* A moby: place, state, scale, flags, matrix and angles. */
typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 group_index;
    u8 pad22[2];
    Class *class_data;
    u8 pad28[0x30 - 0x28];
    u8 f30;
    u8 f31;
    s16 f32_;
    u16 flags;
    u8 pad36[2];
    s64 light_word;
    u8 pad40[0x70 - 0x40];
    f32 scale;
    u8 pad74[0x98 - 0x74];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    NodeTurretVars *pvars;
    u8 padB0[8];
    struct Moby *parent;
    s16 class_id;
    u8 padBE[2];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

/* A player. */
typedef struct {
    u8 pad000[0x2B0];
    s32 f2B0;
    u8 pad2B4[0x2F14 - 0x2B4];
    s32 team;
} Hero;

/* A body in the world with its table of functions. */
typedef struct Body Body;

typedef struct {
    u8 pad00[0x10];
    s32 (*f10)(Body *);
} BodyMethods;

struct Body {
    u8 pad00[0x14];
    BodyMethods *f14;
};

/* A yes or no in a byte. */
typedef struct {
    u8 f;
} Flag;

extern s32 *D_00220890[1];
extern const u32 guber_uid_none;
extern s32 level_game_time[];
extern s32 D_00222B50[2];
extern s32 *hero_count_ptr;
extern Moby *moby_array;
extern s32 moby_group_last_index;
extern u16 *moby_group_lists[];
extern Moby *moby_spawn(s32, s32);
extern Hero *local_hero_get(s32);
extern void mp_help_queue_message(Hero *, s32);
extern void sound_stop_moby_voices(void *, s32);
extern void node_turret_respawn(Moby *);
extern void node_turret_group_respawn(s32, s32);
extern s32 explosion_spawn(vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void moby_update_bounds(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern s32 camera_test_sphere(vu0_q, f32, f32 *);
extern s32 sound_play_moby(s32, s32, void *);
extern s32 sound_set_offset(s16, const vu0_q *);
extern Body *guber_find_by_id(s32);
extern void guber_event_read(void *, void *, s32);
extern f32 node_turret_ground_height(Moby *, vu0_q);
extern Hero *vehicle_find_by_id(s32);

/* The rows of a moby's matrix from its three angles. */
static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Whether a message comes from this machine. */
static __inline__ s32 is_own(TurretEvent *event) {
    Flag own;

    own.f = 0;
    if (event != 0) {
        own.f = event->owner == *D_00220890[0];
    }
    return own.f;
}

/* Marks the target as settled by a message. */
static __inline__ void hit(Target *target, u32 id, TurretEvent *event) {
    target->f4 = 1;
    target->time = event->f4;
    target->id = id;
}

/* Without a target a turret goes back to its waiting state. */
static __inline__ void rest(Moby *moby, NodeTurretVars *vars) {
    if (vars->f320) {
        if (moby->state != 3) {
            moby_set_state(moby, 3, -1);
        }
    } else if (moby->state != 1) {
        moby_set_state(moby, 1, -1);
    }
    vars->f318 = 0;
}

/* Handles the messages of a turret. Its own message 0 sets it up at a place; message 0 of another machine gives it a newer target, message 1 blows it up. */
void node_turret_net_event(Moby *moby, TurretEvent *event) {
    NodeTurretVars *pvars = moby->pvars;
    Target *target = &pvars->target;

    if (is_own(event)) {
        if ((event->flags & 0xF) == 0) {
            vu0_q position;
            f32 heading;
            s32 team;
            f32 height;
            NodeTurretVars *v;

            guber_event_read(event, &position, 0x10);
            guber_event_read(event, &heading, 4);
            guber_event_read(event, &team, 4);
            moby->f30 = 0xFF;
            moby->f32_ = 0xFF;
            moby->angle[2] = heading;
            euler_basis(moby, moby->angle);
            moby->position = position;
            height = node_turret_ground_height(moby, position);
            if (moby->class_id == 0x2555 || moby->class_id == 0x2556) {
                height += 0.03f;
            }
            moby->position = vu0_set_z(moby->position, vu0_float_x(height));
            moby->flags |= 0x5020;
            v = moby->pvars;
            v->f0 = &v->health;
            v->f34 = v->fE0;
            v->f10 = v->fF0;
            v->max_health = 20;
            v->f58 = 3;
            v->f59 = 3;
            v->health = 20.0f;
            v->f5A = 3;
            v->f64 = 0.5f;
            v->f328 = 20;
            if (moby->class_id == 0x2556) {
                v->f328 = 6;
            }
            v->f324 = 3;
            v->f340 = 16.0f;
            v->f32C = 65.0f;
            v->f330 = 2.0f;
            v->f334 = 0x21C;
            v->f338 = 0x5A;
            v->f33C = -1;
            v->f34C = 16.0f;
            v->f354 = team;
            v->team = -2;
            v->f360 = 0x1E;
            v->f35C = heading;
            v->target_moby = 0;
            v->head_moby = 0;
            if (moby->class_id == 0x16FE) {
                v->head_moby = moby_spawn(0x1B17, 0);
            }
            if (moby->class_id == 0x1BBD) {
                v->f64 = 1.5f;
            }
            if (v->head_moby) {
                v->head_moby->position = moby->position;
                *(vu0_q *)v->head_moby->angle = *(vu0_q *)moby->angle;
                pvars->head_moby->scale = pvars->head_moby->class_data->scale * (moby->scale / moby->class_data->scale);
                v->head_moby->f32_ = moby->f32_;
                v->head_moby->f31 = 1;
                v->head_moby->parent = moby;
                v->head_moby->light_word = moby->light_word;
                moby_update_bounds(v->head_moby);
                moby->collision = 0;
                moby->flags |= 0x41;
                moby->flags &= ~0x1000;
                sound_stop_moby_voices(moby, 1);
            }
            pvars->f8C = 3;
            moby->collision = 0;
            moby->flags |= 0x4000;
            moby->flags &= ~0x1000;
            moby_update_bounds(moby);
        }
        return;
    }
    switch (event->flags & 0xF) {
    case 0: {
        s32 time;

        if (target->f4) {
            break;
        }
        time = event->f4 + (event->flags >> 14);
        if (pvars->f30C < time) {
            pvars->f30C = time;
            guber_event_read(event, target, 4);
            if (pvars->target.id != guber_uid_none) {
                if (((pvars->target.id >> 24) & 0xF) == 2) {
                    pvars->target_moby = vehicle_find_by_id(target->id)->f2B0;
                } else {
                    Body *body = guber_find_by_id(target->id);

                    pvars->target_moby = body ? body->f14->f10(body) : 0;
                }
                if (pvars->target_moby) {
                    if (moby->state == 1) {
                        moby_set_state(moby, 2, -1);
                    } else {
                        moby_set_state(moby, 4, -1);
                    }
                } else {
                    rest(moby, pvars);
                }
            } else {
                pvars->target_moby = 0;
                rest(moby, pvars);
            }
        }
        break;
    }
    case 1:
        if (moby->state != 7 && moby->state != 8) {
            u16 *id;
            s32 fallen, i;

            if (camera_test_sphere(vu0_set_w(moby->position, vu0_w_bits(0x40600000)), moby->f30, 0) != -1) {
                vu0_q offset;
                s32 sound;

                explosion_spawn(moby->position, 0.75f, 0.0f, 0.0f, 2.0f, 0, 5, 5, 5, 5, 5, 0, 0, 1, 1, 0,
                              1, 1, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                              0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_00222B50);
                moby_break_into_pieces(moby, 0x1F, *(vu0_q *)D_00222B50, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f,
                              0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
                if (pvars->f320) {
                    sound = sound_play_moby(1, 0, moby);
                } else {
                    sound = sound_play_moby(5, 0, moby);
                }
                offset = join(vu0_xy_const(0, 0), vu0_z_const(0x3F800000));
                sound_set_offset(sound, &offset);
            }
            moby_set_state(moby, 8, -1);
            pvars->f364 = level_game_time[0];
            fallen = 0;
            for (id = moby_group_lists[moby->group_index];
                 moby->group_index != 0xFF && moby->group_index <= moby_group_last_index && id != 0 && ((s16)id[-1] >= 0 || id == moby_group_lists[moby->group_index]);
                 id++) {
                Moby *other = &moby_array[*id & 0x7FFF];

                if (other == 0) {
                    break;
                }
                if (other->state == 7) {
                    fallen++;
                }
            }
            if (fallen == 1) {
                for (i = 0; i < *hero_count_ptr; i++) {
                    Hero *hero = local_hero_get(i);

                    if (hero->team == pvars->team) {
                        mp_help_queue_message(hero, 0x25);
                    }
                }
            }
        }
        hit(target, guber_uid_none, event);
        pvars->health = 0.0f;
        pvars->target_moby = 0;
        break;
    case 2: {
        s32 a;

        guber_event_read(event, &a, 4);
        break;
    }
    case 3: {
        s32 a, b;

        guber_event_read(event, &a, 4);
        guber_event_read(event, &b, 4);
        node_turret_group_respawn(a, b);
        break;
    }
    case 4:
        node_turret_respawn(moby);
        break;
    }
}
