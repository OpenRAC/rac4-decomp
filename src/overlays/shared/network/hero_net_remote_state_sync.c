/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Hero Hero;

typedef struct {
    u8 pad00[0x3C];
    s32 (*set_state)(Hero *, s32, s32, s32, s32);
} HeroVt;

typedef struct {
    u8 pad00[0x10];
    u16 place[3];
    u8 id;
    u8 flags;
    u8 pad18[0x68 - 0x18];
    u8 angle[4];
    u8 state;
    u8 point[0xC];
    u8 pad79[0x98 - 0x79];
} Packet;

typedef struct {
    Packet now;
    Packet *next;
} Entry;

typedef struct {
    u8 pad000[0xA99];
    u8 frame;
    u8 padA9A[0xAA4 - 0xA9A];
    s32 time;
    u8 padAA8;
    s8 delay;
    u8 waiting;
    u8 padAAB;
    Entry *entry;
} Net;

typedef struct {
    u8 pad000[0x27B];
    u8 linked;
} Seat;

struct Hero {
    u8 pad0000[0x14];
    HeroVt *vt;
    u8 pad0018[0xA0 - 0x18];
    vu0_q position;
    vu0_q angle;
    u8 pad00C0[0x370 - 0xC0];
    s32 state_time;
    u8 pad0374[0x1790 - 0x374];
    vu0_q aim;
    f32 heading;
    u8 pad17A4[0x25C4 - 0x17A4];
    f32 time_scale;
    u8 pad25C8[0x25CC - 0x25C8];
    s32 state;
    u8 pad25D0[0x25D4 - 0x25D0];
    s32 state_type;
    s32 last_state;
    u8 pad25DC[0x2EFC - 0x25DC];
    Seat *seat;
    u8 pad2F00[0x2F28 - 0x2F00];
    Net *net;
    u8 pad2F2C;
    u8 new_state;
    u8 new_id;
    u8 new_frame;
    f32 new_position[3];
    f32 new_angle[3];
    s32 new_time;
    u8 pad2F4C[0x2FC6 - 0x2F4C];
    u16 count;
    u8 pad2FC8[0x3A10 - 0x2FC8];
    u8 ready;
    u8 pad3A11;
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

typedef struct {
    f32 x, y, z;
    s32 w;
} __attribute__((aligned(16))) Angles;

extern Rate seconds_per_frame;
extern s32 game_frame_count;
extern s32 level_game_time[];

extern void voice_queue_advance(void *);
extern void copy_aligned(void *, const void *, u32);
extern f32 angle_distance(f32, f32);
extern void hero_turn_to_heading(Hero *, s32, f32, f32, f32);
extern void hero_teleport(Hero *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32);
extern vu0_q angles_unpack_bytes(s32 *);
extern s32 hero_action_history_has(Hero *, s32, s32);

/* Returns a vector made of two halves. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Whether the player is in the state and the thing he sits on is linked. */
static __inline__ s64 is_held(Hero *hero, s32 state) {
    s64 held;

    if (hero->seat != 0) {
        held = 0;
        if (hero->seat->linked != 0) {
            s32 same = hero->state == state;
            held = same;
        }
    } else {
        held = 0;
    }
    return held;
}

/* Sets the hero's aim and heading from three angles and turns him toward them. */
static __inline__ void look_along(Hero *hero, Angles *angle) {
    vu0_q m[3];
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz;
    vu0_q lanes;

    lanes = vu0_call_c60(angle->x, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle->y, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle->z, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    {
        f32 cxsz = cx * sz;
        f32 cxcz = cx * cz;
        /* FAKEMATCH: the register of -cz * sx is named. It and the sum that starts with cx * cz have the same rank when local-alloc gives
         * out the registers (3 * 8 / 30 = 2 * 6 / 15); GCC serves the older one, -cz * sx, first and gives it $f2, the disc has it in $f4. */
        register f32 back __asm__("$f4");

        m[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
        m[1] = vu0_join(vu0_quad_floats(cz * (sx * sy) - cxsz, cxcz + (sx * sy) * sz), vu0_z_and_zero(cy * sx));
        m[2] = vu0_join(vu0_quad_floats((cx * sy) * cz + sx * sz, (back = -cz * sx) + (cx * sy) * sz), vu0_z_and_zero(cx * cy));
    }
    hero->aim = m[0];
    hero->heading = angle->z;
    hero_turn_to_heading(hero, 0, 0.2f, 0.45f, seconds_per_frame.rate * 24.434608f * hero->time_scale);
}

/* Returns the packet entry of this frame, or none while it has to wait. */
static __inline__ Entry *entry_now(Hero *hero) {
    Net *net = hero->net;

    if (net->entry != 0 && (net->waiting == 0 || game_frame_count - net->time >= net->delay)) {
        return net->entry;
    }
    return 0;
}

/* Returns the packet that follows the current entry, or none. */
static __inline__ Packet *packet_after(Hero *hero) {
    Net *net = hero->net;
    Packet *packet = 0;

    if (net->entry != 0) {
        packet = net->entry->next;
    }
    return packet;
}

/* Puts a remote player into the state of the packet, unless his own state must not be left for it. */
static __inline__ void follow_state(Hero *hero, s32 state) {
    if (hero->state != state) {
        if (state == 0 || state == 2 ||
            ((hero->state == 1 || hero->state == 0x1D || hero->state == 7) && (u32)(state - 0x95) < 3) ||
            ((u32)(hero->state - 0x95) < 3 && (state == 1 || state == 0x1D || state == 7)) ||
            (hero->state_type == 0x14 && state != 0x76)) {
            if (hero->state != 0x37 && state != 0x37 && hero->state != 0x66 && state != 0x16 && state != 0x2B &&
                hero->state != 0x98 && hero->state != 0x8E && hero->state != 0x22 &&
                (hero->state != 0x31 || hero->state_time > 500) && !(is_held(hero, 0x31) & 0xFF) &&
                !hero_action_history_has(hero, 0x98, 10) && (hero->state != 0x16 || hero->state_time > 37) &&
                (hero->state_type != 0x14 || hero->state_time > 210)) {
                hero->vt->set_state(hero, state, 1, 1, 1);
            }
        }
    }
}

static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q sum[1];
    vu0_q d = vu0_sub_xyz(a, b);

    sum[0] = vu0_sum_xyz(vu0_mul(d, d), vu0_ones());
    return vu0_read_x(sum[0]);
}

/* Compares a remote player with the packet that has just arrived, once for every four frames: takes over its state,
 * heading and position error, plays a state sent apart when its frame has come, and counts the packets used up.
 * place is read before it is set, as on the disc: its w is set first, x, y and z come after it. */
void hero_net_remote_state_sync(Hero *hero) {
    Entry *entry = entry_now(hero);
    Packet *now = &entry->now;
    s32 frame;
    Angles angle;

    if (entry != 0) {
        frame = hero->net->frame;
        if (frame == 2) {
            Packet *packet;

            hero->old_position = hero->position;
            hero->old_angle = hero->angle;
            hero->old_state = hero->state;
            hero->old_id = now->id;
            packet = packet_after(hero);
            if (packet != 0 && packet->id == (now->id + 1) % 256) {
                vu0_q place;
                vu0_q *to = &place;
                s32 packed;
                f32 limit;

                place = vu0_set_w(place, vu0_w_bits(0));
                                if (*(u32 *)((u8 *)packet + 0x14) & 0x1000000) {
                    s32 state = packet->state;

                    copy_aligned(to, packet->point, 0xC);
                    follow_state(hero, state);
                    copy_aligned(&packed, packet->angle, 4);
                    *(vu0_q *)&angle = angles_unpack_bytes(&packed);
                    angle.w = 0;
                    if (hero->state_type != 0xE && angle_distance(((f32 *)&hero->angle)[2], angle.z) > 229.18311f) {
                        look_along(hero, &angle);
                    }
                } else {
                    f32 x = packet->place[0] * 0.015625f;
                    f32 y = packet->place[1] * 0.015625f;
                    f32 z = packet->place[2] * 0.015625f;

                    place = vu0_set_xyz(place, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
                }
                limit = 0.3f;
                if (*(u32 *)((u8 *)packet + 0x14) & 0x1000000) {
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
        if (frame >= hero->new_frame && hero->new_id == now->id) {
            if (hero->state != hero->new_state) {
                vu0_q place;

                {
                    f32 *from = hero->new_position;

                    place = join(vu0_load_pair(from[0], from[1]), vu0_load_pair(from[2], 0.0f));
                }
                angle.x = hero->new_angle[0];
                angle.y = hero->new_angle[1];
                angle.z = hero->new_angle[2];
                angle.w = 0;
                if (hero->new_state != 0x76 &&
                    !(hero->new_state == 0x39 && (hero->state == 0x98 || hero->state == 0x39 || hero->last_state == 0x98))) {
                    s32 wanted = hero->new_state;

                    hero->seen_state = wanted;
                    if (wanted == 0x39 || wanted == 0x76 || wanted == 0x7A || wanted == 0x7B) {
                        if (distance2(hero->position, place) < 8.0f) {
                            place = hero->position;
                        }
                    }
                    hero_teleport(hero, &place, (vu0_q *)&angle, hero->new_state, 0, 0, 0, 1);
                }
            }
            hero->new_state = 0;
            hero->new_frame = 0xFF;
        } else if (hero->new_frame != 0xFF && level_game_time[0] - hero->new_time > 4000) {
            hero->new_frame = 0xFF;
        }
        hero->net->frame++;
        if (hero->net->frame == 4) {
            voice_queue_advance(hero->net);
            hero->packets++;
            if (hero->packets > 10) {
                hero->ready = 1;
            }
        }
        hero->count = hero->net->frame + now->id * 4;
    }
}
