/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s16 kind;
    u8 pad02[0x66];
    s32 user;
} Owner;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 group;
    u8 pad22[0xF];
    u8 f31;
    u8 pad32[0x7A];
    Owner *pvars;
    u8 padB0[0xC];
    s16 class_id;
    u8 padBE[0x42];
} Moby;

typedef struct {
    u8 pad00[8];
    s16 kind;
    u8 fA;
    u8 padB;
    s32 place;
} CommandRequest;

typedef struct {
    s32 texture;
    s32 color;
    u8 f8;
    u8 shared;
    u8 fA;
    u8 padB;
    s32 duration;
    s32 sound_index;
    s32 text_id;
    s16 button;
    s16 rank;
    f32 radius;
} NoticeType;

typedef struct {
    s32 id;
    Moby *object;
    s32 f8;
    s32 start;
    s32 held;
    s32 place;
} SquadNotice;

typedef struct {
    u8 pad00[3];
    u8 f3;
    u8 pad04[0x1C];
    s32 f20;
} SquadState;

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
    u8 padB0[0x40];
    vu0_q eye;
    u8 pad100[0x1C8];
    f32 ground_height;
    u8 pad2CC[4];
    f32 f2D0;
    u8 pad2D4[0x164];
    u8 f438;
    u8 pad439[0x219B];
    s32 state_type;
    u8 pad25D8[0x9E0];
    u8 f2FB8;
} Player;

typedef struct {
    vu0_q position;
    u8 pad10[8];
    f32 turn;
    u8 pad1C[0x41C];
    f32 fov;
    u8 pad43C[0x34];
} Camera;

typedef struct {
    u8 pad00[0x26];
    s16 f26;
} Health;

typedef struct {
    u8 pad00[0x24];
    void (*f24)(Moby *, vu0_q *);
} Hook;

typedef struct {
    s32 kind;
    Moby *moby;
} Choice;

typedef struct {
    vu0_q q;
} Point;

typedef union {
    u8 set;
} Flag;

extern SquadState *squad_get(void);
extern void request_moby_list_build(void);
extern void func_0047EB58(void);
extern void func_0047EB50(void);
extern s32 message_request_once(s32, s32, s32);
extern CommandRequest *moby_get_command_request(Moby *);
extern Health *moby_get_damage_vars(Moby *);
extern s32 squad_command_is_available(s32);
extern f32 math_atan2(f32, f32);
extern f32 angle_distance(f32, f32);
extern Hook *class_vtable_get(s32, s32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);

extern s32 current_level;
extern Player *D_0021EDB8;
extern s32 current_challenge_index;
extern s32 D_002212B0[2];
extern Moby *moby_array;
extern s32 moby_group_last_index;
extern Camera cameras[];
extern Moby *coll_hit_moby[];
extern s16 *moby_group_member_lists[];
extern NoticeType notice_types[];
extern SquadNotice squad_notices[];
extern Moby *request_mobys[];
s32 request_moby_count = 0;

/* The squared distance of two points on the ground. */
static __inline__ f32 flat_distance2(vu0_q a, vu0_q b) {
    vu0_q sum[1];
    vu0_q way = vu0_sub_xyz(a, b);

    sum[0] = vu0_sum_xy(vu0_mul(way, way));
    return vu0_read_x(sum[0]);
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q way) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(way, way), vu0_ones()), saved));
}

/* Whether a message of this kind is already shown for the moby. */
static __inline__ s32 is_shown(CommandRequest *request, NoticeType *info, Moby *moby) {
    s32 shown = 0;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (squad_notices[i].id == request->kind && info->shared && squad_notices[i].object == moby) {
            shown = 1;
        }
    }
    return shown;
}

/* Whether the player stands too far above the moby. */
static __inline__ u8 is_below(Player *player, Moby *moby, CommandRequest *request, NoticeType *info) {
    Flag below;

    below.set = 0;
    if (vu0_lane_z(player->position) - vu0_lane_z(moby->position) > info->radius * 0.125f
        && !(current_level == 13 && request->kind == 4) && player->state_type != 9) {
        below.set = 1;
    }
    return below.set;
}

/* The square of a number. */
static __inline__ f32 square(f32 x) {
    return x * x;
}

/* The square of the way from which the moby can be used. */
static __inline__ f32 reach_of(NoticeType *info, Moby *moby, Moby *current) {
    if (moby == current) {
        return square(info->radius + 2.0f);
    }
    return square(info->radius);
}

/* Whether a lies more than two units above b. */
static __inline__ s32 is_above(vu0_q b, vu0_q a) {
    return vec_z(a) - 2.0f > vec_z(b);
}

/* Whether the way from the player to a is longer than the way to b. */
static __inline__ s32 is_farther(Player *player, vu0_q a, vu0_q b) {
    return flat_distance2(player->position, a) > flat_distance2(player->position, b);
}

/* Whether the moby is nearer to the player than the given distance. */
static __inline__ s32 is_nearer(Moby *moby, Player *player, f32 distance) {
    return flat_distance2(moby->position, player->position) < distance;
}

/* Moves a point up by two units. */
static __inline__ void raise(vu0_q *point) {
    *point = vu0_add_z(*point, vu0_lit_x(2.0f));
}

/* Chooses the moby whose action the given button starts: the one of the highest rank, then the
   nearest. Returns 0 if there is none. */
