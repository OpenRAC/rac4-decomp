/* cflags: -mvu0-use-vf0-vf5 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;   /* position */
    u8 state;         /* state */
    u8 pad21[0x34 - 0x21];
    u16 mode_flags;
    u8 pad36[0x40 - 0x36];
    s32 f40;
    u8 pad44[0x67 - 0x44];
    u8 f67;
    u8 f68;
    u8 pad69;
    u16 f6A;
    u8 pad6C[0xAC - 0x6C];
    u8 *pvars;          /* vars */
    u8 padB0[0xB8 - 0xB0];
    u8 *parent;
    s16 class_id;
    u8 padBE[0xC0 - 0xBE];
    vu0_q basis[3];     /* matrix rows */
} Moby;

typedef struct {
    vu0_q position;   /* extra position */
    vu0_q direction;  /* velocity */
    u8 pad20[0x30 - 0x20];
    f32 f30[3];
    u8 f3C;
    u8 f3D;
    u8 f3E;
    u8 f3F;
    Moby *target;
    u8 pad44[4];
    f32 speed;
    u8 pad4C[8];
    s16 life_timer;
    u8 f56;
    u8 f57;
    u8 pad58[4];
    s32 f5C;          /* trail slot */
    vu0_q f60;
    vu0_q surface_normal;
    vu0_q f80;
    u8 *path;
    s32 f94;
    u8 *owner_hero;          /* owner player */
    u8 pad9C[8];
    s32 slot;
    u64 fA8;
} HomingRocketPvars;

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
} HomingRocketMessage;

typedef struct {
    vu0_q dir;        /* 0xB0 */
    Moby *moby;        /* 0xC0 */
    s32 flags;        /* 0xC4 */
    u8 b8;
    u8 b9;
    u16 cls;
    f32 damage;       /* 0xCC */
    s32 d0;
    s32 d4;
    s32 d8;
} DamageRecord;

typedef struct {
    u8 pad0[0x18];
    Moby *hit_moby;
    s32 f1C;
    f32 hit_position[4];
    u8 pad30[0x10];
    f32 normal[4];
} TraceResult;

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
    f32 damage_multiplier;
} Player;

typedef struct {
    u8 pad0[0x2F];
    u8 f2F;
} Item;

extern u32 game_frame_count;
extern f32 damage_bonus_per_mod;
extern s32 D_0021E8A4;
extern s32 draw_callbacks;
extern s32 draw_camera[2];
extern s32 D_00222C50;
extern Trail D_L01_0039C540[];
extern u8 *hero_pointers_pal[];
extern TraceResult D_L01_00242440;
extern Net online_session_state_pal;
extern s32 homing_rocket_dme_message_type[];
extern void homing_rocket_draw(void);
extern void homing_rocket_draw_trail(void);

extern s32 rand_int_pal(s32, s32);
extern void func_00474368(void *, s32, s32);
extern vu0_q gravity_get_direction(vu0_q, s32);
extern s32 timer_tick_short(void *);
extern s32 timer_tick_byte(void *);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);
extern void homing_rocket_steer(void *, vu0_q, vu0_q, f32, f32, f32);
extern void homing_rocket_report_near_hit(void *, vu0_q *, vu0_q *, f32);
extern void projectile_path_follow_ground(s32, vu0_q *, s32, s32);
extern void projectile_path_release(s32);
extern void homing_rocket_get_tail_position(void *, vu0_q *);
extern s32 camera_test_sphere(vu0_q, f32, f32 *);
extern void homing_rocket_drop_on_ground(void *);
extern void callback_list_append_pal(void *, void (*)(void), void *);
extern void homing_rocket_slot_free(void *);
extern void moby_delete_pal(void *);
extern void trail_update(void *, vu0_q, void *);
extern s32 path_is_at_least_length(void *, void *, f32);
extern f32 weapon_get_distance_damage(void *, s32, f32, f32, f32);
extern f32 weapon_get_level_value(s32, s32, s32, s32);
extern Item *weapon_def_get(s32, s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern s32 weapon_get_omega_mod(s32, s32);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern Moby *coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern void collision_ground_height(vu0_q, s32, s32, f32, f32);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                          s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void homing_rocket_emit_exhaust_along_axis(void *, vu0_q *, s32, s32);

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
    if (index >= 0 && hero_pointers_pal[index] != 0) {
        index = *(s32 *)(hero_pointers_pal[index] + 0x2F14);
    } else {
        index = -1;
    }
    return index;
}

