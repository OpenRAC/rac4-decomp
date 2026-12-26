/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Hero Hero;

typedef struct {
    u8 pad00[0x3C];
    s32 (*set_state)(Hero *, s32, s32, s32, s32);
} HeroMethods;

typedef struct Packet Packet;
struct Packet {
    u8 pad00[0x10];
    u16 place[3];
    u8 id;
    u8 pad17[0x68 - 0x17];
    u8 angle[4];
    u8 state;
    u8 point[0xC];
    u8 pad79[0x98 - 0x79];
    Packet *next;
};

typedef struct {
    u8 pad000[0xA99];
    u8 frame;
    u8 padA9A[0xAA4 - 0xA9A];
    s32 time;
    u8 padAA8;
    s8 delay;
    u8 waiting;
    u8 padAAB;
    Packet *packet;
} Net;

typedef struct {
    u8 pad000[0x27B];
    u8 held;
} Holder;

/* A new place and state that waits for its packet. */
typedef struct {
    f32 position[3];
    f32 angle[3];
    s32 time;
} Change;

struct Hero {
    u8 pad0000[0x14];
    HeroMethods *methods;
    u8 pad0018[0xA0 - 0x18];
    vu0_q position;
    f32 angle[4];
    u8 pad00C0[0x370 - 0xC0];
    s32 state_time;
    u8 pad0374[0x1790 - 0x374];
    vu0_q wanted_front;
    f32 wanted_turn;
    u8 pad17A4[0x25C4 - 0x17A4];
    f32 pace;
    u8 pad25C8[0x25CC - 0x25C8];
    s32 state;
    u8 pad25D0[0x25D4 - 0x25D0];
    s32 state_type;
    s32 last_state;
    u8 pad25DC[0x2EFC - 0x25DC];
    Holder *holder;
    u8 pad2F00[0x2F28 - 0x2F00];
    Net *net;
    u8 pad2F2C;
    u8 change_state;
    u8 change_id;
    u8 change_frame;
    Change change;
    u8 pad2F4C[0x2FC6 - 0x2F4C];
    s16 stamp;
    u8 pad2FC8[0x3A10 - 0x2FC8];
    u8 ready;
    u8 turned;
    u8 packets;
    u8 jump;
    u8 old_state;
    u8 pad3A15[0x3A20 - 0x3A15];
    vu0_q target;
    vu0_q old_position;
    vu0_q offset;
    u8 pad3A50[0x3A60 - 0x3A50];
    vu0_q old_angle;
    u8 pad3A70[0x3A7C - 0x3A70];
    s32 old_id;
    s32 seen_state;
};

typedef struct {
    f32 rate;
} Rate;

extern s32 level_game_time_pal[];
extern s32 game_frame_count;
extern Rate seconds_per_frame;
extern void voice_queue_advance(Net *);
extern void copy_aligned(void *, const void *, u32);
extern f32 angle_distance(f32, f32);
extern void hero_turn_to_heading(Hero *, s32, f32, f32, f32);
extern void hero_teleport(Hero *, vu0_q *, f32 *, s32, s32, s32, s32, s32);
extern vu0_q angles_unpack_bytes(s32 *);
extern s32 hero_action_history_has(Hero *, s32, s32);

/* Joins two pairs of lanes. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* The packet of this frame, or none while it has to wait. */
static __inline__ Packet *packet_now(Hero *hero) {
    Net *net = hero->net;

    return (net->packet != 0 && (net->waiting == 0 || game_frame_count - net->time >= net->delay)) ? net->packet : 0;
}

/* The packet behind the one of this frame. */
static __inline__ Packet *packet_next(Net *net) {
    return net->packet != 0 ? net->packet->next : 0;
}

/* Whether the player is in a state with the flag of the object that holds him set. */
static __inline__ s64 is_held(Hero *hero, s32 state) {
    s64 held;

    if (hero->holder != 0) {
        held = 0;
        if (hero->holder->held != 0) {
            s32 same = hero->state == state;
            held = same;
        }
    } else {
        held = 0;
    }
    return held;
}

/* Takes over a state that another player's machine reports, where the player's own state lets it. */
static __inline__ void follow_state(Hero *hero, s32 state) {
    if (hero->state != state) {
        if (state == 0 || state == 2 ||
            ((hero->state == 1 || hero->state == 0x1D || hero->state == 7) && (state >= 0x95 && state <= 0x97)) ||
            ((hero->state >= 0x95 && hero->state <= 0x97) && (state == 1 || state == 0x1D || state == 7)) ||
            (hero->state_type == 0x14 && state != 0x76)) {
            if (hero->state != 0x37 && state != 0x37 && hero->state != 0x66 && state != 0x16 && state != 0x2B &&
                hero->state != 0x98 && hero->state != 0x8E && hero->state != 0x22 &&
                !(hero->state == 0x31 && hero->state_time < 501) && !(is_held(hero, 0x31) & 0xFF) &&
                hero_action_history_has(hero, 0x98, 10) == 0 && !(hero->state == 0x16 && hero->state_time < 33) &&
                !(hero->state_type == 0x14 && hero->state_time < 176)) {
                hero->methods->set_state(hero, state, 1, 1, 1);
            }
        }
    }
}

