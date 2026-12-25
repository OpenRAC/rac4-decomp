/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0xA];
    u8 fA;
    u8 padB[4];
    u8 fF;
    u8 pad10[0x13];
    u8 f23;
    u8 pad24[6];
    u8 f2A;
} Rules;

typedef struct {
    u8 pad000[0x2DC];
    u8 spawned_flags;
    u8 pad2DD[3];
    u32 spawn_step;
    u8 pad2E4[3];
    u8 is_home_point;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0xF];
    u8 f30;
    u8 pad31;
    s16 f32;
    u8 pad34[0x78];
    Vars *fAC;
    u8 padB0[0x10];
    vu0_q fC0[3];
    vu0_q fF0;
} Moby;

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    void (*f0)(s32, f32 *, f32, s32, f32);
} Maker;

extern Rules *match_rules;
extern s32 current_level[2];
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_00445488(void);
extern f32 angle_add(f32, f32);
extern f32 func_00453BA0(f32);
extern void func_004FE1F0(vu0_q *, f32);
extern void guber_event_write(s32, const void *, s32);
extern s32 guber_type7_spawn_event(s16, s16, s32 *, s32 *);
extern s32 func_L00_005C8380(Moby *);
extern s32 func_L01_004CA6B8(Moby *);
extern s32 func_L01_004CA6E0(Moby *);
extern s32 func_L01_004CA708(Moby *);
extern s32 func_L01_004CA730(Moby *);
extern s32 func_L01_004CA758(Moby *);
extern s32 func_L01_004CA780(Moby *);
extern s32 func_L01_004CA7A8(Moby *);
extern void func_L01_004CA7D0(Moby *);
extern f32 func_L01_004CBD88(Moby *, vu0_q);
extern s32 moby_guber_event_new(Moby *, s32, s32, s32);

Maker *D_00222020 = 0;

/* Adds a vector, a number or a word to a message. */
static __inline__ void add_vector(s32 message, const vu0_q *v) {
    guber_event_write(message, v, 16);
}

static __inline__ void add_float(s32 message, f32 value) {
    guber_event_write(message, &value, 4);
}

static __inline__ void add_word(s32 message, s32 value) {
    guber_event_write(message, &value, 4);
}

/* The heading of an object turned by an angle. */
static __inline__ f32 heading(Moby *moby, f32 turn) {
    return func_00453BA0(angle_add(((f32 *)&moby->fF0)[2], turn));
}

/* The point at a distance along an axis. */
static __inline__ vu0_q point_along(Moby *moby, const vu0_q *axis, f32 distance) {
    return vu0_add_xyz(vu0_resize_at(axis, distance), moby->f10);
}

/* The point at a distance along the second of three axes. */
static __inline__ vu0_q point_beside(Moby *moby, const vu0_q *axes, f32 distance) {
    return vu0_add_xyz(vu0_resize_copy(axes[1], distance), moby->f10);
}

/* Adds a place, a heading and a team to a message. */
static __inline__ void add_spot(const s32 *message, const vu0_q *place, f32 angle, s32 team) {
    add_vector(*message, place);
    add_float(*message, angle);
    add_word(*message, team);
}

/* Adds a place, two numbers and a team to a message. */
static __inline__ void add_base(const s32 *message, const vu0_q *place, f32 fast, f32 rate, s32 team) {
    add_vector(*message, place);
    add_float(*message, fast);
    add_float(*message, rate);
    add_word(*message, team);
}

/* Whether nothing is in the way at a point: on two maps only some kinds of ground will do. */
static __inline__ s32 is_free(Moby *moby, const f32 *point) {
    s32 free = 1;

    if (current_level[0] == 41 || current_level[0] == 61) {
        Vector start, end;
        vu0_q xy = vu0_xy_const(0, 0);

        start.q = *(vu0_q *)point;
        end.q = *(vu0_q *)point;
        start.q = vu0_add_xyz(start.q, pcpyld_asm(vu0_z_const(0x3F800000), xy));
        end.q = vu0_add_xyz(end.q, pcpyld_asm(vu0_z_const(0xC1200000), xy));
        if (coll_test_line(&start.q, &end.q, 0x1002, moby, 0)) {
            switch (func_00445488()) {
            case 0:
            case 1:
            case 3:
            case 11:
            case 13:
                free = 0;
                break;
            }
        } else {
            free = 0;
        }
    }
    return free;
}

