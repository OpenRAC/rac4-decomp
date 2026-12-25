/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Player Player;

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Player *);
} PlayerOps;

struct Player {
    u8 pad0[0x14];
    PlayerOps *ops;
    u8 pad18[0xB8 - 0x18];
    f32 heading;
    u8 padBC[0x270 - 0xBC];
    vu0_q dir;
    u8 pad280[0x2666 - 0x280];
    u8 has_flag;
    u8 pad2667[6];
    u8 active;
    u8 pad266E[0x2EE8 - 0x266E];
    void *carried;
    u8 pad2EEC[0x2F10 - 0x2EEC];
    s32 index;
    s32 team;
    u8 pad2F18[0x2FEA - 0x2F18];
    u8 id;
    u8 pad2FEB[0x31F0 - 0x2FEB];
};

typedef struct {
    Vec home;
    s16 carrier;
    s16 last;
    s16 team;
    u8 away;
    s32 home_cuboid;
    s32 drop_time;
    vu0_q angles;
    vu0_q vel;
    s32 team_count;
} PVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x34 - 0x20];
    u16 flags;
    u8 pad36[0xAC - 0x36];
    PVars *pvars;
    u8 padB0[0xBC - 0xB0];
    s16 classId;
    u8 padBE[0xC0 - 0xBE];
    vu0_q front;
    vu0_q left;
    vu0_q up;
    Vec rot;
} Moby;

typedef struct {
    u32 kind : 4;
    u32 rest : 28;
    s32 f4;
    s32 owner;
} Message;

typedef struct {
    s32 id[4][2];
} TeamIds;

typedef struct {
    u8 pad0[0x70];
    s32 team_count;
    u8 pad74[0x4B8 - 0x74];
    u8 taken[10];
    u8 saved[10];
    u8 pad4CC[0x64C - 0x4CC];
    u8 points[0x10];
    TeamIds *ids;
} Score;

typedef struct {
    u8 pad0[0x1A];
    s8 limit;
} Options;

typedef struct {
    u8 pad0[0x10];
    void (*f10)(s32);
    void (*f14)(s32);
} Hook;

typedef struct {
    u16 count;
    u16 pad2;
    u32 time;
    u32 mask;
} Stat;

extern u8 D_00171D38[];
extern s32 level_game_time[];
extern Stat message_records[];
extern s32 *hero_count_ptr;
extern Options *match_rules;
extern s32 *D_00220710;
extern Moby *moby_array_start;
extern Moby *moby_array_end;
extern Player *D_00344C38[10];
extern Player D_00347AA0[];
extern Score D_0036D600;

