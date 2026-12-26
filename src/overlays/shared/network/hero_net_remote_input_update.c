/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 buttons[0x14];
} PadState;

typedef struct {
    u8 sticks[4][2];
    u8 pad08[0x10 - 8];
    u16 place[3];
    u8 id;
    u8 pad17;
    PadState pads[4];
    u8 angle[4];
    u8 state;
    u8 point[0xC];
} Packet;

typedef struct {
    u8 pad000[0x14];
    u32 flags;
    u8 pad018[0xA99 - 0x18];
    u8 frame;
    u8 padA9A[0xAA4 - 0xA9A];
    s32 time;
    u8 padAA8;
    s8 delay;
    u8 waiting;
    u8 padAAB;
    Packet *packet;
    u8 padAB0[0xAB4 - 0xAB0];
    PadState pad;
} Net;

typedef struct {
    u8 pad000[0x108];
    f32 stick_x;
    f32 stick_y;
    u8 pad110[0x1A0 - 0x110];
    s32 held;
    u8 pad1A4[0x1D4 - 0x1A4];
    s32 moved;
} Input;

typedef struct {
    u8 pad0000[0xA0];
    vu0_q position;
    u8 pad00B0[0x120 - 0xB0];
    f32 stick[4];
    u8 pad0130[0x380 - 0x130];
    s32 still_time;
    s32 moving_time;
    u8 pad0388[0x3CE - 0x388];
    s16 f3CE;
    u8 pad03D0[0x1E60 - 0x3D0];
    vu0_q push;
    u8 pad1E70[0x25CC - 0x1E70];
    s32 state;
    u8 pad25D0[0x25D4 - 0x25D0];
    s32 state_type;
    u8 pad25D8[0x2E08 - 0x25D8];
    f32 stick_length;
    f32 stick_angle;
    u8 pad2E10[0x2E38 - 0x2E10];
    f32 raw_length;
    u8 pad2E3C[0x2F00 - 0x2E3C];
    Input *input;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 player;
    u8 pad2F14[0x2F28 - 0x2F14];
    Net *net;
    u8 pad2F2C[0x2FCB - 0x2F2C];
    u8 pushed;
    u8 pad2FCC[0x3A10 - 0x2FCC];
    u8 ready;
    u8 turned;
    u8 pad3A12;
    u8 jump;
    u8 old_state;
    u8 pad3A15[0x3A20 - 0x3A15];
    vu0_q target;
    vu0_q old_position;
    vu0_q offset;
    f32 angle[3];
    union { f32 f; s32 w; } angle_age;
    f32 old_angle[4];
    f32 distance;
    f32 turn;
    u8 pad3A78[0x3A7C - 0x3A78];
    s32 old_id;
    s32 seen_state;
    u8 pad3A84[0x3A90 - 0x3A84];
    vu0_q slow_push;
} Hero;

extern s32 game_frame_count;

extern void copy_aligned(void *, const void *, u32);
extern vu0_q angles_unpack_bytes(s32 *);
extern void hero_net_apply_remote_action(Hero *, s32);
extern f32 angle_distance(f32, f32);
extern void hero_teleport(Hero *, vu0_q *, f32 *, s32, s32, s32, s32, s32);
extern s32 hero_action_history_has_secondary(Hero *, s32, s32);
extern s32 hero_action_history_has(Hero *, s32, s32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern void hero_net_update_remote_pad(Hero *);
extern void hero_update_strafe_flag(Hero *);
extern s32 pad_button_remap_for_player(s32, s32);
extern f32 vector_length_capped_one(Hero *, f32 *);
extern f32 math_atan2(f32, f32);

/* Raises the z of v to at least x. */
static __inline__ vu0_q max_z(vu0_q v, vu0_q x) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* Lowers the z of v to at most x. */
static __inline__ vu0_q min_z(vu0_q v, vu0_q x) {
    __asm__("vminix.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* The packet of this frame, or none while it has to wait. */
static __inline__ Packet *packet_now(Hero *hero) {
    Net *net = hero->net;

    return (net->packet != 0 && (net->waiting == 0 || game_frame_count - net->time >= net->delay)) ? net->packet : 0;
}

/* The distance between two points. */
static __inline__ f32 distance(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];
    vu0_q to = *b;
    vu0_q d = vu0_sub_xyz(*a, to);

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(d, d), vu0_ones()), saved));
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q squares = vu0_mul(v, v);

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(squares, vu0_ones()), saved));
}

/* Lets a push rise or fall by no more than 0.015. */
static __inline__ void set_push(vu0_q *push, vu0_q v) {
    *push = v;
    *push = max_z(*push, vu0_const_x(0xBC75C28F));
    *push = min_z(*push, vu0_const_x(0x3C75C28F));
}

/* Feeds a remote player with the packet of this frame: his place and angles once for every four frames, then the pad,
 * and pushes him by the error of his place for as long as the correction lasts. */
