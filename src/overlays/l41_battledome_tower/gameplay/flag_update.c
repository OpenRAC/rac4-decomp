/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf6 */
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

typedef struct {
    u8 pad0[0x27B];
    u8 riding_vehicle;
} Camera;

typedef struct {
    u8 pad0[0xBC];
    s16 classId;
} Ground;

struct Player {
    u8 pad0[0x14];
    PlayerOps *ops;
    u8 pad18[0xA0 - 0x18];
    vu0_q pos;
    u8 padB0[0x270 - 0xB0];
    vu0_q dir;
    u8 pad280[0x2EC - 0x280];
    Ground *ground;
    u8 pad2F0[0x3F0 - 0x2F0];
    s32 state_frames;
    u8 pad3F4[0x25CC - 0x3F4];
    s32 state;
    u8 pad25D0[0x266D - 0x25D0];
    u8 active;
    u8 pad266E[0x2E20 - 0x266E];
    f32 health;
    u8 pad2E24[0x2EE8 - 0x2E24];
    void *carried;
    u8 pad2EEC[0x2EF4 - 0x2EEC];
    s32 vehicle;
    u8 pad2EF8[4];
    Camera *camera;
    u8 pad2F00[0x2F14 - 0x2F00];
    s32 team;
    u8 pad2F18[0x31F0 - 0x2F18];
};

typedef struct {
    f32 pos[3];
    u8 padC[4];
    s16 carrier;
    s16 last_carrier;
    s16 team;
    s16 pad16;
    s32 cuboid;
    u8 pad1C[4];
    vu0_q angles;
    vu0_q vel;
    s32 team_count;
    s32 drop_time;
} PVars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 update_distance;
    u8 pad31[3];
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
    u8 pad0[0x28];
    s32 f28;
} Spawned;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0xD0 - 0x20];
    vu0_q left;
} Spawn;

typedef struct {
    s32 id[4][2];
} TeamIds;

typedef struct {
    u8 pad0[0x70];
    s32 count;
    u8 pad74[0x65C - 0x74];
    TeamIds *ids;
} Score;

typedef struct {
    u8 pad0[0x12];
    u8 f12;
    u8 pad13[0x36 - 0x13];
    s8 f36;
    s8 f37;
    s8 f38;
    u8 f39;
} Options;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[4];
    vu0_q point;
} CollHit;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
} Marker;

typedef struct {
    u8 pad0[0xC];
    Marker *(*fC)(s32);
} Hook;

typedef struct {
    u8 pad0[0x30];
    vu0_q pos;
    u8 pad40[0x40];
} Cuboid;

extern s32 game_frame_count;
extern s32 level_game_time[];
extern s32 *hero_count_ptr;
extern Options *match_rules;
extern u8 *moby_array_start;
extern Cuboid *level_cuboids;
extern Score match_player_stats;
extern Player *hero_list_full[10];
extern Player local_heroes[];
extern CollHit collision_hit;
extern s32 draw_callbacks;