/* One row of a matrix. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Turns the player towards three angles: the first row of their rotation is the way to look. */
static __inline__ void turn_towards(Hero *hero, const f32 *angle) {
    vu0_q rows[3];
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q q;

    hero->wanted_turn = angle[2];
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
    rows[0] = make_row(cy * cz, cy * sz, -sy);
    rows[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    rows[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
    hero->wanted_front = rows[0];
    hero_turn_to_heading(hero, 0, 0.28800002f, 0.648f, seconds_per_frame.rate * 24.434608f * hero->pace);
}

/* The square of the distance between two points. */
static __inline__ f32 distance_squared(vu0_q a, const vu0_q *b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_square(vu0_sub_xyz(a, *b)), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Compares a remote player with what the packets say of him: every third frame his place, state and angles, then a new
 * place and state that waited for its packet, and counts the frames of the packet. */
void hero_net_remote_state_sync(Hero *hero) {
    Packet *packet = packet_now(hero);

    if (packet != 0) {
        s32 frame = hero->net->frame;

        if (frame == 2) {
            Packet *next;

            hero->old_position = hero->position;
            hero->old_angle = *(vu0_q *)hero->angle;
            hero->old_state = hero->state;
            hero->old_id = packet->id;
            next = packet_next(hero->net);
            if (next != 0 && next->id == (packet->id + 1) % 256) {
                vu0_q place;
                vu0_q *spot = &place;
                f32 limit;

                place = vu0_set_w(place, vu0_w_bits(0));
                if (*(u32 *)((u8 *)next + 0x14) & 0x1000000) {
                    s32 packed;
                    f32 angle[4];
                    s32 state = next->state;

                    copy_aligned(spot, next->point, 0xC);
                    follow_state(hero, state);
                    copy_aligned(&packed, next->angle, 4);
                    *(vu0_q *)angle = angles_unpack_bytes(&packed);
                    *(s32 *)&angle[3] = 0;
                    if (hero->state_type != 0xE && angle_distance(hero->angle[2], angle[2]) > 229.1831f) {
                        turn_towards(hero, angle);
                    }
                } else {
                    f32 x = next->place[0] * 0.015625f;
                    f32 y = next->place[1] * 0.015625f;
                    f32 z = next->place[2] * 0.015625f;

                    place = vu0_set_xyz(place, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
                }
                limit = 0.3f;
                if (*(u32 *)((u8 *)next + 0x14) & 0x1000000) {
                    limit = 0.2f;
                }
                hero->offset = vu0_sub_xyz(hero->target, place);
                if (hero->state_type != 0xE) {
                    if (vu0_moved(hero->position, place, vu0_float_x(limit))) {
                        hero->jump = 4;
                        hero->offset = vu0_sub_xyz(hero->target, hero->old_position);
                    } else {
                        hero->jump = 0;
                    }
                }
            }
        }
        if (frame >= hero->change_frame && hero->change_id == packet->id) {
            if (hero->state != hero->change_state) {
                f32 *from = hero->change.position;
                vu0_q place = join(vu0_load_pair(from[0], from[1]), vu0_load_pair(from[2], 0));
                f32 angle[4];

                angle[0] = hero->change.angle[0];
                angle[1] = hero->change.angle[1];
                angle[2] = hero->change.angle[2];
                *(s32 *)&angle[3] = 0;
                if (hero->change_state != 0x76 &&
                    (hero->change_state != 0x39 ||
                     (hero->state != 0x98 && hero->state != 0x39 && hero->last_state != 0x98))) {
                    hero->seen_state = hero->change_state;
                    if (hero->seen_state == 0x39 || hero->seen_state == 0x76 || hero->seen_state == 0x7A ||
                        hero->seen_state == 0x7B) {
                        if (distance_squared(hero->position, &place) < 8.0f) {
                            place = hero->position;
                        }
                    }
                    hero_teleport(hero, &place, angle, hero->change_state, 0, 0, 0, 1);
                }
            }
            hero->change_state = 0;
            hero->change_frame = 0xFF;
        } else if (hero->change_frame != 0xFF && level_game_time_pal[0] - hero->change.time > 4000) {
            hero->change_frame = 0xFF;
        }
        hero->net->frame++;
        if (hero->net->frame == 4) {
            voice_queue_advance(hero->net);
            if (++hero->packets > 10) {
                hero->ready = 1;
            }
        }
        hero->stamp = hero->net->frame + (packet->id << 2);
    }
}
