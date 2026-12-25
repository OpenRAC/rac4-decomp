/* cflags: -mvu0-use-vf0-vf5 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;        /* position */
    u8 f20;           /* state */
    u8 pad21[0x34 - 0x21];
    u16 f34;
    u8 pad36[0x40 - 0x36];
    s32 f40;
    u8 pad44[0x67 - 0x44];
    u8 f67;
    u8 f68;
    u8 pad69;
    u16 f6A;
    u8 pad6C[0xAC - 0x6C];
    u8 *fAC;          /* vars */
    u8 padB0[0xB8 - 0xB0];
    u8 *fB8;
    s16 fBC;
    u8 padBE[0xC0 - 0xBE];
    vu0_q fC0[3];     /* matrix rows */
} Obj;

typedef struct {
    vu0_q f0;         /* extra position */
    vu0_q f10;        /* velocity */
    u8 pad20[0x30 - 0x20];
    f32 f30[3];
    u8 f3C;
    u8 f3D;
    u8 f3E;
    u8 f3F;
    Obj *target;
    u8 pad44[4];
    f32 speed;
    u8 pad4C[8];
    s16 life_timer;
    u8 f56;
    u8 f57;
    u8 pad58[4];
    s32 f5C;          /* trail slot */
    vu0_q f60;
    vu0_q f70;
    vu0_q f80;
    u8 *f90;
    s32 f94;
    u8 *owner_hero;          /* owner player */
    u8 pad9C[8];
    s32 slot;
    u64 fA8;
} Vars;

/* a byte of the vars block */
#define VAR_U8(v, off) (*(u8 *)((u8 *)(v) + (off)))

typedef struct {
    vu0_q q;
} Vec;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad3;
} Message;

typedef struct {
    vu0_q dir;        /* 0xB0 */
    Obj *moby;        /* 0xC0 */
    s32 flags;        /* 0xC4 */
    u8 b8;
    u8 b9;
    u16 cls;
    f32 damage;       /* 0xCC */
    s32 d0;
    s32 d4;
    s32 d8;
} Event;

typedef struct {
    u8 pad0[0x18];
    Obj *f18;
    s32 f1C;
    f32 f20[4];
    u8 pad30[0x10];
    f32 f40[4];
} Track;

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 pad_C[4];
    u64 f10;
    u8 pad18[0x258 - 0x18];
    s32 f258;
    u8 pad25C[0x7F8 - 0x25C];
    u8 f7F8;
} Net;

typedef struct {
    vu0_q row[4];
} Trail;

typedef struct {
    u8 pad0[0x2FB0];
    f32 f2FB0;
} Player;

typedef struct {
    u8 pad0[0x2F];
    u8 f2F;
} Item;

extern u32 game_frame_count;
extern f32 damage_bonus_per_mod;
extern s32 D_0021E824;
extern s32 draw_callbacks;
extern s32 draw_camera[2];
extern s32 D_00222B50;
extern Trail D_0039C540[];
extern u8 *hero_pointers[];
extern Track trace_result;
extern Net online_session_state;
extern s32 D_00212100[];
extern void func_L01_00479660(void);
extern void func_L01_004795E8(void);