extern void fill_words(void *, s32, s32);
extern s32 flag_is_at_home(Moby *);
extern void hero_restore_current_weapon(Player *, s32);
extern void font_get_line_metrics_level(Moby *, s32, s32);
extern void moby_delete(Moby *);
extern Spawned *moby_make_guber(Moby *, s32, s32);
extern Spawn *func_L41_004174C8(s32);
extern f32 collision_ground_height(vu0_q, f32, f32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void *class_vtable_get(s32, s32, s32);
extern f32 math_approach(f32 *, f32, f32);
extern void callback_list_append(void *, void (*)(void *), void *);
extern void flag_glow_draw(void *);
extern f32 math_atan2(f32, f32);
extern f32 angle_approach_directed(f32 *, f32, f32, s32);
extern s32 hero_vehicle_is_wrecked(void *);
extern s32 message_request_once(s32, s32, s32);
extern s32 flag_hits_solid_behind(Moby *);
extern s32 flag_event_pending_return(Moby *);
extern void flag_event_send_return(Moby *, s32, u8);
extern s32 flag_event_pending_drop(Moby *);
extern void flag_event_send_drop(Moby *);
extern void hud_popup_show_text_id(s32, s32);

static __inline__ vu0_q copy_xyz(vu0_q d, vu0_q s) {
    __asm__("vmove.xyz %0, %1" : "+j"(d) : "j"(s));
    return d;
}

/* A vector from its four lanes. */
static __inline__ vu0_q make_vec(f32 x, f32 y, f32 z) {
    vu0_q zw = vu0_z_and_zero(z);
    return vu0_join(vu0_quad_floats(x, y), zw);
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

#define SET_BASIS(moby, vf15, angles)                        \
    {                                                             \
        f32 *angle_ = angles;                                     \
        vu0_q q0 = vu0_call_c60(angle_[0], vf15);                 \
        vu0_q q1 = vu0_call_c60(angle_[1], vf15);                 \
        vu0_q q2 = vu0_call_c60(angle_[2], vf15);                 \
        set_axes(moby, q0, q1, q2);                              \
    }

static __inline__ void store(vu0_q *out, vu0_q v) {
    *out = v;
}

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ vu0_q add_vec(vu0_q a, vu0_q b) {
    vu0_q r = a;
    r = vu0_add_xyz(r, b);
    return r;
}

static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q sum;

    sum = vu0_sum_slot_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones(), &saved[0]);
    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root;

    root = vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);
    return vu0_read_x(root);
}

/* Resizes v to a length. A zero vector stays zero. */
static __inline__ vu0_q resize(vu0_q v, f32 length) {
    vu0_q r, product, weight, sum, scale;
    vu0_q saved[2];
    s32 bits;

    weight = vu0_ones();
    scale = vu0_move_x(length);
    r = v;
    product = vu0_square(r);
    __asm__("vadday.x ACC, %2, %2y\n\tvmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product));
    __asm__("vrsqrt Q, %1x, %2x\n\tqmfc2.ni %0, %2" : "=r"(bits) : "j"(scale), "j"(sum));
    saved[0] = sum;
    if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(r) : "0"(r));
    }
    return r;
}

/* The moby of one of a team's stands, if it has one. */
#define GET_STAND(m, team, i)                                     \
    {                                                             \
        s32 id_ = D_0036D600.ids->id[team][i];                    \
        if (id_ != -1)                                            \
            m = (Moby *)(D_00222794 + id_ * 256);                 \
    }

#define IS_STAND(moby, team, i) \
    (D_0036D600.ids->id[team][i] != -1 && moby == (Moby *)(D_00222794 + D_0036D600.ids->id[team][i] * 256))

typedef struct {
    u8 f;
} Flag;

static __inline__ s32 is_alive(Player *pl) {
    Flag r;
    r.f = 0;
    if (pl->camera != 0 && pl->camera->riding_vehicle != 0)
        r.f = pl->state == 0x31;
    return r.f;
}

static __inline__ s32 below(f32 a, f32 b) {
    s32 r = a < b;
    return (u8)r;
}

static __inline__ s32 is_near(f32 d, f32 limit, Player *pl) {
    Flag r;
    r.f = 0;
    if (d < limit)
        r.f = pl->vehicle == 0;
    return r.f;
}

/* Whether the player is dead or in a state in which he cannot act. */
#define IS_OUT(pl)                                                                                \
    ((pl)->health <= 0.0f || (pl)->state == 0x39 || (pl)->state == 0x68 || (pl)->state == 0x6A    \
     || (pl)->state == 0x76 || (pl)->state == 0x7A || (pl)->state == 0x7B || (pl)->state == 0x7E  \
     || (pl)->state == 0x7F || (pl)->state == 0x94 || (pl)->state == 0x99 || func_0053F550(pl))

static __inline__ s32 time_since(s32 start) {
    return level_game_time[0] - start;
}