/* Whether m is a live object of one of two classes. */
static __inline__ s32 isPod(Moby *m) {
    s32 r = 0;
    if (m != 0 && m->state != 0xFE && m->state != 0xFD && (m->class_id == 0x186D || m->class_id == 0x10A9)) {
        r = 1;
    }
    return (u8)r;
}

/* Whether m is in the given state. */
static __inline__ s32 inState(Moby *m, s32 state) {
    return m->state == state;
}

/* Tests the line from one point to another and wakes a pod that it hits. */
static __inline__ Moby *trace(vu0_q *from, vu0_q *to, s32 mode, Moby *ignore, s32 index) {
    Moby *hit;
    player_mobys_restore_collision_except(ownerOf(index));
    hit = coll_test_line(from, to, mode, ignore, 0);
    if (hit != 0) {
        if (isPod(D_L01_00242440.hit_moby) && inState(D_L01_00242440.hit_moby, 3)) {
            func_00474368(D_L01_00242440.hit_moby, 4, -1);
        }
    }
    player_mobys_clear_collision();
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
    s32 r = camera_test_sphere(p, 96.0f, floor);

    if (r == -1) {
        r = 0;
    } else {
        r = 1;
    }
    return r;
}

/* Updates the homing rocket: steers it at its target, moves it, tests what it hits and explodes. */
void homing_rocket_flight_update(Moby *rocket) {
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
    HomingRocketPvars *vars;
    vu0_q step;
    Moby *target;
    u8 *player;
    s32 homing;
    f32 turn;
    f32 offLen;
    f32 turnRate;
    f32 turnMax;
    f32 dist;
    f32 range;
    f32 len;
    Moby *hit;
    Moby *ignore;
    s32 mode;
    s32 id;

    vars = (HomingRocketPvars *)rocket->pvars;
    target = vars->target;
    player = vars->owner_hero;
    if (rocket->state == 0) {
        vars->f3C = 0;
        vars->f3D = 0;
        vars->f3F = (rand_int_pal(0, 0xA) * 5 + 2) / 6;
        func_00474368(rocket, 1, -1);
    }
    start = rocket->position;
    homing = 1;
    up = gravity_get_direction(rocket->position, 1);
    scale(&step, &vars->direction, vu0_load_x(vars->speed));
    add(&vars->position, &vars->position, &step);
    pos = vars->position;
    if (timer_tick_short(&vars->life_timer) != 0 && rocket->state < 2) {
        func_00474368(rocket, 2, -1);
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
    if (((game_frame_count & 3) || (vars->fA8 & 0xFFFF00000000ULL) == 0x200000000ULL) && vars->life_timer < 0x12A && vars->f56) {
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
        c = vu0_sub_xyz(b, rocket->position);
        range = reach(vars->f60, vu0_from_quad(c), &dist);
        len = length(vu0_sub_xyz(pos, rocket->position));
        offLen = length(off.q);
        if (turn < dist && range != 0.0f && offLen != 0.0f) {
            homing_rocket_steer(rocket, c, up, dist, turnMax, turnRate);
        } else if (dist < 0.0f) {
            VAR_U8(vars, 0xAE) = 1;
            if (vars->slot != 0 && VAR_U8(vars, 0xAD) && VAR_U8(vars, 0xAC) == 0) {
                HomingRocketMessage m;
                m.f2 = VAR_U8(vars, 0xA8);
                m.f0 = VAR_U8(vars, 0xA4);
                m.f1 = 3;
                if (online_session_state_pal.f258 == 0) {
                    dme_send_app(online_session_state_pal.f7F8, online_session_state_pal.f8, -1, homing_rocket_dme_message_type[0], 3, &m);
                }
                VAR_U8(vars, 0xAC) = 3;
            }
        }
        homing_rocket_report_near_hit(rocket, &pos, &off.q, len);
    } else {
        vu0_q *m;
        vu0_q front;

        projectile_path_follow_ground((s32)vars->path, &vars->f60, 0, 0);
        front = vars->f60;
        m = rocket->basis;
        side = vu0_cross_xyz(front, up, front);
        vu0_normalize(&side);
        m[0] = front;
        m[1] = side;
        m[2] = vu0_cross_xyz(side, front, side);
    }
    store3(vars->f30, pos);
    ((s32 *)rocket->basis)[3] = 0;
    ((s32 *)rocket->basis)[7] = 0;
    ((s32 *)rocket->basis)[11] = 0;
    homing_rocket_get_tail_position(rocket, &trail);
    {
        Trail *tr = &D_L01_0039C540[vars->f5C];
        s32 i;
        for (i = 3; i > 0; i--) {
            tr->row[i] = tr->row[i - 1];
        }
        tr->row[0] = trail;
    }
    {
        find_ground(set_one_w(rocket->position), (f32 *)&floor);
    }
    vars->f57++;

    switch (rocket->state) {
    case 1: {
        DamageRecord ev;

        move = rocket->basis[0];
        move = vu0_scale_xyz(move, vu0_load_x(vars->speed));
        rocket->position = vu0_add_xyz(rocket->position, move);
        if (timer_tick_byte(&vars->f3F) != 0) {
            homing_rocket_drop_on_ground(rocket);
            callback_list_append_pal(&draw_callbacks, homing_rocket_draw, rocket);
        } else {
            callback_list_append_pal(&draw_callbacks, homing_rocket_draw_trail, rocket);
        }
        if (isOutside(rocket->position)) {
            projectile_path_release((s32)vars->path);
            homing_rocket_slot_free(rocket);
            moby_delete_pal(rocket);
            return;
        }
        vars->f3D++;
        ev.flags = 0x81801;
        ev.moby = rocket;
        if (D_0021E8A4 == 1 && target != 0) {
            ev.damage = weapon_get_distance_damage(player, 0xA, 5.0f, length(vu0_sub_xyz(target->position, rocket->position)), 0.0f);
        } else {
            ev.damage = weapon_get_level_value(*(s32 *)(vars->owner_hero + 0x26E4), 0xA, 0, (s32)((Player *)player)->damage_multiplier);
        }
        ev.d0 = 1;
        ev.dir = vu0_resize_at(&move, 1.5f);
        ev.dir = vu0_set_w(ev.dir, vu0_w_bits(0x45AFDF66));
        ev.b8 = 3;
        ev.b9 = weapon_def_get(0xA, 0)->f2F;
        ev.cls = rocket->class_id;
        ev.d8 = vars->f94;
        id = alpha_mod_installed_count(*(s32 *)(vars->owner_hero + 0x26E4), 0xA, 4);
        if (id > 0) {
            ev.flags |= 0x20;
            ev.b9 += id;
            ev.dir = vu0_scale_xyz(ev.dir, vu0_float_x(id * damage_bonus_per_mod + 1.0f));
        }
        if (weapon_get_omega_mod(*(s32 *)(vars->owner_hero + 0x26E4), 0xA) == 3) {
            ev.flags |= 0x800000;
        }
        if (weapon_get_omega_mod(*(s32 *)(vars->owner_hero + 0x26E4), 0xA) == 7) {
            ev.flags |= 0x80;
        }
        if (weapon_get_omega_mod(*(s32 *)(vars->owner_hero + 0x26E4), 0xA) == 8) {
            ev.flags |= 0x40;
        }
        if (weapon_get_omega_mod(*(s32 *)(vars->owner_hero + 0x26E4), 0xA) == 6) {
            ev.flags |= 0x100;
        }
        if (weapon_get_omega_mod(*(s32 *)(vars->owner_hero + 0x26E4), 0xA) == 5) {
            ev.flags |= 0x400;
        }
        mode = 0;
        ignore = *(Moby **)(vars->owner_hero + 0x2EF0);
        if (homing == 0) {
            mode = 2;
        } else if (VAR_U8(vars, 0xAC) == 3) {
            ignore = target;
        }
        hit = trace(&start, &rocket->position, mode, ignore, *(s32 *)(vars->owner_hero + 0x2F10));
        if (hit == 0) {
            hit = trace(&start, &rocket->position, 4, ignore, *(s32 *)(vars->owner_hero + 0x2F10));
        }
        if (hit != 0) {
            normal = *(vu0_q *)&D_L01_00242440.normal;
            vu0_normalize(&normal);
            vars->surface_normal = normal;
            func_00474368(rocket, 2, -1);
            if (rocket->state == 2 && D_L01_00242440.hit_moby != 0) {
                if (D_L01_00242440.hit_moby != *(Moby **)(vars->owner_hero + 0x2EF0) && D_L01_00242440.hit_moby != (Moby *)rocket->parent) {
                    rocket->position = *(vu0_q *)&D_L01_00242440.hit_position;
                    if (D_L01_00242440.hit_moby == target) {
                        vars->f3C = 1;
                    }
                }
                vars->target = D_L01_00242440.hit_moby;
            } else if (D_L01_00242440.f1C > 0) {
                rocket->position = *(vu0_q *)&D_L01_00242440.hit_position;
            }
        }
        if (rocket->f67 == 0 && VAR_U8(vars, 0xAC) == 1) {
            func_00474368(rocket, 2, -1);
            *(vu0_q *)&D_L01_00242440.hit_position = rocket->position;
            D_L01_00242440.f1C = -1;
            D_L01_00242440.hit_moby = rocket;
        }
        if (VAR_U8(vars, 0xAE) && VAR_U8(vars, 0xAC) == 2) {
            func_00474368(rocket, 2, -1);
            *(vu0_q *)&D_L01_00242440.hit_position = pos;
            D_L01_00242440.hit_moby = target;
            D_L01_00242440.f1C = -1;
        }
        break;
    }
    case 2:
        if (vars->slot != -1) {
            HomingRocketMessage m;
            if (VAR_U8(vars, 0xAD)) {
                m.f0 = VAR_U8(vars, 0xA4);
                m.f2 = VAR_U8(vars, 0xA8);
                m.f1 = vars->f3C ? 2 : 4;
                if (online_session_state_pal.f258 == 0) {
                    dme_send_app(online_session_state_pal.f7F8 | 0x40, online_session_state_pal.f8, -1, homing_rocket_dme_message_type[0], 3, &m);
                }
            } else if ((u32)vars->fA8 == (u32)online_session_state_pal.f10) {
                m.f0 = VAR_U8(vars, 0xA4);
                m.f2 = VAR_U8(vars, 0xA8);
                m.f1 = 1;
                if (online_session_state_pal.f258 == 0) {
                    dme_send_app(online_session_state_pal.f7F8, online_session_state_pal.f8, -1, homing_rocket_dme_message_type[0], 3, &m);
                }
            }
        }
        sound_play_moby_pal(0, 0, rocket);
        facing = gravity_get_direction(rocket->position, 1);
        {
            s32 blast = 1;
            if (D_L01_00242440.hit_moby != 0 && D_L01_00242440.f1C <= 0) {
                away = step = vu0_sub_xyz(*(vu0_q *)(vars->owner_hero + 0x2CD0), rocket->position);
                vu0_normalize(&away);
            } else {
                surface = *(vu0_q *)&D_L01_00242440.normal;
                vu0_normalize(&surface);
                step = surface;
                if (fabs_asm(dot(step, facing)) >= 0.1f) {
                    blast = 0;
                }
            }
            if (blast) {
                collision_ground_height(rocket->position, 0, 0, 0.5f, 32.0f);
            }
        }
        explosion_spawn(rocket->position, 1, 5, 7, 7, 5, 7, 0, 0.55f, 0.0f, 0.0f, 2.0f,
                      0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                      0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)&D_00222C50);
        homing_rocket_emit_exhaust_along_axis(rocket, &facing, 0, 0);
        projectile_path_release((s32)vars->path);
        func_00474368(rocket, 3, -1);
        vars->life_timer = 0x1A1;
        rocket->mode_flags |= 0x41;
        /* fall through */
    case 3:
        callback_list_append_pal(&draw_callbacks, homing_rocket_draw_trail, rocket);
        if (timer_tick_byte(&vars->f3D) != 0 && (path_is_at_least_length(draw_camera, (u8 *)vars + 0x2B0, 0.5f) == 0
            || timer_tick_short(&vars->life_timer) != 0)) {
            homing_rocket_slot_free(rocket);
            moby_delete_pal(rocket);
            return;
        }
        break;
    }
    rocket->f6A++;
    trail_update(draw_camera, rocket->position, (u8 *)vars + 0x2B0);
}