extern s32 rand_int(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern vu0_q func_0047ACC0(vu0_q, s32);
extern s32 timer_tick_short(void *);
extern s32 func_00453568(void *);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);
extern void func_L01_00479278(void *, vu0_q, vu0_q, f32, f32, f32);
extern void func_L01_004796B8(void *, vu0_q *, vu0_q *, f32);
extern void func_004EA8D0(s32, vu0_q *, s32, s32);
extern void func_004EA8B0(s32);
extern void func_L01_00479590(void *, vu0_q *);
extern s32 func_0047BDC0(vu0_q, f32, f32 *);
extern void func_L01_00479938(void *);
extern void callback_list_append(void *, void (*)(void), void *);
extern void func_L01_00478AC0(void *);
extern void moby_delete(void *);
extern void func_L01_00558F50(void *, vu0_q, void *);
extern s32 func_L01_0055A550(void *, void *, f32);
extern f32 func_L01_0063AEE8(void *, s32, f32, f32, f32);
extern f32 func_00548478(s32, s32, s32, s32);
extern Item *weapon_def_get(s32, s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern s32 func_0054A7E0(s32, s32);
extern void func_004EE000(s32);
extern void func_004EE150(void);
extern Obj *coll_test_line(vu0_q *, vu0_q *, s32, Obj *, s32);
extern s32 sound_play_moby(s32, s32, void *);
extern void collision_ground_height(vu0_q, s32, s32, f32, f32);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                          s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_L01_00479570(void *, vu0_q *, s32, s32);

/* v with w set to 1. */
static __inline__ vu0_q set_one_w(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/* The xyz dot product of a and b. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q weight, sum;
    f32 x;
    weight = vu0_ones();
    sum = vu0_sum_slot_xyz(vu0_mul(a, b), weight, &saved[0]);
    x = vu0_read_x(sum);
    saved[0] = sum;
    return x;
}

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q weight = vu0_ones();
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(v, v), weight, &saved[0]);

    return vu0_read_x(vu0_sqrt(sum, saved));
}


/* x and y of one vector, z and w of another. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Stores x, y and z as three floats. */
static __inline__ void store3(f32 *v, vu0_q q) {
    v[0] = vec_x(q);
    v[1] = vec_y(q);
    v[2] = vec_z(q);
}

/* Whether p lies outside the world. */
static __inline__ s32 isOutside(vu0_q p) {
    s32 r = 0;
    if (vec_x(p) < 2.0f || vec_x(p) > 1021.0f || vec_y(p) < 2.0f || vec_y(p) > 1021.0f ||
        vec_z(p) < 2.0f || vec_z(p) > 1021.0f) {
        r = 1;
    }
    return (u8)r;
}

/* The object number that belongs to a player slot, -1 for none. */
static __inline__ s32 ownerOf(s32 index) {
    if (index >= 0 && hero_pointers[index] != 0) {
        index = *(s32 *)(hero_pointers[index] + 0x2F14);
    } else {
        index = -1;
    }
    return index;
}

/* Whether m is a live object of one of two classes. */
static __inline__ s32 isPod(Obj *m) {
    s32 r = 0;
    if (m != 0 && m->f20 != 0xFE && m->f20 != 0xFD && (m->fBC == 0x186D || m->fBC == 0x10A9)) {
        r = 1;
    }
    return (u8)r;
}

/* Whether m is in the given state. */
static __inline__ s32 inState(Obj *m, s32 state) {
    return m->f20 == state;
}

/* Tests the line from one point to another and wakes a pod that it hits. */
static __inline__ Obj *trace(vu0_q *from, vu0_q *to, s32 mode, Obj *ignore, s32 index) {
    Obj *hit;
    func_004EE000(ownerOf(index));
    hit = coll_test_line(from, to, mode, ignore, 0);
    if (hit != 0) {
        if (isPod(trace_result.f18) && inState(trace_result.f18, 3)) {
            moby_set_state(trace_result.f18, 4, -1);
        }
    }
    func_004EE150();
    return hit;
}

/* Writes the part of v along the axis to *along and returns the length of v. */
static __inline__ f32 reach(vu0_q axis, vu0_q v, f32 *along) {
    vu0_q saved[3];
    vu0_q weight, part, sum, root;

    weight = vu0_ones();
    part = vu0_sum_slot_xyz(vu0_mul(axis, v), weight, &saved[0]);
    *along = vu0_read_x(part);
    sum = vu0_sum_slot_xyz(vu0_square(v), weight, &saved[1]);
    __asm__("vsqrt Q, %0x" : : "j"(sum));
    saved[0] = part;
    saved[1] = sum;
    __asm__("vwaitq" : : );
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root));
    saved[2] = root;
    return vu0_read_x(root);
}

/* Writes v times k to *out. */
static __inline__ void scale(vu0_q *out, const vu0_q *v, vu0_q k) {
    *out = vu0_scale_xyz(*v, k);
}

/* Writes the sum of two vectors to *out. */
static __inline__ void add(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}