s32 squad_command_find_target(Choice *choice, s32 button, Moby *current) {
    SquadState *state = squad_get();
    s32 rank = 0;
    s32 found = 0;
    s32 i;

    request_moby_list_build();
    func_0047EB58();
    choice->kind = 0;
    choice->moby = 0;
    if (button == notice_types[12].button && D_0021EDB8->f2FB8 && state->f20 > 0) {
        found = 1;
        message_request_once(0x293C, 0x2B3, 2);
        choice->moby = 0;
        choice->kind = 12;
        rank = notice_types[12].rank;
    }
    if (button == notice_types[1].button && state->f3) {
        choice->moby = 0;
        choice->kind = 1;
        found = 1;
        rank = notice_types[1].rank;
    }
    for (i = 0; i < request_moby_count; i++) {
        Moby *moby = request_mobys[i];
        CommandRequest *request = moby_get_command_request(moby);
        NoticeType *info = notice_types;
        Health *health;
        f32 reach, distance;
        Player *player;

        if (request != 0) {
            info = &notice_types[request->kind];
        }
        health = moby_get_damage_vars(moby);
        if (moby == 0 || moby->state == 0xFE || moby->state == 0xFD) {
            continue;
        }
        if (request == 0 || !request->fA || request->kind == 0) {
            continue;
        }
        if (info->button != button || info->rank < rank) {
            continue;
        }
        if (!state->f3 && request->kind != 9) {
            continue;
        }
        if (!info->fA || is_shown(request, info, moby)) {
            continue;
        }
        if (request->kind == 4 && (health == 0 || health->f26 > 0)) {
            continue;
        }
        player = D_0021EDB8;
        if ((u8)is_below(player, moby, request, info) || !squad_command_is_available(request->kind)) {
            continue;
        }
        reach = reach_of(info, moby, current);
        if (request->kind == 2 && current_level == 2) {
            reach = 676.0f;
        } else if (request->kind == 10 && current_level == 2 && current_challenge_index == 1) {
            reach = 676.0f;
        } else if (request->kind == 4 && current_level == 6 && current_challenge_index == 1 && D_0021EDB8->state_type == 9) {
            reach = 2304.0f;
        } else if (request->kind == 4 && moby->class_id == 0x2408) {
            reach = 400.0f;
        }
        player = D_0021EDB8;
        distance = flat_distance2(player->position, moby->position);
        if (distance > reach) {
            continue;
        }
        if (distance > 100.0f && request->kind != 11 && request->kind != 9) {
            f32 view = cameras[0].fov * (moby == current ? 0.7125f : 0.475f);

            if (angle_distance(math_atan2(vec_x(moby->position) - vec_x(cameras[0].position),
                                            vec_y(moby->position) - vec_y(cameras[0].position)),
                              cameras[0].turn) > view) {
                continue;
            }
        }
        if (request->kind == 6) {
            vu0_q at = D_0021EDB8->position;

            player = D_0021EDB8;
            if ((u8)is_above(at, moby->position)) {
                continue;
            }
            if (moby->pvars != 0 && (u8)is_farther(player, moby->position,
                                                  moby_array[moby->pvars->user].position)) {
                continue;
            }
        }
        if (request->kind == 5 && (current_level == 8 || current_level == 28)) {
            Hook *hook = class_vtable_get(moby->class_id, 12, 0x28);
            vu0_q place;

            if (hook != 0) {
                vu0_q sum[1];
                vu0_q other_place, middle;
                s16 *id;
                s32 count = 0;

                hook->f24(moby, &place);
                middle = *(vu0_q *)D_002212B0;
                for (id = moby_group_member_lists[moby->group]; moby->group != 0xFF && moby->group <= moby_group_last_index && id != 0
                     && (id[-1] >= 0 || id == moby_group_member_lists[moby->group]); id++) {
                    Moby *other = &moby_array[*id & 0x7FFF];

                    if (other == 0) {
                        break;
                    }
                    hook = class_vtable_get(other->class_id, 12, 0x28);
                    if (hook != 0) {
                        hook->f24(other, &other_place);
                        if (length_of(vu0_sub_xyz(place, other_place)) < 0.1f) {
                            count++;
                            middle = vu0_add_xyz(middle, other->position);
                        }
                    }
                }
                middle = vu0_scale_xyz(middle, vu0_float_x(1.0f / count));
                sum[0] = vu0_sum_lo_xyz(vu0_mul(vu0_sub_xyz(D_0021EDB8->position, middle),
                                                vu0_sub_xyz(place, middle)), vu0_ones());
                if (vu0_read_x(sum[0]) < 0.0f) {
                    continue;
                }
            }
        }
        if (request->kind == 10) {
            Point eye, end;
            vu0_q way;

            if (D_0021EDB8->state_type != 9) {
                if (D_0021EDB8->f438 || D_0021EDB8->f2D0 > 0.87266463f) {
                    continue;
                }
                if (fabs_asm(D_0021EDB8->ground_height - vu0_lane_z(moby->position)) > 4.0f) {
                    continue;
                }
            }
            player = D_0021EDB8;
            eye.q = player->eye;
            raise(&eye.q);
            end.q = moby->position;
            raise(&end.q);
            end.q = vu0_sub_xyz(end.q, eye.q);
            way = vu0_resize_at(&end.q, length_of(end.q) - 4.0f);
            end.q = vu0_add_xyz(eye.q, way);
            if (coll_test_line(&eye.q, &end.q, 0, 0, 0) && (coll_hit_moby[0] == 0 || coll_hit_moby[0]->class_id != 0x268B)) {
                continue;
            }
        }
        if (info->rank == rank) {
            if ((!moby->f31 && !choice->moby->f31) || (moby->f31 && choice->moby->f31)) {
                if ((u8)is_nearer(choice->moby, D_0021EDB8, distance)) {
                    continue;
                }
            } else if (!moby->f31) {
                continue;
            }
        }
        rank = info->rank;
        choice->kind = request->kind;
        choice->moby = moby;
        found = 1;
    }
    func_0047EB50();
    return found;
}
