/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"


typedef struct {
    u8 pad0[0x12];
    s16 count;
    u8 pad14[0x20 - 0x14];
    s32 *list;
    u8 pad24[0x30 - 0x24];
} Group;

typedef struct {
    u8 pad0[0x20];
    Group groups[1];
} Paths;

typedef struct {
    u8 pad0[0x30];
    vu0_q pos;
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    u8 pad0[0x20];
    s32 home[4];
} TeamIds;

typedef struct {
    u8 pad0[0x65C];
    TeamIds *ids;
} Score;

typedef struct {
    u8 pad0[0x38];
    s8 f38;
    s8 f39;
} Options;

typedef struct {
    u8 pad0[0x27B];
    u8 f27B;
} Camera;

typedef struct {
    u8 pad0[0xBC];
    s16 classId;
} Ground;

typedef struct Player {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0x2EC - 0xB0];
    Ground *ground;
    u8 pad2F0[0x3F0 - 0x2F0];
    s32 f3F0;
    u8 pad3F4[0x25CC - 0x3F4];
    s32 state;
    u8 pad25D0[0x2E20 - 0x25D0];
    f32 health;
    u8 pad2E24[0x2EE8 - 0x2E24];
    void *carried;
    u8 pad2EEC[0x2EF4 - 0x2EEC];
    s32 f2EF4;
    u8 pad2EF8[4];
    Camera *camera;
    u8 pad2F00[0x2F10 - 0x2F00];
    u8 index;
    u8 pad2F11[3];
    s32 team;
} Player;

typedef struct {
    f32 pos[3];
    u8 padC[0x12 - 0xC];
    s16 carrier;
    s16 team;
    u8 away;
    u8 pad17[5];
    s32 time;
} PVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xAC - 0x21];
    PVars *pvars;
    u8 padB0[0xBC - 0xB0];
    s16 classId;
} Moby;

extern Score D_0036D600;
extern Options *D_0021DFF0;
extern Paths *D_00222698;
extern Cuboid *D_00222820;
typedef struct {
    u8 pad0[0x218];
    s32 time;
} Clock;

extern Clock D_00172160;
extern s32 D_00172378[];
extern Player *D_00344C38[10];
extern f32 D_00221434[];
extern s32 func_00472560(s32);
extern s32 func_0053F550(void *);
extern s32 func_L41_00417B40(Moby *);
extern void func_L41_00417B68(Moby *, f32 *);
extern s32 func_L41_004177C8(Moby *);
extern s32 func_L41_00417758(Moby *);
extern s32 func_L41_00417410(Moby *);
extern s32 func_L41_00417528(Moby *);
extern void func_L41_004177F0(Moby *, s32, u8);
extern void func_L41_00417780(Moby *, s32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* The squared distance between two points, x, y and z lanes. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum;

    sum = vu0_sum_slot_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones(), &saved[0]);
    saved[0] = sum;
    return vu0_read_x(sum);
}

typedef struct {
    u8 f;
} Flag;

static __inline__ s32 is_alive(Player *pl) {
    Flag r;
    r.f = 0;
    if (pl->camera != 0 && pl->camera->f27B != 0)
        r.f = pl->state == 0x31;
    return r.f;
}

static __inline__ s32 below(f32 a, f32 b) {
    s32 r = a < b;
    return (u8)r;
}

/* Whether the player is dead or in a state in which he cannot act. */
#define IS_OUT(pl)                                                                                \
    ((pl)->health <= 0.0f || (pl)->state == 0x39 || (pl)->state == 0x68 || (pl)->state == 0x6A    \
     || (pl)->state == 0x76 || (pl)->state == 0x7A || (pl)->state == 0x7B || (pl)->state == 0x7E  \
     || (pl)->state == 0x7F || (pl)->state == 0x94 || (pl)->state == 0x99 || func_0053F550(pl))

/* Updates a flag left out in the level: sends it home after a while and lets the players near it take it. */
s32 func_L41_00418858(Moby *moby, s32 skip) {
    PVars *p = moby->pvars;

    if (skip == 0 && moby->state == 1) {
        if (D_0021DFF0->f38 != 0 && p->away == 0) {
            s32 id = -1;

            if (moby->classId == 0x1C2F)
                id = D_0036D600.ids->home[1];
            else if (moby->classId == 0x1C31)
                id = D_0036D600.ids->home[0];
            else if (moby->classId == 0x26BC)
                id = D_0036D600.ids->home[2];
            else if (moby->classId == 0x26BD)
                id = D_0036D600.ids->home[3];
            if (id != -1) {
                Group *group = &D_00222698->groups[id];

                if (group != 0 && group->count > 0) {
                    Cuboid *spot = &D_00222820[group->list[func_00472560(group->count)]];

                    if (!func_L41_00417B40(moby)) {
                        vu0_q pos = spot->pos;
                        f32 point[3];

                        point[0] = vec_x(pos);
                        point[1] = vec_y(pos);
                        point[2] = vec_z(pos);
                        func_L41_00417B68(moby, point);
                        p->away = 1;
                    }
                }
            }
        }
        if (!func_L41_004177C8(moby) && !func_L41_00417758(moby)) {
            s32 may = 1;

            if (D_00172378[0] > p->time + 40000 && !func_L41_00417410(moby)) {
                func_L41_004177F0(moby, 0, 0xFF);
                may = 0;
            }
            if (!func_L41_00417528(moby)) {
                func_L41_004177F0(moby, 0, 0xFF);
                may = 0;
            }
            if (may) {
                Clock *game = &D_00172160;
                s32 i;

                for (i = 0; i < 10; i++) {
                    Player *pl = D_00344C38[i];

                    if (p->time + 3000 >= game->time && i == p->carrier)
                        continue;
                    if (pl == 0)
                        continue;
                    if (IS_OUT(pl))
                        continue;
                    if (pl->state == 0x99)
                        continue;
                    if (pl->f3F0 < 0xB5)
                        continue;
                    if (pl->f2EF4 != 0)
                        continue;
                    if (is_alive(pl))
                        continue;
                    if (pl->ground != 0 && pl->ground->classId == 0x10C3)
                        continue;
                    if (below(distance2(moby->pos, pl->pos), 4.0f)) {
                        if (pl->team != p->team && pl->carried == 0) {
                            func_L41_00417780(moby, i);
                            pl->carried = moby;
                            return 0;
                        }
                        if (D_0021DFF0->f39 != 0 && pl->team == p->team) {
                            if (0.1f < distance2(moby->pos, join(vu0_load_pair(p->pos[0], p->pos[1]),
                                                                 vu0_load_pair(p->pos[2], D_00221434)))) {
                                func_L41_004177F0(moby, 0, pl->index);
                                return 0;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}