/* Makes an object at a point if nothing is in the way. */
static __inline__ void make_one(Moby *moby, vu0_q place, vu0_q *way, const vu0_q *turn, s32 team, f32 angle) {
    f32 point[4];

    vec_unpack(point, place);
    *way = vu0_turn_self(*way, turn);
    if (is_free(moby, point)) {
        D_00222020->f0(0, point, angle, team, 1.0f);
    }
}

/* Builds the parts of a base one after another and sends each of them to the other players. Always returns 0. */
s32 func_L01_004CAB48(Moby *moby, s32 skip) {
    Vars *vars = moby->fAC;

    if (skip != 0 || moby == NULL || moby->f20 == 254) {
        return 0;
    }
    if (moby->f20 == 253) {
        return 0;
    }
    switch (vars->spawn_step) {
    case 0:
        moby->f30 = 0xFF;
        moby->f32 = 0xFF;
        if (func_L01_004CA6B8(moby)) {
            return 0;
        }
        if (moby->f20 != 0) {
            s32 message = 0;
            s32 id;
            f32 fast = 0.0f;
            Vector place;
            const vu0_q *at;

            if (match_rules->f2A == 1) {
                id = guber_type7_spawn_event(9530, 68, &message, 0);
                fast = 1.0f;
            } else {
                id = guber_type7_spawn_event(6695, 128, &message, 0);
            }
            place.q = moby->f10;
            at = &place.q;
            add_base(&message, at, fast, 2.0f, func_L00_005C8380(moby));
            if (match_rules->fF == 1 && (!match_rules->fA || !vars->is_home_point) && !match_rules->f23) {
                s32 message = 0;
                Vector place;
                const vu0_q *at;
                f32 angle, z;

                guber_type7_spawn_event(9557, 880, &message, 0);
                place.q = point_along(moby, &moby->fC0[1], 4.5f);
                z = func_L01_004CBD88(moby, place.q);
                place.q = vu0_set_z(place.q, vu0_float_x(z));
                at = &place.q;
                angle = heading(moby, 1.5707964f);
                add_spot(&message, at, angle, func_L00_005C8380(moby));
            }
            if (match_rules->fF == 1 && (!match_rules->fA || !vars->is_home_point) && !match_rules->f23) {
                s32 message = 0;
                Vector place;
                const vu0_q *at;
                f32 angle, z;

                guber_type7_spawn_event(9557, 880, &message, 0);
                place.q = point_along(moby, &moby->fC0[1], -4.5f);
                z = func_L01_004CBD88(moby, place.q);
                place.q = vu0_set_z(place.q, vu0_float_x(z));
                at = &place.q;
                angle = heading(moby, 4.712389f);
                add_spot(&message, at, angle, func_L00_005C8380(moby));
            }
            add_word(moby_guber_event_new(moby, 0, 0, 250), id);
            vars->spawn_step = 1;
        }
        break;
    case 2:
        if (func_L01_004CA6E0(moby)) {
            return 0;
        }
        vars->spawned_flags |= 1;
        if (match_rules->fF == 1) {
            s32 message = 0;
            Vector place;
            const vu0_q *at;
            f32 angle, z;

            guber_type7_spawn_event(9557, 880, &message, 0);
            place.q = point_along(moby, &moby->fC0[0], 4.5f);
            z = func_L01_004CBD88(moby, place.q);
            place.q = vu0_set_z(place.q, vu0_float_x(z));
            at = &place.q;
            angle = heading(moby, 0.0f);
            add_spot(&message, at, angle, func_L00_005C8380(moby));
        }
        if (match_rules->fF == 1) {
            s32 message = 0;
            Vector place;
            const vu0_q *at;
            f32 angle, z;

            guber_type7_spawn_event(9557, 880, &message, 0);
            place.q = point_along(moby, &moby->fC0[0], -4.5f);
            z = func_L01_004CBD88(moby, place.q);
            place.q = vu0_set_z(place.q, vu0_float_x(z));
            at = &place.q;
            angle = heading(moby, 3.1415927f);
            add_spot(&message, at, angle, func_L00_005C8380(moby));
        }
        moby_guber_event_new(moby, 1, 0, 250);
        vars->spawn_step = 1;
        break;
    case 3:
        if (func_L01_004CA708(moby)) {
            return 0;
        }
        vars->spawned_flags |= 2;
        {
            s32 message = 0;
            Vector place;
            const vu0_q *at;
            f32 angle, z;

            guber_type7_spawn_event(9558, 880, &message, 0);
            place.q = point_beside(moby, moby->fC0, 4.5f);
            z = func_L01_004CBD88(moby, place.q);
            place.q = vu0_set_z(place.q, vu0_float_x(z));
            at = &place.q;
            angle = heading(moby, 1.5707964f);
            add_spot(&message, at, angle, func_L00_005C8380(moby));
        }
        {
            s32 message = 0;
            Vector place;
            const vu0_q *at;
            f32 angle, z;

            guber_type7_spawn_event(9558, 880, &message, 0);
            place.q = point_beside(moby, moby->fC0, -4.5f);
            z = func_L01_004CBD88(moby, place.q);
            place.q = vu0_set_z(place.q, vu0_float_x(z));
            at = &place.q;
            angle = heading(moby, 4.712389f);
            add_spot(&message, at, angle, func_L00_005C8380(moby));
        }
        moby_guber_event_new(moby, 2, 0, 250);
        vars->spawn_step = 1;
        break;
    case 4:
        if (func_L01_004CA730(moby)) {
            return 0;
        }
        vars->spawned_flags |= 4;
        {
            s32 message = 0;
            Vector place;
            const vu0_q *at;
            f32 angle, z;

            guber_type7_spawn_event(9559, 592, &message, 0);
            place.q = point_beside(moby, moby->fC0, 4.5f);
            z = func_L01_004CBD88(moby, place.q);
            place.q = vu0_set_z(place.q, vu0_float_x(z));
            at = &place.q;
            angle = heading(moby, 1.5707964f);
            add_spot(&message, at, angle, func_L00_005C8380(moby));
        }
        {
            s32 message = 0;
            Vector place;
            const vu0_q *at;
            f32 angle, z;

            guber_type7_spawn_event(9559, 592, &message, 0);
            place.q = point_beside(moby, moby->fC0, -4.5f);
            z = func_L01_004CBD88(moby, place.q);
            place.q = vu0_set_z(place.q, vu0_float_x(z));
            at = &place.q;
            angle = heading(moby, 4.712389f);
            add_spot(&message, at, angle, func_L00_005C8380(moby));
        }
        moby_guber_event_new(moby, 3, 0, 250);
        vars->spawn_step = 1;
        break;
    case 5:
        if (func_L01_004CA758(moby)) {
            return 0;
        }
        vars->spawned_flags |= 8;
        if (D_00222020 != NULL && D_00222020->f0 != NULL) {
            s32 team = func_L00_005C8380(moby);
            vu0_q way;
            vu0_q turn[3];
            f32 angle;
            s32 i;

            way = vu0_resize_at(&moby->fC0[0], 6.5f);
            func_004FE1F0(turn, 1.5707964f);
            angle = ((f32 *)&moby->fF0)[2];
            for (i = 0; i < 4; i++) {
                vu0_q place;
                f32 z;

                place = vu0_add_xyz(way, moby->f10);
                z = func_L01_004CBD88(moby, place);
                place = vu0_set_z(place, vu0_float_x(z));
                make_one(moby, place, &way, turn, team, angle);
                angle = func_00453BA0(angle_add(angle, 1.5707964f));
            }
        }
        moby_guber_event_new(moby, 4, 0, 250);
        vars->spawn_step = 1;
        break;
    case 6:
        if (func_L01_004CA780(moby)) {
            return 0;
        }
        vars->spawned_flags |= 0x10;
        if (match_rules->fF == 1) {
            {
                s32 message = 0;
                Vector place;
                const vu0_q *at;
                f32 angle, z;

                guber_type7_spawn_event(9557, 880, &message, 0);
                place.q = point_beside(moby, moby->fC0, 4.5f);
                z = func_L01_004CBD88(moby, place.q);
                place.q = vu0_set_z(place.q, vu0_float_x(z));
                at = &place.q;
                angle = heading(moby, 1.5707964f);
                add_spot(&message, at, angle, func_L00_005C8380(moby));
            }
            if (match_rules->fF == 1) {
                s32 message = 0;
                Vector place;
                const vu0_q *at;
                f32 angle, z;

                guber_type7_spawn_event(9557, 880, &message, 0);
                place.q = point_beside(moby, moby->fC0, -4.5f);
                z = func_L01_004CBD88(moby, place.q);
                place.q = vu0_set_z(place.q, vu0_float_x(z));
                at = &place.q;
                angle = heading(moby, 4.712389f);
                add_spot(&message, at, angle, func_L00_005C8380(moby));
            }
        }
        moby_guber_event_new(moby, 5, 0, 250);
        vars->spawn_step = 1;
        break;
    case 7:
        if (func_L01_004CA7A8(moby)) {
            return 0;
        }
        func_L01_004CA7D0(moby);
        vars->spawn_step = 1;
        break;
    }
    return 0;
}
