/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u32 flags;
    s32 time;
    s32 owner;
} TurretEvent;

typedef struct {
    u32 id;
    s32 f4;
    s32 time;
} TurretTarget;

typedef struct TurretVars {
    void *f0;
    u8 pad004[0xC - 0x4];
    void *fC;
    void *f10;
    u8 pad014[0x34 - 0x14];
    void *f34;
    u8 pad038[0x50 - 0x38];
    f32 f50;
    s32 f54;
    u8 f58;
    u8 f59;
    u8 f5A;
    u8 pad05B[0x64 - 0x5B];
    f32 f64;
    u8 pad068[0xE0 - 0x68];
    u8 fE0[0x15];
    u8 fF5;
    u8 pad0F6[0x100 - 0xF6];
    f32 f100;
    f32 f104;
    u8 pad108[0x160 - 0x108];
    u8 f160[0x1F0 - 0x160];
    u8 f1F0[0x10];
    TurretTarget target;
    s32 target_hero_index;
    u8 pad210[4];
    s32 target_time;
    u8 pad218[4];
    s32 f21C;
    s32 team;
    u8 pad224[4];
    f32 heading;
    s32 f22C;
    f32 f230;
    s32 f234;
    s32 f238;
    s32 f23C;
    s32 f240;
    s32 f244;
} TurretVars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 pad31;
    s16 f32_;
    u16 flags;
    u8 pad36[0x98 - 0x36];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    TurretVars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 padBE[2];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct {
    u8 pad000[0x2B0];
    s32 f2B0;
} Hero;

typedef struct Body Body;

typedef struct {
    u8 pad00[0x10];
    s32 (*f10)(Body *);
} BodyVtable;

struct Body {
    u8 pad00[0x14];
    BodyVtable *vtable;
};

typedef struct {
    u8 f;
} Flag;

extern s32 *local_net_id_pointer[1];
extern const u32 null_guber_uid;
extern s32 level_game_time[];
extern s32 zero_vector[2];
extern s32 explosion_spawn(vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void moby_update_bounds(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_break_into_pieces(void *, s32, vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern s32 camera_test_sphere(vu0_q, f32, f32 *);
extern s32 sound_play_moby(s32, s32, void *);
extern s32 sound_set_offset(s16, const vu0_q *);
extern Body *guber_find_by_id(s32);
extern void guber_event_read(void *, void *, s32);
extern void node_vehicle_respawn(void *);
extern f32 node_turret_ground_height(Moby *, vu0_q);
extern Hero *vehicle_find_by_id(s32);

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

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ s32 is_own(TurretEvent *event) {
    Flag own;

    own.f = 0;
    if (event != 0) {
        own.f = event->owner == *local_net_id_pointer[0];
    }
    return own.f;
}

static __inline__ void hit(TurretTarget *target, u32 id, TurretEvent *event) {
    target->f4 = 1;
    target->time = event->time;
    target->id = id;
}

static __inline__ f32 rate(Moby *moby) {
    if (moby->class_id == 0x20C7) {
        return 0.5f;
    }
    return 0.85f;
}

/* Handles the messages of a turret. Its own machine's message 0 sets it up at a place with a
   heading and team; from another machine, message 0 gives it a newer target, message 1 blows it
   up and message 2 respawns it. */
void turret_handle_event(Moby *moby, TurretEvent *event) {
    TurretVars *vars = moby->vars;
    TurretTarget *target = &vars->target;

    if (is_own(event)) {
        if ((event->flags & 0xF) == 0) {
            vu0_q position;
            f32 heading;
            s32 team;
            f32 height;
            TurretVars *v;

            guber_event_read(event, &position, 0x10);
            guber_event_read(event, &heading, 4);
            guber_event_read(event, &team, 4);
            moby->f30 = 0xFF;
            moby->f32_ = 0xFF;
            moby->angle[2] = heading;
            euler_basis(moby, moby->angle);
            moby->position = position;
            height = node_turret_ground_height(moby, position);
            if (moby->class_id == 0x2557) {
                height += 0.03f;
            }
            moby->position = vu0_set_z(moby->position, vu0_float_x(height));
            moby->flags |= 0x5020;
            v = moby->vars;
            v->f0 = &v->f50;
            v->fC = v->f160;
            v->f58 = 3;
            v->f10 = v->fE0;
            v->f34 = v->f1F0;
            v->f59 = 3;
            v->f54 = 20;
            v->f5A = 3;
            v->f50 = 20.0f;
            v->f64 = rate(moby);
            v->team = team;
            v->f21C = -2;
            v->f23C = 0x1E;
            v->heading = heading;
            v->f230 = 1.0f;
            v->f234 = 0x21C;
            v->f238 = 0x5A;
            v->target_hero_index = 0;
            v->f22C = 0;
            v->f244 = 0;
            v->fF5 = 6;
            v->f100 = 0.075f;
            v->f104 = 0.15f;
            moby->collision = 0;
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
        time = event->time + (event->flags >> 14);
        if (vars->target_time < time) {
            vars->target_time = time;
            guber_event_read(event, target, 4);
            if (vars->target.id != null_guber_uid) {
                if (((vars->target.id >> 24) & 0xF) == 2) {
                    vars->target_hero_index = vehicle_find_by_id(vars->target.id)->f2B0;
                } else {
                    Body *body = guber_find_by_id(vars->target.id);

                    vars->target_hero_index = body ? body->vtable->f10(body) : 0;
                }
                if (vars->target_hero_index) {
                    if (moby->state == 1) {
                        moby_set_state(moby, 2, -1);
                    } else {
                        moby_set_state(moby, 3, -1);
                    }
                } else if (moby->state != 1) {
                    moby_set_state(moby, 1, -1);
                }
            } else {
                vars->target_hero_index = 0;
                if (moby->state != 1) {
                    moby_set_state(moby, 1, -1);
                }
            }
        }
        break;
    }
    case 1: {
        if (moby->state != 6 && moby->state != 7) {
            if (camera_test_sphere(vu0_set_w(moby->position, vu0_w_bits(0x40600000)), moby->f30, 0) != -1) {
                vu0_q offset;
                s32 sound;

                explosion_spawn(moby->position, 1.0f, 0.0f, 0.0f, 2.0f, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0, 1, 0, 0,
                              0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                              0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)zero_vector);
                moby_break_into_pieces(moby, 0x7FF, *(vu0_q *)zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, -1.0f,
                              -1.0f, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
                sound = sound_play_moby(5, 0, moby);
                offset = join(vu0_xy_const(0, 0), vu0_z_const(0x3F800000));
                sound_set_offset(sound, &offset);
            }
            moby_set_state(moby, 7, -1);
            vars->f240 = level_game_time[0];
        }
        hit(target, null_guber_uid, event);
        vars->f50 = 0.0f;
        vars->target_hero_index = 0;
        break;
    }
    case 2:
        node_vehicle_respawn(moby);
        break;
    }
}