extern s32 message_request_once(s32, s32, s32);
extern s32 text_get(s32);
extern Hook *class_vtable_get(s32, s32, s32);
extern void moby_update_bounds(Moby *);
extern void moby_set_state(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern void func_00496CB0(s32, s32);
extern void sound_play_class_on_moby(s32, s32, Moby *, s32);
extern void func_00522BF8(Player *, s32);
extern void func_0053CB20(void *, void *, s32);
extern void func_L00_0061E420(s32, s32, s32);
extern s32 func_L00_0061E6C0(s32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* A vector from three lanes. */
static __inline__ vu0_q make_vec(f32 x, f32 y, f32 z) {
    vu0_q zw = vu0_z_and_zero(z);
    return vu0_join(vu0_quad_floats(x, y), zw);
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* Builds the moby's basis from the sines and cosines of roll, pitch and yaw. */
static __inline__ void set_axes(Moby *moby, vu0_q q0, vu0_q q1, vu0_q q2) {
    f32 r[2];
    f32 sx, cx, sy, cy, sz, cz;
    f32 sxsy, cxsy;

    r[0] = vec_x(q0);
    r[1] = vec_x(__builtin_prot3w(q0));
    sx = r[0];
    cx = r[1];
    r[0] = vec_x(q1);
    r[1] = vec_x(__builtin_prot3w(q1));
    sy = r[0];
    cy = r[1];
    r[0] = vec_x(q2);
    r[1] = vec_x(__builtin_prot3w(q2));
    sz = r[0];
    cz = r[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    moby->front = make_vec(cy * cz, cy * sz, -sy);
    moby->left = make_vec(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    moby->up = make_vec(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* The same from the three angles. */
#define SET_BASIS(moby, vf15, angles)                        \
    {                                                             \
        f32 *angle_ = angles;                                     \
        vu0_q q0 = vu0_call_c60(angle_[0], vf15);                 \
        vu0_q q1 = vu0_call_c60(angle_[1], vf15);                 \
        vu0_q q2 = vu0_call_c60(angle_[2], vf15);                 \
        set_axes(moby, q0, q1, q2);                              \
    }

typedef struct {
    u8 f;
} Flag;

/* Whether a message comes from this machine. */
static __inline__ s32 is_own(Message *msg) {
    Flag r;

    r.f = 0;
    if (msg != NULL) r.f = msg->owner == *D_00220710;
    return r.f;
}

/* One more point or use, up to 0xFFFF. */
static __inline__ void stat_count(Stat *stat) {
    if (stat->count <= 0xFFFE) stat->count++;
}

/* No team may have more points than the limit of the match. */
#define CAP_POINTS(team)                                                                                       \
    if ((u8)D_0021DFF0->limit != 0) {                                                                          \
        D_0036D600.points[team] = D_0036D600.points[team] > (u8)D_0021DFF0->limit ? D_0021DFF0->limit          \
                                                                                  : D_0036D600.points[team];   \
    }

/* Handles a flag event: the initial placement, a player taking it, bringing it in or returning
   it, dropping it, or a new home position. Moves the flag, counts the points and lets the
   announcer say it. */
void flag_handle_event(Moby *moby, Message *event) {
    PVars *vars = moby->pvars;
    s32 message_id = -1;
    s32 sound_index = -1;
    s32 vf15;

    if (is_own(event)) {
        if (event->kind == 0) {
            Vec pos, angles;
            s32 cuboid, slot;
            f32 height, y;

            func_0053CB20(event, &pos, 0xC);
            func_0053CB20(event, &angles, 0xC);
            func_0053CB20(event, &cuboid, 4);
            func_0053CB20(event, &slot, 4);
            y = pos.f[1];
            moby->pos = join(vu0_pair_mixed(pos.f[0], y), vu0_z_and_zero(pos.f[2]));
            height = collision_ground_height(moby->pos, 0, 0, 0.5f, 32.0f);
            moby->pos = vu0_set_z(moby->pos, vu0_float_x(height));
            vars->vel = vu0_set_xyz(vars->vel, join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0x3F800000, 0)));
            vars->home_cuboid = cuboid;
            moby_update_bounds(moby);
            if (D_0036D600.ids != NULL) {
                s32 number = -1;
                s32 n = 0;
                Moby *m;

                for (m = moby_array_start; m != moby_array_end; m++, n++) {
                    if (m == moby) {
                        number = n;
                        break;
                    }
                }
                if (D_0036D600.ids->id[0][slot] == -1 && moby->classId == 0x1C31) {
                    D_0036D600.ids->id[0][slot] = number;
                } else if (D_0036D600.ids->id[1][slot] == -1 && moby->classId == 0x1C2F) {
                    D_0036D600.ids->id[1][slot] = number;
                } else if (D_0036D600.ids->id[2][slot] == -1 && moby->classId == 0x26BC) {
                    D_0036D600.ids->id[2][slot] = number;
                } else if (D_0036D600.ids->id[3][slot] == -1 && moby->classId == 0x26BD) {
                    D_0036D600.ids->id[3][slot] = number;
                }
            }
        }
    } else {
        switch ((u32)event->kind) {
        case 0: {
            s32 player_id;
            Player *player;
            vu0_q unused[2]; /* never used: the frame has these 32 bytes in front of the two slots of the square root */

            func_0053CB20(event, &player_id, 4);
            moby_set_state(moby, 2, -1);
            vars->last = vars->carrier;
            vars->carrier = player_id;
            player = D_00344C38[player_id];
            if (player != NULL) {
                player->has_flag = 1;
                player->carried = moby;
                if (length_of(vu0_sub_xyz(moby->pos, vars->home.q)) < 4.0f) {
                    Hook *hook = class_vtable_get(0x266E, 0, 0x18);

                    if (hook != NULL && hook->f10 != NULL) hook->f14(vars->team);
                }
                if (player->active) {
                    message_request_once(0x2F76, 0x657, 2);
                    if (D_00171D38[5] && (func_L00_0061E6C0(player->ops->f4C(player)) & 0x20)) {
                        if ((D_00171D38 + player->index)[0xA8] == 0) {
                            if (message_records[2038].count == 0) {
                                s32 pad = player->ops->f4C(player);

                                func_L00_0061E420(pad, text_get(0x3484), 0xB4);
                                stat_count(&message_records[2038]);
                            }
                        } else if (message_records[2036].count == 0) {
                            s32 pad = player->ops->f4C(player);

                            func_L00_0061E420(pad, text_get(0x346E), 0xB4);
                            stat_count(&message_records[2036]);
                        }
                    }
                }
            }
            if (vars->team == 0) message_id = 0x2F79;
            else if (vars->team == 1) message_id = 0x2F7A;
            else if (vars->team == 2) message_id = 0x2F7B;
            else if (vars->team == 3) message_id = 0x2F7C;
            sound_index = 0;
            break;
        }
        case 1: {
            u8 captured, player_id;

            func_0053CB20(event, &captured, 1);
            func_0053CB20(event, &player_id, 1);
            moby->pos = join(vu0_load_pair(vars->home.f[0], vars->home.f[1]), vu0_load_pair(vars->home.f[2], 0));
            moby->rot.q = vars->angles;
            vars->vel = vu0_set_xyz(vars->vel, join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0x3F800000, 0)));
            if (vars->carrier >= 0 && D_00344C38[vars->carrier] != NULL) func_00522BF8(D_00344C38[vars->carrier], 1);
            vars->last = vars->carrier = -1;
            if (captured) {
                s32 team = 10;

                sound_index = 3;
                if (player_id != 0xFF) {
                    D_0036D600.taken[player_id]++;
                    if (D_00344C38[player_id] != NULL) team = D_00344C38[player_id]->team;
                }
                if (team != 10) {
                    D_0036D600.points[team]++;
                    CAP_POINTS(team);
                    if (D_0036D600.team_count >= 3 && vars->team_count >= 3 && D_0036D600.points[vars->team] != 0) {
                        D_0036D600.points[vars->team]--;
                        CAP_POINTS(vars->team);
                    }
                }
                if (team == 0) message_id = 0x13D6;
                else if (team == 1) message_id = 0x13D5;
                else if (team == 2) message_id = 0x2F7D;
                else if (team == 3) message_id = 0x2F7E;
                if (team != 10) {
                    Hook *hook = class_vtable_get(0x266E, 0, 0x18);

                    if (hook != NULL && hook->f10 != NULL) hook->f10(team);
                }
            } else {
                if (player_id != 0xFF) {
                    sound_index = 2;
                    D_0036D600.saved[player_id]++;
                }
                if (vars->team == 0) message_id = 0x1415;
                else if (vars->team == 1) message_id = 0x1416;
                else if (vars->team == 2) message_id = 0x2F81;
                else if (vars->team == 3) message_id = 0x2F82;
            }
            {
                Vec angles;

                angles.q = vars->angles;
                angles.f[1] += -1.5707964f;
                SET_BASIS(moby, vf15, angles.f);
            }
            moby->flags &= ~0x41;
            vars->drop_time = level_game_time[0];
            moby_set_state(moby, 1, -1);
            break;
        }
        case 2: {
            vu0_q place;
            s32 lay = 1;

            func_0053CB20(event, &place, 0x10);
            sound_index = 1;
            moby_set_state(moby, 1, -1);
            moby->pos = place;
            vars->vel = vu0_set_xyz(vars->vel, join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0x3F800000, 0)));
            if (vars->carrier >= 0) {
                Player *player = D_00344C38[vars->carrier];

                if (player != NULL) {
                    func_00522BF8(player, 1);
                    lay = 0;
                    moby->rot.f[2] = player->heading + 1.5707964f;
                    vars->vel = vu0_resize_copy(player->dir, -1.0f);
                }
            }
            if (vars->team == 0) message_id = 0x1414;
            else if (vars->team == 1) message_id = 0x1413;
            else if (vars->team == 2) message_id = 0x2F7F;
            else if (vars->team == 3) message_id = 0x2F80;
            if (lay) {
                Vec angles;

                angles.q = vars->angles;
                angles.f[1] += -1.5707964f;
                SET_BASIS(moby, vf15, angles.f);
            }
            vars->drop_time = level_game_time[0];
            vars->last = vars->carrier;
            vars->carrier = -1;
            moby->flags &= ~0x41;
            break;
        }
        case 3: {
            Vec pos;
            f32 y;

            func_0053CB20(event, &pos, 0xC);
            y = pos.f[1];
            moby->pos = join(vu0_pair_mixed(pos.f[0], y), vu0_z_and_zero(pos.f[2]));
            vars->home.q = pos.q;
            vars->vel = vu0_set_xyz(vars->vel, join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0x3F800000, 0)));
            vars->away = 1;
            break;
        }
        }
    }
    if (sound_index >= 0) sound_play_class_on_moby(sound_index, 0x110, moby, 0x1C2F);
    if (message_id >= 0) {
        Player *player = D_00347AA0;
        s32 i;

        for (i = 0; i < *hero_count_ptr; i++, player = &D_00347AA0[i]) {
            func_00496CB0(player->id, message_id);
        }
    }
}