/* Moves a point toward another, each axis on its own. */
static __inline__ void approach(vu0_q *pos, vu0_q goal) {
    Vec tmp;
    f32 s = 0.163333341f;

    tmp.q = *pos;
    math_approach(&tmp.f[0], vec_x(goal), s);
    math_approach(&tmp.f[1], vec_y(goal), s);
    math_approach(&tmp.f[2], vec_z(goal), s);
    *pos = tmp.q;
}

/* Update of a capture-the-flag `flag`. State 0 sets it up at its stand, or removes it when the
   mode does not use it; 1 rests it on the ground and tilts it to lie along its direction; 2 is
   carried, dropping it when the carrier dies and scoring when the carrier reaches the capture
   point. Flags of teams nobody plays are removed. */
/* Updates a flag: idle at its stand, dropped on the ground, or carried by a player. */
void flag_update(Moby *moby) {
    PVars *vars = moby->pvars;
    s32 vf15;
    s32 i;

    if (moby->state != 0) {
        if ((game_frame_count & 0xF) == (((s32)moby >> 8) & 0xF)) {
            {
            u8 seen[10];
            s32 team_present = 0;
            s32 team_count = 0;
            s32 last_team = 10;
            Player *pl;
            s32 i;

            fill_words(seen, 0, 10);
            for (i = 0, pl = hero_list_full[0]; i < 10; i++, pl = hero_list_full[i]) {
                if (pl != 0) {
                    u8 had = seen[pl->team];
                    if (pl->team == vars->team)
                        team_present = 1;
                    seen[pl->team] = 1;
                    if (had == 0)
                        team_count++;
                    last_team = pl->team;
                }
            }
            vars->team_count = team_count;
            if (!team_present) {
                if (team_count < 2) {
                    switch (last_team) {
                    case 0:
                        if (vars->team == 1)
                            team_present = 1;
                        break;
                    case 1:
                        if (vars->team == 0)
                            team_present = 1;
                        break;
                    case 2:
                        if (vars->team == 3)
                            team_present = 1;
                        break;
                    case 3:
                        if (vars->team == 2)
                            team_present = 1;
                        break;
                    }
                }
                if (!team_present && flag_is_at_home(moby)) {
                    if (vars->carrier >= 0 && hero_list_full[vars->carrier] != 0)
                        hero_restore_current_weapon(hero_list_full[vars->carrier], 1);
                    moby_delete(moby);
                    return;
                }
            }
            }
        }
        font_get_line_metrics_level(moby, 2, vars->team == 10 ? -1 : vars->team);
    }

    switch (moby->state) {
    case 0:
        if (match_rules->f12 == 0) {
            moby_delete(moby);
            break;
        }
        if ((u8)match_rules->f36 < 2) {
            if (IS_STAND(moby, 1, 1)) {
                moby_delete(moby);
                break;
            }
            if (IS_STAND(moby, 0, 1)) {
                moby_delete(moby);
                break;
            }
            if (IS_STAND(moby, 2, 1)) {
                moby_delete(moby);
                break;
            }
            if (IS_STAND(moby, 3, 1)) {
                moby_delete(moby);
                break;
            }
        }
        {
            Spawned *obj = moby_make_guber(moby, -1, 1);
            s32 k = 10;
            vu0_q pos;
            vu0_q home;

            if (moby->classId == 0x1C31)
                k = 0;
            else if (moby->classId == 0x1C2F)
                k = 1;
            else if (moby->classId == 0x26BC)
                k = 2;
            else if (moby->classId == 0x26BD)
                k = 3;
            vars->team = k;
            obj->f28 = k;
            vars->team_count = match_player_stats.count;
            vars->drop_time = 0;
            moby->update_distance = 255;
            if (match_rules->f38 == 0) {
                Spawn *t = func_L41_004174C8(k);
                if (t != 0) {
                    vu0_q base;

                    pos = base = add_vec(resize(moby->left, 0.13f), t->pos);
                    if ((u8)match_rules->f36 >= 2) {
                        s32 found = -1;
                        s32 i;
                        for (i = 0; i < 2; i++) {
                            if (IS_STAND(moby, 1, i)) {
                                found = i;
                                break;
                            }
                            if (IS_STAND(moby, 0, i)) {
                                found = i;
                                break;
                            }
                            if (IS_STAND(moby, 2, i)) {
                                found = i;
                                break;
                            }
                            if (IS_STAND(moby, 3, i)) {
                                found = i;
                                break;
                            }
                        }
                        if (found != -1) {
                            f32 side = -2.0f;
                            if (found != 0)
                                side = 2.0f;
                            pos = vu0_add_xyz(base, resize(t->left, side));
                        }
                    }
                    moby->pos = vu0_set_z(pos, vu0_float_x(collision_ground_height(pos, 1.0f, 32.0f, 0, 0)));
                }
            }
            home = moby->pos;
            vec_unpack(vars->pos, home);
            moby->rot.q = (vu0_q)0;
            vars->angles = (vu0_q)0;
            vars->vel = copy_xyz(vars->vel, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F800000, 0)));
            vars->carrier = -1;
            vars->last_carrier = -1;
            moby->flags |= 0x100;
            {
                Vec ang;
                ang.q = vars->angles;
                ang.f[1] += -1.5707964f;
                SET_BASIS(moby, vf15, ang.f);
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1: {{
        vu0_q ahead = vu0_const_x(0x3F800000);
        vu0_q behind = vu0_const_x(0xC1F00000);
        vu0_q a;
        vu0_q b;
        vu0_q pos;
        vu0_q ground;
        Vec ang;
        s32 i;
        s32 j;

        for (j = 0; j < 10; j++) {
            Player *pl = hero_list_full[j];
            if (pl != 0 && pl->carried == moby)
                pl->carried = 0;
        }
        pos = moby->pos;
        store(&a, vu0_add_xyz(pos, vu0_scale_xyz(vars->vel, ahead)));
        store(&b, vu0_add_xyz(pos, vu0_scale_xyz(vars->vel, behind)));
        if (coll_test_line(&a, &b, 0x82, 0, 0)) {
            void *hook = 0;
            if (collision_hit.moby != 0)
                hook = class_vtable_get(collision_hit.moby->classId, 6, 0xD0);
            if (hook == 0 || coll_test_line(&a, &b, 0x82, collision_hit.moby, 0))
                ground = collision_hit.point;
            else
                ground = moby->pos;
        } else {
            ground = moby->pos;
            ground = vu0_set_z(ground, vu0_float_x(collision_ground_height(ground, 1.0f, 32.0f, 0, 0)));
        }
        if (!flag_is_at_home(moby)) {
            approach(&moby->pos, ground);
            if (!(moby->flags & 1))
                callback_list_append(&draw_callbacks, flag_glow_draw, moby);
        } else {
            moby->pos = *(vu0_q *)vars->pos;
        }
        ang.f[0] = moby->rot.f[0];
        ang.f[1] = math_atan2(vec_z(vars->vel), length_xy(vars->vel));
        ang.f[2] = math_atan2(vec_x(vars->vel), vec_y(vars->vel));
        ang.f[1] += -1.5707964f;
        if (4.0f < distance2(moby->pos, ground)) {
            angle_approach_directed(&moby->rot.f[0], ang.f[0], 0.00290888222f, 0);
            angle_approach_directed(&moby->rot.f[1], ang.f[1], 0.00290888222f, 0);
            angle_approach_directed(&moby->rot.f[2], ang.f[2], 0.00290888222f, 0);
            SET_BASIS(moby, vf15, moby->rot.f);
        } else {
            moby->rot = ang;
            SET_BASIS(moby, vf15, moby->rot.f);
        }
        if (match_rules->f39 == 0 && (game_frame_count & 3) == (((s32)moby >> 8) & 3)) {
            if (0.1f < distance2(moby->pos, join(vu0_load_pair(vars->pos[0], vars->pos[1]), vu0_load_pair(vars->pos[2], 0)))) {
                Player *pl;
                for (i = 0, pl = local_heroes; i < *hero_count_ptr; i++, pl = &local_heroes[i]) {
                    if (pl->team != vars->team)
                        continue;
                    if (IS_OUT(pl))
                        continue;
                    if (pl->state == 0x99)
                        continue;
                    if (pl->state_frames < 0xB5)
                        continue;
                    if (pl->vehicle != 0)
                        continue;
                    if (is_alive(pl))
                        continue;
                    if (pl->ground != 0 && pl->ground->classId == 0x10C3)
                        continue;
                    if (below(distance2(moby->pos, pl->pos), 4.0f))
                        message_request_once(0x2F75, 0x656, 2);
                }
            }
        }
        }
        break;
    }
    case 2: {
        Player *pl = 0;

        if (vars->carrier >= 0)
            pl = hero_list_full[vars->carrier];
        if (pl != 0)
            vars->vel = resize(pl->dir, -1.0f);
        if (pl == 0) {
            if (!flag_hits_solid_behind(moby)) {
                if (!flag_event_pending_return(moby))
                    flag_event_send_return(moby, 0, 0xFF);
            } else if (!flag_event_pending_drop(moby)) {
                flag_event_send_drop(moby);
            }
        }
        if (pl != 0 && pl->active != 0) {
            if ((IS_OUT(pl) && (pl->health <= 0.0f || pl->vehicle != 0)) || is_alive(pl) || pl->carried == 0) {
                if (!flag_hits_solid_behind(moby) && !flag_event_pending_return(moby)) {
                    flag_event_send_return(moby, 0, 0xFF);
                } else if (!flag_event_pending_drop(moby)) {
                    flag_event_send_drop(moby);
                }
                break;
            }
            if (!flag_event_pending_return(moby)) {
                vu0_q target;
                Hook *h;
                f32 reach = 4.0f;

                if (vars->cuboid >= 0)
                    target = level_cuboids[vars->cuboid].pos;
                h = class_vtable_get(0x266E, 0, 0x18);
                if (h != 0 && h->fC != 0) {
                    Marker *m = h->fC(pl->team);
                    if (m != 0)
                        target = m->pos;
                }
                if (is_near(distance2(moby->pos, target), reach, pl)) {
                    s32 can_capture = 1;
                    Player *other;

                    if (match_rules->f37 != 0) {
                        s32 limit = match_rules->f36;
                        s32 i;

                        if (limit <= 0)
                            limit = can_capture;
                        for (i = 0; i < limit; i++) {
                            Moby *m = 0;

                            if (pl->team == 0) {
                                GET_STAND(m, 0, i);
                            } else if (pl->team == 1) {
                                GET_STAND(m, 1, i);
                            } else if (pl->team == 2) {
                                GET_STAND(m, 2, i);
                            } else if (pl->team == 3) {
                                GET_STAND(m, 3, i);
                            }
                            if (m != 0 && !flag_is_at_home(m)) {
                                can_capture = 0;
                                break;
                            }
                        }
                    }
                    if ((u8)match_rules->f37 == 0 || (can_capture == 1 && time_since(vars->drop_time) > 3000)) {
                        vars->drop_time = level_game_time[0];
                        flag_event_send_return(moby, 1, *(u8 *)&vars->carrier);
                        break;
                    }
                    other = 0;
                    if (vars->carrier >= 0)
                        other = hero_list_full[vars->carrier];
                    if (other != 0 && other->active != 0) {
                        hud_popup_show_text_id(other->ops->f4C(other), 0x1709);
                        message_request_once(0x2F74, 0x655, 2);
                        break;
                    }
                }
            }
        }
        if (!(moby->flags & 1))
            callback_list_append(&draw_callbacks, flag_glow_draw, moby);
        break;
    }
    }
}