/* Finds the ground below a point; returns whether there is any. */
static __inline__ s32 find_ground(vu0_q p, f32 *floor) {
    s32 r = func_0047BDC0(p, 96.0f, floor);

    if (r == -1) {
        r = 0;
    } else {
        r = 1;
    }
    return r;
}

/* Updates the homing rocket: steers it at its target, moves it, tests what it hits and explodes. */
void homing_rocket_flight_update(Obj *rocket) {
    vu0_q pos;
    Vec off;
    vu0_q side;
    vu0_q trail;
    vu0_q floor;
    vu0_q start;
    vu0_q normal;
    vu0_q away;
    vu0_q surface;
    vu0_q facing;
    vu0_q up;
    vu0_q move;
    Vars *vars;
    vu0_q step;
    Obj *target;
    u8 *player;
    s32 homing;
    f32 turn;
    f32 offLen;
    f32 turnRate;
    f32 turnMax;
    f32 dist;
    f32 range;
    f32 len;
    Obj *hit;
    Obj *ignore;
    s32 mode;
    s32 id;

    vars = (Vars *)rocket->fAC;
    target = vars->target;
    player = vars->owner_hero;
    if (rocket->f20 == 0) {
        vars->f3C = 0;
        vars->f3D = 0;
        vars->f3F = rand_int(0, 0xA);
        moby_set_state(rocket, 1, -1);
    }
    start = rocket->f10;
    homing = 1;
    up = func_0047ACC0(rocket->f10, 1);
    scale(&step, &vars->f10, vu0_load_x(vars->speed));
    add(&vars->f0, &vars->f0, &step);
    pos = vars->f0;
    if (timer_tick_short(&vars->life_timer) != 0 && rocket->f20 < 2) {
        moby_set_state(rocket, 2, -1);
    }
    if (vars->slot != -1) {
        if (!(vars->fA8 & 0xFF00FF0000000000ULL)) {
            if (VAR_U8(vars, 0xAC) != 2 && VAR_U8(vars, 0xAC) != 4) {
                homing = 0;
            }
        }
    }
    turn = 2.0f;
    turnRate = 0.0366519131f;
    turnMax = 40.0f;
    if (((game_frame_count & 3) || (vars->fA8 & 0xFFFF00000000ULL) == 0x200000000ULL) && vars->life_timer < 0x129 && vars->f56) {
        vu0_q b;
        vu0_q c;
        f32 *v = vars->f30;

        off.q = vu0_sub_xyz(pos, join(vu0_load_pair(v[0], v[1]), vu0_load_pair(v[2], 0)));
        b = vu0_add_xyz(vu0_add_xyz(pos, off.q), vars->f80);
        if (vars->slot != -1 && VAR_U8(vars, 0xAD) == 0) {
            switch (VAR_U8(vars, 0xAC)) {
            case 2:
                turn = -7.0f;
                turnRate = 6.28318530718f;
                turnMax = 360.0f;
                homing = 1;
                break;
            case 3:
                turn = 7.0f;
                break;
            case 4:
                homing = 1;
                turn = 7.0f;
                break;
            }
        }
        c = vu0_sub_xyz(b, rocket->f10);
        range = reach(vars->f60, vu0_from_quad(c), &dist);
        len = length(vu0_sub_xyz(pos, rocket->f10));
        offLen = length(off.q);
        if (turn < dist && range != 0.0f && offLen != 0.0f) {
            func_L01_00479278(rocket, c, up, dist, turnMax, turnRate);
        } else if (dist < 0.0f) {
            VAR_U8(vars, 0xAE) = 1;
            if (vars->slot != 0 && VAR_U8(vars, 0xAD) && VAR_U8(vars, 0xAC) == 0) {
                Message m;
                m.f2 = VAR_U8(vars, 0xA8);
                m.f0 = VAR_U8(vars, 0xA4);
                m.f1 = 3;
                if (online_session_state.f258 == 0) {
                    dme_send_app(online_session_state.f7F8, online_session_state.f8, -1, D_00212100[0], 3, &m);
                }
                VAR_U8(vars, 0xAC) = 3;
            }
        }
        func_L01_004796B8(rocket, &pos, &off.q, len);
    } else {
        vu0_q *m;
        vu0_q front;

        func_004EA8D0((s32)vars->f90, &vars->f60, 0, 0);
        front = vars->f60;
        m = rocket->fC0;
        side = vu0_cross_xyz(front, up, front);
        vu0_normalize(&side);
        m[0] = front;
        m[1] = side;
        m[2] = vu0_cross_xyz(side, front, side);
    }
    store3(vars->f30, pos);
    ((s32 *)rocket->fC0)[3] = 0;
    ((s32 *)rocket->fC0)[7] = 0;
    ((s32 *)rocket->fC0)[11] = 0;
    func_L01_00479590(rocket, &trail);
    {
        Trail *tr = &D_0039C540[vars->f5C];
        s32 i;
        for (i = 3; i > 0; i--) {
            tr->row[i] = tr->row[i - 1];
        }
        tr->row[0] = trail;
    }
    {
        find_ground(set_one_w(rocket->f10), (f32 *)&floor);
    }
    vars->f57++;

    switch (rocket->f20) {
    case 1: {
        Event ev;

        move = rocket->fC0[0];
        move = vu0_scale_xyz(move, vu0_load_x(vars->speed));
        rocket->f10 = vu0_add_xyz(rocket->f10, move);
        if (func_00453568(&vars->f3F) != 0) {
            func_L01_00479938(rocket);
            callback_list_append(&draw_callbacks, func_L01_00479660, rocket);
        } else {
            callback_list_append(&draw_callbacks, func_L01_004795E8, rocket);
        }
        if (isOutside(rocket->f10)) {
            func_004EA8B0((s32)vars->f90);
            func_L01_00478AC0(rocket);
            moby_delete(rocket);
            return;
        }
        vars->f3D++;
        ev.flags = 0x81801;
        ev.moby = rocket;
        if (D_0021E824 == 1 && target != 0) {
            ev.damage = func_L01_0063AEE8(player, 0xA, 5.0f, length(vu0_sub_xyz(target->f10, rocket->f10)), 0.0f);
        } else {
            ev.damage = func_00548478(*(s32 *)(vars->owner_hero + 0x26E4), 0xA, 0, (s32)((Player *)player)->f2FB0);
        }
        ev.d0 = 1;
        ev.dir = vu0_resize_at(&move, 1.5f);
        ev.dir = vu0_set_w(ev.dir, vu0_w_bits(0x45AFDF66));
        ev.b8 = 3;
        ev.b9 = weapon_def_get(0xA, 0)->f2F;
        ev.cls = rocket->fBC;
        ev.d8 = vars->f94;
        id = alpha_mod_installed_count(*(s32 *)(vars->owner_hero + 0x26E4), 0xA, 4);
        if (id > 0) {
            ev.flags |= 0x20;
            ev.b9 += id;
            ev.dir = vu0_scale_xyz(ev.dir, vu0_float_x(id * damage_bonus_per_mod + 1.0f));
        }
        if (func_0054A7E0(*(s32 *)(vars->owner_hero + 0x26E4), 0xA) == 3) {
            ev.flags |= 0x800000;
        }
        if (func_0054A7E0(*(s32 *)(vars->owner_hero + 0x26E4), 0xA) == 7) {
            ev.flags |= 0x80;
        }
        if (func_0054A7E0(*(s32 *)(vars->owner_hero + 0x26E4), 0xA) == 8) {
            ev.flags |= 0x40;
        }
        if (func_0054A7E0(*(s32 *)(vars->owner_hero + 0x26E4), 0xA) == 6) {
            ev.flags |= 0x100;
        }
        if (func_0054A7E0(*(s32 *)(vars->owner_hero + 0x26E4), 0xA) == 5) {
            ev.flags |= 0x400;
        }
        mode = 0;
        ignore = *(Obj **)(vars->owner_hero + 0x2EF0);
        if (homing == 0) {
            mode = 2;
        } else if (VAR_U8(vars, 0xAC) == 3) {
            ignore = target;
        }
        hit = trace(&start, &rocket->f10, mode, ignore, *(s32 *)(vars->owner_hero + 0x2F10));
        if (hit == 0) {
            hit = trace(&start, &rocket->f10, 4, ignore, *(s32 *)(vars->owner_hero + 0x2F10));
        }
        if (hit != 0) {
            normal = *(vu0_q *)&trace_result.f40;
            vu0_normalize(&normal);
            vars->f70 = normal;
            moby_set_state(rocket, 2, -1);
            if (rocket->f20 == 2 && trace_result.f18 != 0) {
                if (trace_result.f18 != *(Obj **)(vars->owner_hero + 0x2EF0) && trace_result.f18 != (Obj *)rocket->fB8) {
                    rocket->f10 = *(vu0_q *)&trace_result.f20;
                    if (trace_result.f18 == target) {
                        vars->f3C = 1;
                    }
                }
                vars->target = trace_result.f18;
            } else if (trace_result.f1C > 0) {
                rocket->f10 = *(vu0_q *)&trace_result.f20;
            }
        }
        if (rocket->f67 == 0 && VAR_U8(vars, 0xAC) == 1) {
            moby_set_state(rocket, 2, -1);
            *(vu0_q *)&trace_result.f20 = rocket->f10;
            trace_result.f1C = -1;
            trace_result.f18 = rocket;
        }
        if (VAR_U8(vars, 0xAE) && VAR_U8(vars, 0xAC) == 2) {
            moby_set_state(rocket, 2, -1);
            *(vu0_q *)&trace_result.f20 = pos;
            trace_result.f18 = target;
            trace_result.f1C = -1;
        }
        break;
    }
    case 2:
        if (vars->slot != -1) {
            Message m;
            if (VAR_U8(vars, 0xAD)) {
                m.f0 = VAR_U8(vars, 0xA4);
                m.f2 = VAR_U8(vars, 0xA8);
                m.f1 = vars->f3C ? 2 : 4;
                if (online_session_state.f258 == 0) {
                    dme_send_app(online_session_state.f7F8 | 0x40, online_session_state.f8, -1, D_00212100[0], 3, &m);
                }
            } else if ((u32)vars->fA8 == (u32)online_session_state.f10) {
                m.f0 = VAR_U8(vars, 0xA4);
                m.f2 = VAR_U8(vars, 0xA8);
                m.f1 = 1;
                if (online_session_state.f258 == 0) {
                    dme_send_app(online_session_state.f7F8, online_session_state.f8, -1, D_00212100[0], 3, &m);
                }
            }
        }
        sound_play_moby(0, 0, rocket);
        facing = func_0047ACC0(rocket->f10, 1);
        {
            s32 blast = 1;
            if (trace_result.f18 != 0 && trace_result.f1C <= 0) {
                away = step = vu0_sub_xyz(*(vu0_q *)(vars->owner_hero + 0x2CD0), rocket->f10);
                vu0_normalize(&away);
            } else {
                surface = *(vu0_q *)&trace_result.f40;
                vu0_normalize(&surface);
                step = surface;
                if (fabs_asm(dot(step, facing)) >= 0.1f) {
                    blast = 0;
                }
            }
            if (blast) {
                collision_ground_height(rocket->f10, 0, 0, 0.5f, 32.0f);
            }
        }
        explosion_spawn(rocket->f10, 1, 5, 7, 7, 5, 7, 0, 0.55f, 0.0f, 0.0f, 2.0f,
                      0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                      0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)&D_00222B50);
        func_L01_00479570(rocket, &facing, 0, 0);
        func_004EA8B0((s32)vars->f90);
        moby_set_state(rocket, 3, -1);
        vars->life_timer = 0x1F4;
        rocket->f34 |= 0x41;
        /* fall through */
    case 3:
        callback_list_append(&draw_callbacks, func_L01_004795E8, rocket);
        if (func_00453568(&vars->f3D) != 0 && (func_L01_0055A550(draw_camera, (u8 *)vars + 0x2B0, 0.5f) == 0
            || timer_tick_short(&vars->life_timer) != 0)) {
            func_L01_00478AC0(rocket);
            moby_delete(rocket);
            return;
        }
        break;
    }
    rocket->f6A++;
    func_L01_00558F50(draw_camera, rocket->f10, (u8 *)vars + 0x2B0);
}
