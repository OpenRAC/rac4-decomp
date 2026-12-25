/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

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
    u8 f2666;
    u8 pad2667[6];
    u8 active;
    u8 pad266E[0x2EE8 - 0x266E];
    void *carried;
    u8 pad2EEC[0x2F10 - 0x2EEC];
    s32 index;
    s32 team;
    u8 pad2F18[0x2FEA - 0x2F18];
    u8 f2FEA;
    u8 pad2FEB[0x31F0 - 0x2FEB];
};

typedef struct {
    Vec home;
    s16 carrier;
    s16 last;
    s16 team;
    u8 away;
    s32 cuboid;
    s32 time;
    vu0_q angles;
    vu0_q vel;
    s32 count;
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
    s32 count;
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
extern s32 D_00172378[];
extern Stat D_001F1400[];
extern s32 *D_0021DDA4;
extern Options *D_0021DFF0;
extern s32 *D_00220710;
extern f32 D_00221430[];
extern Moby *D_00222794;
extern Moby *D_002227B0;
extern Player *D_00344C38[10];
extern Player D_00347AA0[];
extern Score D_0036D600;

extern s32 func_0045D950(s32, s32, s32);
extern s32 func_0045E038(s32);
extern Hook *func_0046D428(s32, s32, s32);
extern void func_004706F0(Moby *);
extern void func_00473A88(Moby *, s32, s32);
extern f32 func_00473FE8(vu0_q, s32, s32, f32, f32);
extern void func_00496CB0(s32, s32);
extern void func_004E2038(s32, s32, Moby *, s32);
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

/* Handles a message about a flag: the place it starts from, and that a player has taken it, brought it in or saved it,
 * or lost it. Moves the flag, counts the points, and lets the announcer say it. */
void func_L41_00417BB8(Moby *moby, Message *msg) {
    PVars *p = moby->pvars;
    s32 line = -1;
    s32 sound = -1;
    s32 vf15;

    if (is_own(msg)) {
        if (msg->kind == 0) {
            Vec pos, angles;
            s32 cuboid, slot;
            f32 height, y;

            func_0053CB20(msg, &pos, 0xC);
            func_0053CB20(msg, &angles, 0xC);
            func_0053CB20(msg, &cuboid, 4);
            func_0053CB20(msg, &slot, 4);
            y = pos.f[1];
            moby->pos = join(vu0_pair_mixed(pos.f[0], y), vu0_z_and_zero(pos.f[2]));
            height = func_00473FE8(moby->pos, 0, 0, 0.5f, 32.0f);
            moby->pos = vu0_set_z(moby->pos, vu0_float_x(height));
            p->vel = vu0_set_xyz(p->vel, join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0x3F800000, 0)));
            p->cuboid = cuboid;
            func_004706F0(moby);
            if (D_0036D600.ids != NULL) {
                s32 number = -1;
                s32 n = 0;
                Moby *m;

                for (m = D_00222794; m != D_002227B0; m++, n++) {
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
        switch ((u32)msg->kind) {
        case 0: {
            s32 who;
            Player *player;
            vu0_q unused[2]; /* never used: the frame has these 32 bytes in front of the two slots of the square root */

            func_0053CB20(msg, &who, 4);
            func_00473A88(moby, 2, -1);
            p->last = p->carrier;
            p->carrier = who;
            player = D_00344C38[who];
            if (player != NULL) {
                player->f2666 = 1;
                player->carried = moby;
                if (length_of(vu0_sub_xyz(moby->pos, p->home.q)) < 4.0f) {
                    Hook *hook = func_0046D428(0x266E, 0, 0x18);

                    if (hook != NULL && hook->f10 != NULL) hook->f14(p->team);
                }
                if (player->active) {
                    func_0045D950(0x2F76, 0x657, 2);
                    if (D_00171D38[5] && (func_L00_0061E6C0(player->ops->f4C(player)) & 0x20)) {
                        if ((D_00171D38 + player->index)[0xA8] == 0) {
                            if (D_001F1400[2038].count == 0) {
                                s32 pad = player->ops->f4C(player);

                                func_L00_0061E420(pad, func_0045E038(0x3484), 0xB4);
                                stat_count(&D_001F1400[2038]);
                            }
                        } else if (D_001F1400[2036].count == 0) {
                            s32 pad = player->ops->f4C(player);

                            func_L00_0061E420(pad, func_0045E038(0x346E), 0xB4);
                            stat_count(&D_001F1400[2036]);
                        }
                    }
                }
            }
            if (p->team == 0) line = 0x2F79;
            else if (p->team == 1) line = 0x2F7A;
            else if (p->team == 2) line = 0x2F7B;
            else if (p->team == 3) line = 0x2F7C;
            sound = 0;
            break;
        }
        case 1: {
            u8 brought, who;

            func_0053CB20(msg, &brought, 1);
            func_0053CB20(msg, &who, 1);
            moby->pos = join(vu0_load_pair(p->home.f[0], p->home.f[1]), vu0_load_pair(p->home.f[2], D_00221430));
            moby->rot.q = p->angles;
            p->vel = vu0_set_xyz(p->vel, join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0x3F800000, 0)));
            if (p->carrier >= 0 && D_00344C38[p->carrier] != NULL) func_00522BF8(D_00344C38[p->carrier], 1);
            p->last = p->carrier = -1;
            if (brought) {
                s32 team = 10;

                sound = 3;
                if (who != 0xFF) {
                    D_0036D600.taken[who]++;
                    if (D_00344C38[who] != NULL) team = D_00344C38[who]->team;
                }
                if (team != 10) {
                    D_0036D600.points[team]++;
                    CAP_POINTS(team);
                    if (D_0036D600.count >= 3 && p->count >= 3 && D_0036D600.points[p->team] != 0) {
                        D_0036D600.points[p->team]--;
                        CAP_POINTS(p->team);
                    }
                }
                if (team == 0) line = 0x13D6;
                else if (team == 1) line = 0x13D5;
                else if (team == 2) line = 0x2F7D;
                else if (team == 3) line = 0x2F7E;
                if (team != 10) {
                    Hook *hook = func_0046D428(0x266E, 0, 0x18);

                    if (hook != NULL && hook->f10 != NULL) hook->f10(team);
                }
            } else {
                if (who != 0xFF) {
                    sound = 2;
                    D_0036D600.saved[who]++;
                }
                if (p->team == 0) line = 0x1415;
                else if (p->team == 1) line = 0x1416;
                else if (p->team == 2) line = 0x2F81;
                else if (p->team == 3) line = 0x2F82;
            }
            {
                Vec angles;

                angles.q = p->angles;
                angles.f[1] += -1.5707964f;
                SET_BASIS(moby, vf15, angles.f);
            }
            moby->flags &= ~0x41;
            p->time = D_00172378[0];
            func_00473A88(moby, 1, -1);
            break;
        }
        case 2: {
            vu0_q place;
            s32 lay = 1;

            func_0053CB20(msg, &place, 0x10);
            sound = 1;
            func_00473A88(moby, 1, -1);
            moby->pos = place;
            p->vel = vu0_set_xyz(p->vel, join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0x3F800000, 0)));
            if (p->carrier >= 0) {
                Player *player = D_00344C38[p->carrier];

                if (player != NULL) {
                    func_00522BF8(player, 1);
                    lay = 0;
                    moby->rot.f[2] = player->heading + 1.5707964f;
                    p->vel = vu0_resize_copy(player->dir, -1.0f);
                }
            }
            if (p->team == 0) line = 0x1414;
            else if (p->team == 1) line = 0x1413;
            else if (p->team == 2) line = 0x2F7F;
            else if (p->team == 3) line = 0x2F80;
            if (lay) {
                Vec angles;

                angles.q = p->angles;
                angles.f[1] += -1.5707964f;
                SET_BASIS(moby, vf15, angles.f);
            }
            p->time = D_00172378[0];
            p->last = p->carrier;
            p->carrier = -1;
            moby->flags &= ~0x41;
            break;
        }
        case 3: {
            Vec pos;
            f32 y;

            func_0053CB20(msg, &pos, 0xC);
            y = pos.f[1];
            moby->pos = join(vu0_pair_mixed(pos.f[0], y), vu0_z_and_zero(pos.f[2]));
            p->home.q = pos.q;
            p->vel = vu0_set_xyz(p->vel, join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0x3F800000, 0)));
            p->away = 1;
            break;
        }
        }
    }
    if (sound >= 0) func_004E2038(sound, 0x110, moby, 0x1C2F);
    if (line >= 0) {
        Player *player = D_00347AA0;
        s32 i;

        for (i = 0; i < *D_0021DDA4; i++, player = &D_00347AA0[i]) {
            func_00496CB0(player->f2FEA, line);
        }
    }
}
