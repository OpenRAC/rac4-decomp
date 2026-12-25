/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Player Player;

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

typedef struct {
    u8 pad00[0x4C];
    s32 (*f4C)(Player *);
} PlayerOps;

struct Player {
    u8 pad0000[0x14];
    PlayerOps *ops;
    u8 pad0018[0xB8 - 0x18];
    f32 yaw;
    u8 pad00BC[0x270 - 0xBC];
    vu0_q dir;
    u8 pad0280[0x2666 - 0x280];
    u8 f2666;
    u8 pad2667[0x266D - 0x2667];
    u8 active;
    u8 pad266E[0x2EE8 - 0x266E];
    void *carried;
    u8 pad2EEC[0x2F10 - 0x2EEC];
    s32 index;
    s32 team;
    u8 pad2F18[0x2FEA - 0x2F18];
    u8 slot;
    u8 pad2FEB[0x31F0 - 0x2FEB];
};

typedef struct {
    f32 pos[3];
    u8 pad0C[4];
    s16 carrier;
    s16 last;
    s16 team;
    u8 f16;
    u8 pad17;
    s32 cuboid;
    s32 time;
    vu0_q angles;
    vu0_q vel;
    s32 count;
} PVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x34 - 0x21];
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
    u32 kind;
    s32 f4;
    s32 sender;
} Message;

typedef struct {
    s32 id[4][2];
} TeamIds;

typedef struct {
    u8 pad000[0x70];
    s32 count;
    u8 pad074[0x4B8 - 0x74];
    u8 returns[10];
    u8 drops[10];
    u8 pad4CC[0x64C - 0x4CC];
    u8 points[0x10];
    TeamIds *ids;
} Score;

typedef struct {
    u8 pad00[0x1A];
    u8 limit;
} Options;

typedef struct {
    u8 pad00[0x10];
    void (*f10)(s32);
    void (*f14)(s32);
} Hook;

typedef struct {
    u8 pad00[5];
    u8 f05;
    u8 pad06[0xA8 - 6];
    u8 fA8[8];
} Settings;

typedef struct {
    u16 count;
    u16 pad02;
    u32 f04;
    u32 f08;
} Help;

extern s32 *D_002207C0;
extern Moby *D_00222894;
extern Moby *D_002228B0;
extern Score D_0036D600;
extern Player *D_00344C38[10];
extern Player D_00347AA0[];
extern Options *match_rules;
extern Settings D_00171DB8;
extern Help message_records[];
extern s32 D_001723F8[];
extern s32 *hero_count_ptr;

extern void func_0053DED0(void *, void *, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern void moby_update_bounds(void *);
extern void func_00474368(void *, s32, s32);
extern Hook *func_0046DD08(s32, s32, s32);
extern s32 func_0045E168(s32, s32, s32);
extern s32 func_L00_006217F8(s32);
extern s32 func_0045E850(s32);
extern void func_L00_00621558(s32, s32, s32);
extern void func_00523DF0(Player *, s32);
extern void func_004E2F98(s32, s32, void *, s32);
extern void func_00497908(s32, s32);

/* A vector from its three lanes. */
static __inline__ vu0_q make_vec(f32 x, f32 y, f32 z) {
    vu0_q zw = vu0_z_and_zero(z);

    return vu0_join(vu0_quad_floats(x, y), zw);
}

/* A vector from three floats in memory. */
static __inline__ vu0_q read_vec(f32 *v) {
    f32 y = v[1];
    vu0_q xy = vu0_pair_mixed(v[0], y);

    return vu0_join(xy, vu0_z_and_zero(v[2]));
}

static __inline__ u8 has_help(Settings *settings) {
    return settings->f05;
}

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Builds the moby's basis from the sines and cosines of roll, pitch and yaw. */
static __inline__ void set_axes(Moby *moby, vu0_q q0, vu0_q q1, vu0_q q2, f32 *r) {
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

#define SET_BASIS(moby, vf15, angles, r)                     \
    {                                                        \
        f32 *angle_ = angles;                                \
        vu0_q q0 = vu0_call_c60(angle_[0], vf15);            \
        vu0_q q1 = vu0_call_c60(angle_[1], vf15);            \
        vu0_q q2 = vu0_call_c60(angle_[2], vf15);            \
        set_axes(moby, q0, q1, q2, r);                       \
    }

static __inline__ f32 distance(vu0_q a, vu0_q b, vu0_q *saved) {
    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones()), saved));
}