void hero_net_remote_input_update(Hero *hero) {
    Packet *packet = packet_now(hero);

    if (packet != 0) {
        s32 frame = hero->net->frame;

        if (frame == 0) {
            f32 x, y, z;
            vu0_q *target = &hero->target;

            hero->turned = 0;
            x = packet->place[0] * 0.015625f;
            y = packet->place[1] * 0.015625f;
            z = packet->place[2] * 0.015625f;
            hero->target = vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
            if (*(u32 *)((u8 *)packet + 0x14) & 0x1000000) {
                s32 packed;
                s32 state;

                copy_aligned(&packed, packet->angle, 4);
                *(vu0_q *)hero->angle = angles_unpack_bytes(&packed);
                hero->angle_age.w = 0;
                state = packet->state;
                hero->seen_state = state;
                copy_aligned(target, packet->point, 0xC);
                if (hero->old_state != state) {
                    hero_net_apply_remote_action(hero, state);
                }
            } else {
                hero->angle_age.f = 1.0f;
            }
            hero->distance = distance(&hero->position, &hero->target) * 0.25f;
            if (hero->ready != 0 && hero->jump == 0 && hero->old_id == (packet->id + 255) % 256) {
                f32 limit = 0.04f;

                if (*(u32 *)((u8 *)packet + 0x14) & 0x1000000) {
                    limit = 0.03f;
                }
                hero->offset = vu0_sub_xyz(hero->target, hero->old_position);
                if (vu0_moved(hero->old_position, hero->target, vu0_float_x(limit))) {
                    hero->jump = 4;
                }
                if (hero->angle_age.f == 0.0f) {
                    hero->turn = angle_distance(hero->old_angle[2], hero->angle[2]);
                    if (hero->turn > 114.591553f) {
                        hero->turned = 1;
                    }
                }
            }
        }
        copy_aligned(&hero->net->pad, &packet->pads[frame], sizeof(PadState));
        if ((*(u32 *)((u8 *)packet + 0x14) & 0xC000000) == 0x4000000) {
            copy_aligned((u8 *)hero->net + 0xAB8, packet->sticks[frame], 2);
            hero->net->flags |= 4;
        } else {
            hero->net->flags &= ~4;
        }
        if (hero->jump != 0) {
            hero->jump--;
            if (hero->state != 0x31 && length_of(hero->offset) > 6.0f) {
                hero_teleport(hero, &hero->target, hero->angle, -1, 0, 0, 0, 1);
                hero->jump = 0;
            } else if (hero->state == 0x2C || hero->state_type == 0xE) {
                hero->pushed = 1;
                set_push(&hero->push, vu0_scale_xyz(vu0_sub_xyz(hero->position, hero->target), vu0_float_x(-1.0f / (5 - frame))));
            } else if (hero->state_type == 7 || hero->state_type == 2) {
                hero->pushed = 1;
                set_push(&hero->push, vu0_scale_xyz(hero->offset, vu0_const_x(0x3E800000)));
            } else if (hero->state_type == 0x14 || hero_action_history_has_secondary(hero, 0x14, 10) || hero->state == 0x7E ||
                       hero->state == 0x7A || hero->state == 0x99 || hero->state == 0x31 ||
                       hero_action_history_has(hero, 0x7E, 10) || hero_action_history_has(hero, 0x7A, 10) ||
                       hero_action_history_has(hero, 0x31, 10) || hero_action_history_has(hero, 0x99, 10) ||
                       hero_action_history_has(hero, 0x98, 0x5A)) {
                hero->jump = 0;
            } else if (hero->state_type != 4 && hero->state_type != 6 && !hero_action_history_has(hero, 0x16, 10) &&
                       !hero_action_history_has_secondary(hero, 4, 10) && !hero_action_history_has_secondary(hero, 6, 10)) {
                set_push(&hero->slow_push, vu0_scale_xyz(hero->offset, vu0_const_x(0x3E800000)));
            } else {
                hero->push = vector_limit_length(vu0_set_z(vu0_scale_xyz(hero->offset, vu0_const_x(0x3E800000)), vu0_const_x(0)), 0.15f);
                hero->pushed = 1;
            }
        }
        hero_net_update_remote_pad(hero);
        hero_update_strafe_flag(hero);
        if ((hero->input->held & pad_button_remap_for_player(4, hero->player)) == 0) {
            hero->f3CE = 0;
        }
        if (hero->input->moved != 0) {
            hero->still_time = 0;
            hero->moving_time++;
        } else {
            hero->moving_time = 0;
            hero->still_time++;
        }
        hero->stick[0] = hero->input->stick_x;
        hero->stick[1] = -hero->input->stick_y;
        hero->raw_length = vector_length_capped_one(hero, hero->stick);
        hero->stick_length = vector_length_capped_one(hero, hero->stick);
        hero->stick_angle = math_atan2(hero->stick[0], hero->stick[1]);
    }
}
