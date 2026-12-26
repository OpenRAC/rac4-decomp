/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 p0[0x2EF0];
    void *f2EF0;
} Owner;

typedef struct {
    u8 p0[0x48];
    f32 speed;
    u8 p4C[0x60 - 0x4C];
    vu0_q direction;
    u8 p70[0x80 - 0x70];
    vu0_q f80;
    u8 p90[0x98 - 0x90];
    Owner *target_hero;
    u8 p9C[0xA4 - 0x9C];
    u8 fA4;
    u8 pA5[3];
    u8 fA8;
    u8 pA9[3];
    u8 fAC;
    u8 fAD;
} HomingRocketVars;

typedef struct {
    u8 p0[0x10];
    vu0_q pos;
    u8 p20[0xAC - 0x20];
    HomingRocketVars *vars;
} Moby;

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
} RocketMessage;

typedef struct {
    u8 p0[8];
    s32 f8;
    u8 pC[0x258 - 0xC];
    s32 f258;
    u8 p25C[0x7F8 - 0x25C];
    u8 f7F8;
} NetState;

extern NetState online_session_state;
extern s32 homing_rocket_dme_message_type[];
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

/* A point in space. */
typedef struct {
    vu0_q q;
} Point;

/* The distance between two points. */
static __inline__ f32 distance(vu0_q from, vu0_q to) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(to, from);
    s32 acc;

    way = vu0_square(way);
    return vu0_read_x(vu0_sqrt(vu0_sum_acc(way, vu0_ones(), acc), saved));
}

/* Sends a message about a shot to the other players. */
static __inline__ void post(RocketMessage *message, s32 flags) {
    NetState *net = &online_session_state;

    if (net->f258 == 0) {
        dme_send_app(net->f7F8 | flags, net->f8, -1, homing_rocket_dme_message_type[0], 3, message);
    }
}

/* Tells the other players what happened to a rocket. */
static __inline__ void send(HomingRocketVars *vars, s32 kind) {
    RocketMessage message;

    message.b0 = vars->fA4;
    message.b2 = vars->fA8;
    message.b1 = kind;
    post(&message, 0x40);
}

/* For a rocket flying at a local hero: when it is about to reach him with a clear line, tells the
   other players (message with status 2). */
void homing_rocket_report_near_hit(Moby *rocket, vu0_q *target_pos, vu0_q *target_velocity, f32 range) {
    HomingRocketVars *vars = rocket->vars;
    Point rocket_at;
    Point target_at;
    f32 dist;
    s32 will_hit;

    if (vars->fAD == 0 || vars->fAC != 0) {
        return;
    }
    if (!(range <= vars->speed * 2.9f)) {
        return;
    }
    rocket_at.q = vu0_add_xyz(rocket->pos, vu0_scale_xyz(vars->direction, vu0_float_x(vars->speed * 2.0f)));
    target_at.q = vu0_add_xyz(*target_pos, vu0_scale_lit(*target_velocity, 2.0f));
    target_at.q = vu0_add_xyz(target_at.q, vars->f80);
    dist = distance(rocket_at.q, target_at.q);
    if (!(dist <= vars->speed)) {
        return;
    }
    if (coll_test_line(&rocket_at.q, &target_at.q, 0x1002, vars->target_hero->f2EF0, 0) != 0) {
        return;
    }
    dist = distance(rocket_at.q, *target_pos);
    if (coll_test_line(&rocket_at.q, target_pos, 0x1002, vars->target_hero->f2EF0, 0) != 0) {
        return;
    }
    will_hit = 0;
    if (dist <= vars->speed) {
        will_hit = 1;
    } else {
        vu0_q way = vu0_scale_xyz(vars->direction, vu0_float_x(vars->speed));

        rocket_at.q = vu0_add_xyz(rocket->pos, way);
        dist = distance(rocket_at.q, *target_pos);
        if (dist <= vars->speed) {
            will_hit = 1;
        }
    }
    if (will_hit) {
        send(vars, 2);
    }
}