typedef struct {
    u8 f;
} Flag;

/* Whether a message comes from this machine. */
static __inline__ Flag is_own(Message *msg) {
    Flag own;

    own.f = 0;
    if (msg != 0) {
        own.f = msg->sender == *D_002207C0;
    }
    return own;
}

/* The place of a moby in the list, -1 if it is not there. */
static __inline__ s32 moby_index(Moby *moby) {
    Moby *other;
    s32 index = -1;
    s32 i;

    for (i = 0, other = D_00222894; other != D_002228B0; other++, i++) {
        if (other == moby) {
            index = i;
            break;
        }
    }
    return index;
}

#define UP vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F800000, 0))

/* Handles a flag event: the initial placement, a player taking it, bringing it in or returning
   it, dropping it, or a new home position. Moves the flag, counts the points and lets the
   announcer say it. */
void flag_handle_event(Moby *moby, Message *event) {
    s32 text = -1;
    s32 sound = -1;
    PVars *p = moby->pvars;
    Vec a;
    Vec b;
    vu0_q saved[2];
    u8 scored;
    u8 by;
    s32 cuboid;
    s32 slot;
    s32 who;
    vu0_q place;
    s32 vf15;
    s32 i;

    Flag mine = is_own(event);

    if (mine.f) {
        if ((event->kind & 0xF) == 0) {
            f32 z;

            func_0053DED0(event, &a, 0xC);
            func_0053DED0(event, &b, 0xC);
            func_0053DED0(event, &cuboid, 4);
            func_0053DED0(event, &slot, 4);
            moby->pos = read_vec(a.f);
            z = collision_ground_height(moby->pos, 0, 0, 0.5f, 32.0f);
            moby->pos = vu0_set_z(moby->pos, vu0_float_x(z));
            p->vel = vu0_set_xyz(p->vel, UP);
            p->cuboid = cuboid;
            moby_update_bounds(moby);
            if (D_0036D600.ids != 0) {
                s32 index = moby_index(moby);

                if (D_0036D600.ids->id[0][slot] == -1 && moby->classId == 0x1C31) {
                    D_0036D600.ids->id[0][slot] = index;
                } else if (D_0036D600.ids->id[1][slot] == -1 && moby->classId == 0x1C2F) {
                    D_0036D600.ids->id[1][slot] = index;
                } else if (D_0036D600.ids->id[2][slot] == -1 && moby->classId == 0x26BC) {
                    D_0036D600.ids->id[2][slot] = index;
                } else if (D_0036D600.ids->id[3][slot] == -1 && moby->classId == 0x26BD) {
                    D_0036D600.ids->id[3][slot] = index;
                }
            }
        }
    } else {
        switch (event->kind & 0xF) {
        case 0: {
            Player *player;

            func_0053DED0(event, &who, 4);
            func_00474368(moby, 2, -1);
            p->last = p->carrier;
            p->carrier = who;
            player = D_00344C38[who];
            if (player != 0) {
                player->f2666 = 1;
                player->carried = moby;
                if (distance(moby->pos, *(vu0_q *)p->pos, saved) < 4.0f) {
                    Hook *hook = func_0046DD08(0x266E, 0, 0x18);

                    if (hook != 0 && hook->f10 != 0) {
                        hook->f14(p->team);
                    }
                }
                if (player->active != 0) {
                    func_0045E168(0x2F76, 0x657, 2);
                    if (has_help(&D_00171DB8) && (func_L00_006217F8(player->ops->f4C(player)) & 0x20)) {
                        if (D_00171DB8.fA8[player->index] == 0) {
                            if (message_records[2038].count == 0) {
                                func_L00_00621558(player->ops->f4C(player), func_0045E850(0x3484), 0x96);
                                if (message_records[2038].count <= 0xFFFE) {
                                    message_records[2038].count++;
                                }
                            }
                        } else if (message_records[2036].count == 0) {
                            func_L00_00621558(player->ops->f4C(player), func_0045E850(0x346E), 0x96);
                            if (message_records[2036].count <= 0xFFFE) {
                                message_records[2036].count++;
                            }
                        }
                    }
                }
            }
            if (p->team == 0) {
                text = 0x2F79;
            } else if (p->team == 1) {
                text = 0x2F7A;
            } else if (p->team == 2) {
                text = 0x2F7B;
            } else if (p->team == 3) {
                text = 0x2F7C;
            }
            sound = 0;
            break;
        }
        case 1:
            func_0053DED0(event, &scored, 1);
            func_0053DED0(event, &by, 1);
            moby->pos = join(vu0_load_pair(p->pos[0], p->pos[1]), vu0_load_pair(p->pos[2], 0.0f));
            moby->rot.q = p->angles;
            p->vel = vu0_set_xyz(p->vel, UP);
            if (p->carrier >= 0) {
                Player *player = D_00344C38[p->carrier];

                if (player != 0) {
                    func_00523DF0(player, 1);
                }
            }
            p->last = p->carrier = -1;
            if (scored != 0) {
                s32 team = 10;

                sound = 3;
                if (by != 0xFF) {
                    D_0036D600.returns[by]++;
                    if (D_00344C38[by] != 0) {
                        team = D_00344C38[by]->team;
                    }
                }
                if (team != 10) {
                    D_0036D600.points[team]++;
                    if (match_rules->limit != 0) {
                        D_0036D600.points[team] =
                            D_0036D600.points[team] > match_rules->limit ? match_rules->limit : D_0036D600.points[team];
                    }
                    if (D_0036D600.count >= 3 && p->count >= 3 && D_0036D600.points[p->team] != 0) {
                        D_0036D600.points[p->team]--;
                        if (match_rules->limit != 0) {
                            D_0036D600.points[p->team] = D_0036D600.points[p->team] > match_rules->limit
                                                             ? match_rules->limit
                                                             : D_0036D600.points[p->team];
                        }
                    }
                }
                if (team == 0) {
                    text = 0x13D6;
                } else if (team == 1) {
                    text = 0x13D5;
                } else if (team == 2) {
                    text = 0x2F7D;
                } else if (team == 3) {
                    text = 0x2F7E;
                }
                if (team != 10) {
                    Hook *hook = func_0046DD08(0x266E, 0, 0x18);

                    if (hook != 0 && hook->f10 != 0) {
                        hook->f10(team);
                    }
                }
            } else {
                if (by != 0xFF) {
                    sound = 2;
                    D_0036D600.drops[by]++;
                }
                if (p->team == 0) {
                    text = 0x1415;
                } else if (p->team == 1) {
                    text = 0x1416;
                } else if (p->team == 2) {
                    text = 0x2F81;
                } else if (p->team == 3) {
                    text = 0x2F82;
                }
            }
            a.q = p->angles;
            a.f[1] += -1.5707964f;
            SET_BASIS(moby, vf15, a.f, b.f);
            moby->flags &= 0xFFBE;
            p->time = D_001723F8[0];
            func_00474368(moby, 1, -1);
            break;
        case 2: {
            s32 turn = 1;

            func_0053DED0(event, &place, 0x10);
            sound = 1;
            func_00474368(moby, 1, -1);
            moby->pos = place;
            p->vel = vu0_set_xyz(p->vel, UP);
            if (p->carrier >= 0) {
                Player *player = D_00344C38[p->carrier];

                if (player != 0) {
                    func_00523DF0(player, 1);
                    turn = 0;
                    moby->rot.f[2] = player->yaw + 1.5707964f;
                    p->vel = vu0_resize_copy_in(player->dir, -1.0f, &a.q);
                }
            }
            if (p->team == 0) {
                text = 0x1414;
            } else if (p->team == 1) {
                text = 0x1413;
            } else if (p->team == 2) {
                text = 0x2F7F;
            } else if (p->team == 3) {
                text = 0x2F80;
            }
            if (turn) {
                a.q = p->angles;
                a.f[1] += -1.5707964f;
                SET_BASIS(moby, vf15, a.f, b.f);
            }
            p->time = D_001723F8[0];
            p->last = p->carrier;
            p->carrier = -1;
            moby->flags &= 0xFFBE;
            break;
        }
        case 3:
            func_0053DED0(event, &a, 0xC);
            moby->pos = read_vec(a.f);
            *(vu0_q *)p->pos = a.q;
            p->vel = vu0_set_xyz(p->vel, UP);
            p->f16 = 1;
            break;
        }
    }
    if (sound >= 0) {
        func_004E2F98(sound, 0x110, moby, 0x1C2F);
    }
    if (text >= 0) {
        Player *other = D_00347AA0;

        for (i = 0; i < *hero_count_ptr; other = &D_00347AA0[++i]) {
            func_00497908(other->slot, text);
        }
    }
}
