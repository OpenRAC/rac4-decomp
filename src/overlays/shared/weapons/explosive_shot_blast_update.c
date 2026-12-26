/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf14 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Player Player;

typedef struct {
    u8 pad0[0x4C];
    s32 (*player_index)(Player *);
} HeroMethods;

struct Player {
    u8 pad0[0x14];
    HeroMethods *ops;
    u8 pad18[0xA0 - 0x18];
    vu0_q pos;
    u8 padB0[0x266D - 0xB0];
    u8 active;
    u8 pad266E[0x26E4 - 0x266E];
    u8 *inventory;
    u8 pad26E8[0x2EF0 - 0x26E8];
    void *moby;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 pad;
    s32 id;
    u8 pad2F18[0x31F0 - 0x2F18];
};

typedef struct {
    vu0_q vel;
    vu0_q f10;
    u8 f20;
    u8 pad21;
    u8 f22;
    u8 timer;
    s32 grow_timer;
    f32 f28;
    s32 f2C;
    u8 pad30[8];
    s32 f38;
    Player *owner;
    s32 detail;
    s32 team;
    s32 f48;
    u8 pad4C[4];
    vu0_q direction;
} BlastPvars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x32 - 0x21];
    s16 f32;
    u16 mode_flags;
    u8 pad36[0xAC - 0x36];
    BlastPvars *pvars;
    u8 padB0[0xBC - 0xB0];
    s16 classId;
    u8 flags;
    u8 padBF[0xC0 - 0xBF];
    vu0_q mtx[3];
} Moby;

typedef struct {
    vu0_q vec;
    s32 source;
    s32 flags;
    u8 f18;
    u8 f19;
    u16 classId;
    f32 damage;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
} DamageRecord;

typedef struct {
    f32 f[14];
} WeaponData;

typedef struct {
    s32 uid;
    u8 pad4[0x2F0 - 4];
    s32 f2F0;
} Hero;

typedef struct {
    vu0_q pos;
    u8 pad10[0x20 - 0x10];
    f32 shake_amplitude;
    u8 pad24[4];
    s32 shake_frames;
    s32 shake_elapsed;
    u8 pad30[0x40 - 0x30];
    f32 f40;
    u8 pad44[4];
    s32 f48;
    u8 pad4C[0x470 - 0x4C];
} Camera;

typedef struct {
    u8 pad0[0x104];
    s32 f104[20];
    s32 f154[20];
    u8 pad1A4[0x2A0 - 0x1A4];
} HeroStats;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[4];
    vu0_q point;
} CollHit;

typedef struct {
    u8 pad0[2];
    u8 f2;
} Part;

extern s32 *hero_count_ptr[1];
extern s32 multiplayer_match_mode[1];
extern Player *current_hero;
extern Player hero_list[];
extern Player *hero_pointers[10];
extern Moby *sphere_hit_mobys[];
extern Camera cameras[];
extern vu0_q camera_position[1];
extern s32 D_L01_00222B50[2];
extern s32 D_002239D0;
extern s32 D_00222A98;
extern CollHit trace_result;
extern u8 *particle_texture_table[];
extern HeroStats hero_stats[];
extern u32 guber_uid_type_mask;
extern s32 guber_uid_type_shift;
extern f32 damage_bonus_per_mod_l01;

extern int camera_test_sphere(vu0_q, f32, f32 *);
extern void explosive_shot_blast_effects(Moby *, vu0_q *);
extern void explosive_shot_burst_spawn(Moby *, vu0_q, vu0_q);
extern f32 rand_range(f32, f32);
extern void explosive_shot_blast_throw_dirt(vu0_q);
extern vu0_q quaternion_half_turn_between(void *, vu0_q, vu0_q, s32);
extern f32 rand_angle(void);
extern void quat_multiply(vu0_q *, vu0_q *, vu0_q *);
extern void blast_near_hero_burst(vu0_q, vu0_q, s32);
extern f32 math_atan2(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 color_cycle_get(s32);
extern s32 rand_int(s32, s32);
extern void particle_spawn_trail_type_77(vu0_q *, vu0_q *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void particle_spawn_flat_ring(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);
extern u8 *particle_spawn_shrinking_spark(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q *, s32, s32, s32, s32);
extern void eruptor_light(Moby *);
extern void up_vector_at(vu0_q *, vu0_q *, s32);
extern void *particle_type_61_spawn(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void callback_list_append(void *, void (*)(void *), void *);
extern void blast_screen_flash_draw(void *);
extern void explosive_shot_blast_draw(void *);
extern s32 alpha_mod_installed_count(const u8 *, s32, s32);
extern s32 alpha_mod_def_get_level(s32);
extern void player_mobys_restore_collision_except(s32);
extern s32 coll_test_sphere(void *, f32, s32, void *, s32);
extern void player_mobys_clear_collision(void);
extern void *moby_get_damage_vars(void *);
extern void moby_get_aim_point(void *, void *, s32);
extern s32 moby_has_collision(void *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern f32 weapon_get_level_value(s32, s32, s32, s32);
extern f32 weapon_get_distance_damage(void *, s32, f32, f32, f32);
extern Hero *moby_get_guber(void *);
extern void damage_record_init(void *, void *, s32, vu0_q, f32);
extern void *weapon_def_get(s32, s32);
extern s16 weapon_get_omega_mod(u8 *, s32);
extern void moby_damage_queue(void *, DamageRecord *);
extern s32 timer_tick(s32 *);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick_byte(void *);
extern void moby_delete(void *);

/* A vector in the xy plane from its length and the sine and cosine of its angle. */
static __inline__ vu0_q from_angle(f32 length, vu0_q lanes) {
    f32 r[2];
    r[0] = vec_x(lanes);
    r[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_pack(vu0_pair_floats(r[1] * length, r[0] * length), vu0_pair_const(0, 0));
}

/* Store a vector. */
static __inline__ void set(vu0_q *v, vu0_q x) {
    *v = x;
}

/* The unit vector, zero for a zero vector. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_q r = v;
    vu0_normalize(&r);
    return r;
}

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q ones = vu0_ones();
    vu0_q sum = vu0_reduce_xyz(vu0_square(v), ones);
    return vu0_read_x(vu0_sqrt(sum, saved));
}

static __inline__ f32 dist(vu0_q a, vu0_q b) {
    return length(vu0_sub_xyz(a, b));
}

/* The rotation a followed by the rotation b. */
static __inline__ vu0_q turn(vu0_q a, vu0_q b) {
    vu0_q *pa = &a;
    vu0_q *pb = &b;
    vu0_q out;
    quat_multiply(&out, pa, pb);
    return out;
}

/* 1 when the first distance is the longer one. */
static __inline__ s32 farther(f32 a, f32 b) {
    s32 r = 1;
    if (!(b < a))
        r = 0;
    return (u8)r;
}

/* 1 when the distance is under a third of the range. The statements share a line: a line note between them changes how GCC turns the test into the value. */
static __inline__ s32 third(f32 d, s16 r) {
    s32 n = 1; if (!(d < (f32)r / 3.0f)) n = 0; return (u8)n;
}

/* A random number between two limits, never below the lower. */
static __inline__ f32 roll(f32 lo, f32 hi) {
    f32 r = rand_range_signed(lo, hi);
    return r < lo ? lo : r;
}

static __inline__ s32 first_time(u8 *flags) {
    if ((*flags ^ 1) & 1) {
        *flags |= 1;
        return 1;
    }
    return 0;
}

static __inline__ Hero *target_of(Moby *m) {
    Hero *t = moby_get_guber(m);
    if (t == 0)
        return 0;
    if ((t->uid & guber_uid_type_mask) >> guber_uid_type_shift)
        t = 0;
    return t;
}

static __inline__ f32 heading(vu0_q to, vu0_q from) {
    return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

static __inline__ s32 id_of(s32 index) {
    s32 id = index;
    if (id >= 0) {
        Player *player = hero_pointers[id];
        id = player != 0 ? player->id : -1;
    } else {
        id = -1;
    }
    return id;
}

static __inline__ s32 hits(vu0_q *center, s32 index, Moby *moby, f32 range) {
    s32 count;
    player_mobys_restore_collision_except(id_of(index));
    count = coll_test_sphere(center, range, 0, moby, 0);
    player_mobys_clear_collision();
    return count;
}

/* One more shot of a weapon that hit something, and one that did not; only for the first two players. */
static __inline__ void count_hits(s32 player, s32 kind) {
    if (player < 2) {
        hero_stats[player].f104[kind]++;
    }
}

static __inline__ void count_misses(s32 player, s32 kind) {
    if (player < 2) {
        hero_stats[player].f154[kind]++;
    }
}

static __inline__ vu0_q away(vu0_q from, vu0_q to) {
    return vu0_sub_xyz(to, from);
}

/* Explosion of a player's shot. State 0 picks how far it is from the players' cameras, spawns its smoke, sparks, flashes and debris and shakes
 * the cameras of near players; state 1 grows the blast to its radius (weapon level and team count), hits every moby in it with damage by distance
 * and counts the shot as a hit or a miss; state 2 waits for the timer and state 3 removes it. The spark's vel and the debris' v2 are read before
 * they are set, as on the disc (lqc2 of 0xA0 and 0xC0($sp)): only their w is left. */
void explosive_shot_blast_update(Moby *moby) {
    BlastPvars *shot = moby->pvars;
    Player *hero = shot->owner;
    Player *pl;
    s32 vf15;

    switch (moby->state) {
    case 0:
        moby->state = 1;
        shot->grow_timer = 20;
        shot->f28 = 0.6666667f;
        shot->f2C = 127;
        shot->timer = 40;
        shot->detail = camera_test_sphere(moby->pos, (f32)moby->f32, 0);
        if (shot->detail == 0)
            shot->detail = 1;
        if (shot->detail == 1) {
            s32 i;
            Player *q;
            pl = hero_list;
            for (i = 0, q = pl; i < *hero_count_ptr[0]; i++, q = &pl[i]) {
                if (shot->owner == q) {
                    shot->detail = 3;
                } else if (shot->detail != 3) {
                    if (multiplayer_match_mode[0] == 1 || farther(dist(q->pos, moby->pos), (f32)moby->f32 * 0.5f))
                        shot->detail = 0;
                }
            }
        }
        if (shot->detail == -1) {
            s32 i;
            Player *q;
            pl = hero_list;
            for (i = 0, q = pl; i < *hero_count_ptr[0]; i++, q = &pl[i]) {
                if (shot->owner == q) {
                    shot->detail = 3;
                } else if (shot->detail != 3) {
                    if (third(dist(q->pos, moby->pos), moby->f32)) shot->detail = 0;
                }
            }
        }
        if (shot->detail == 3)
            shot->detail = 1;
        if (shot->f20 != 0 && shot->detail != -1) {
            vu0_q *pos = &moby->pos;
            vu0_q zero4;
            vu0_q r;
            vu0_q out;
            vu0_q vel;
            s32 i0;
            s32 i1;
            s32 i2;
            s32 n;

            f32 angle;
            s32 count;
            s32 color;
            s32 color2;
            s32 c0;
            s32 c1;
            s32 c2;
            s32 c3;

            if (shot->detail == 1 && shot->f48 == 0)
                explosive_shot_blast_effects(moby, pos);
            explosive_shot_burst_spawn(moby, (vu0_q)0, shot->vel);
            n = (shot->detail == 1) ? 7 : 3;
            for (i0 = 0; i0 < n; i0++) {
                vu0_q t;
                vu0_q *mtx = moby->mtx;
                f32 f = rand_range(0.0f, 5.0f);
                t = vu0_add_xyz(moby->pos, vu0_scale_xyz(mtx[0], vu0_float_x(f)));
                f = rand_range(0.0f, 5.0f);
                explosive_shot_blast_throw_dirt(vu0_add_xyz(t, vu0_scale_xyz(mtx[1], vu0_float_x(f))));
            }
            r = quaternion_half_turn_between(&D_002239D0, shot->vel, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F800000, 0)), 1);
            {
                f32 half = rand_angle() * 0.5f;
                out = turn(r, vu0_axis_quat(shot->vel, half));
            }
            shot->f10 = out;
            if (shot->detail == 1)
                blast_near_hero_burst(moby->pos, out, shot->team == 2);
            angle = math_atan2(vec_x(cameras[0].pos) - vec_x(moby->pos), vec_y(cameras[0].pos) - vec_y(moby->pos));
            count = (shot->detail == 1) ? 75 : 25;
            if (shot->f48)
                count = 0;
            for (i1 = 0; i1 < count; i1++) {
                f32 a;
                f32 speed;
                f32 s;
                f32 g;
                s32 life;

                color = 0x3F8080FF;
                color2 = 0x008080FF;
                a = angle_add(angle, rand_range_signed(0.0f, 2.268928f));
                speed = rand_range(18.0f, 27.0f) * (1.0f / 60.0f);
                set(&vel, vu0_set_xyz(vel, from_angle(speed, vu0_call_c60(a, vf15))));
                {
                    f32 z = rand_range(0.0f, 14.0f) * (1.0f / 60.0f);
                    set(&vel, vu0_set_z(vel, vu0_float_x(z)));
                }
                if (shot->team == 2) {
                    color = color_cycle_get(63);
                    color2 = color & 0xFFFFFF;
                }
                s = rand_range(0.8f, 1.2f);
                g = (shot->detail == 1) ? 2.5f : 3.5f;
                life = rand_int(25, 35);
                particle_spawn_trail_type_77(pos, &vel, 30, 0.04f, s, 2.7f, g, color, color2, life, 0);
            }
            c0 = 0xBF204060;
            c1 = 0xC0FFFFFF;
            c2 = 0x46787878;
            c3 = 0x2D787878;
            if (shot->team == 2) {
                c0 = color_cycle_get(191);
                c1 = color_cycle_get(224);
                c2 = color_cycle_get(70);
                c3 = color_cycle_get(45);
            }
            particle_spawn_flat_ring(pos, 0x1C, 23.1f, 0.1f, c0, 2, 1, *(vu0_q *)D_L01_00222B50, 0.0f, 1);
            particle_spawn_flat_ring(pos, 0x1C, 16.5f, 0.1f, c0, 2, -1, *(vu0_q *)D_L01_00222B50, 0.0f, 1);
            particle_spawn_flat_ring(pos, 0x1C, 11.55f, 0.1f, c1, 2, 1, *(vu0_q *)D_L01_00222B50, 0.0f, 1);
            particle_spawn_flat_ring(pos, 0x1C, 8.25f, 0.1f, c1, 2, -1, *(vu0_q *)D_L01_00222B50, 0.0f, 1);
            particle_spawn_shrinking_spark(pos, 0x28, 3.96f, 2.8f, c2, 2, 2, (vu0_q *)D_L01_00222B50, 0, 2, 6, 1);
            particle_spawn_shrinking_spark(pos, 0x28, 7.4800005f, 2.8f, c2, 2, -1, (vu0_q *)D_L01_00222B50, 1, 2, 6, 1);
            particle_spawn_shrinking_spark(pos, 0x28, 8.8f, 6.0f, c3, 2, 1, (vu0_q *)D_L01_00222B50, 1, 2, 6, 1);
            if (shot->detail == 1 && shot->f48 == 0)
                eruptor_light(moby);
            n = (shot->detail == 1) ? 100 : 30;
            for (i2 = 0; i2 < n; i2++) {
                vu0_q v;
                vu0_q v2;
                struct { vu0_q q; } dst;
                vu0_q *mtx = moby->mtx;
                f32 h;
                f32 a;
                f32 speed;
                f32 g;
                s32 color3;
                Part *part;

                h = heading(current_hero->pos, camera_position[0]);
                roll(1.0f, 2.0f);
                up_vector_at(pos, &v, 0);
                v = vu0_resize_copy(v, -0.65f);
                dst.q = vu0_add_xyz(moby->pos, v);
                g = 15.0f;
                if (shot->f48 != 0)
                    g = 7.5f;
                a = angle_add(h, rand_range_signed(0.0f, -6.2831855f));
                speed = g * (1.0f / 60.0f);
                set(&v2, vu0_set_xyz(v2, from_angle(speed, vu0_call_c60(a, vf15))));
                if (shot->f48 != 0) {
                    f32 f = rand_range_signed(0.0f, 1.0f / 24.0f);
                    set(&v2, vu0_add_xyz(v2, vu0_scale_xyz(mtx[2], vu0_float_x(f))));
                }
                color3 = 0x4080FF;
                if (shot->team == 2)
                    color3 = color_cycle_get(0);
                part = particle_type_61_spawn(&dst.q, &v2, rand_int(20, 40), color3, rand_int(-2, -4), 0x70, 0, 0, shot->detail == 1 ? 168000.0f : 294000.0f, shot->detail == 1 ? 252000.02f : 420000.0f, 0.0f);
                if (part != 0)
                    part->f2 = *particle_texture_table[23];
            }
        }
        callback_list_append(&D_00222A98, blast_screen_flash_draw, moby);
        {
            s32 i;
            for (i = 0, pl = hero_pointers[0]; i < 10; pl = hero_pointers[++i]) {
            if (pl != 0 && pl->active != 0 && shot->f48 == 0 && dist(pl->pos, moby->pos) < 15.0f) {
                cameras[pl->ops->player_index(pl)].shake_amplitude = 0.45f;
                cameras[pl->ops->player_index(pl)].shake_frames = 40;
                cameras[pl->ops->player_index(pl)].shake_elapsed = 0;
                cameras[pl->ops->player_index(pl)].f40 = 0.15f;
                cameras[pl->ops->player_index(pl)].f48 = 25;
                cameras[pl->ops->player_index(pl)].shake_elapsed = 0;
            }
            }
        }
        /* fall through */
    case 1: {
        struct { vu0_q q; } src;
        f32 range;
        s32 level;
        s32 count;

        src.q = vu0_resize_copy(shot->direction, (1.0f - (f32)shot->grow_timer / 20.0f) * 10.0f);
        src.q = vu0_add_xyz(src.q, moby->pos);
        range = 7.0f;
        level = alpha_mod_installed_count(shot->owner->inventory, 7, 5);
        if (level > 0) {
            WeaponData w = *(WeaponData *)alpha_mod_def_get_level(5);
            range = w.f[6] * (f32)level + 7.0f;
        }
        if (shot->team != 0)
            range *= 1.25f;
        if (multiplayer_match_mode[0] == 1)
            player_mobys_restore_collision_except(hero->id);
        if (first_time(&moby->flags)) {
            count = hits(&src.q, shot->owner->pad, moby, range);
        } else {
            count = 0;
        }
        {
            s32 i;
            for (i = 0; i < count; i++) {
                Moby *m = sphere_hit_mobys[i];
                vu0_q hitpos;
                vu0_q *at;
                vu0_q dir;
                struct { vu0_q q; } d;
                vu0_q point;
                f32 damage;
                s32 cls;
                s32 level2;

                if (moby_get_damage_vars(m) == 0 && !(sphere_hit_mobys[i]->mode_flags & 0x4000))
                    continue;
                if ((shot->owner == 0 || sphere_hit_mobys[i] == shot->owner->moby) && sphere_hit_mobys[i]->classId != 0x1068)
                    continue;
                if (sphere_hit_mobys[i]->classId == 0xA5A)
                    continue;
                at = &hitpos;
                moby_get_aim_point(sphere_hit_mobys[i], at, 0);
                dir = unit(shot->direction);
                d.q = vu0_sub_xyz(vu0_from_quad(moby->pos), dir);
                cls = sphere_hit_mobys[i]->classId;
                if (cls != 0x1E41) {
                    if (cls != 0x20C4) {
                        if (fabs_asm(vec_z(moby->pos) - vu0_lane_z(*(vu0_q *)&sphere_hit_mobys[i]->pos)) > 4.0f)
                            continue;
                    }
                }
                if (cls != 0x20C4 && cls != 0x2008) {
                    s32 blocked = moby_has_collision(sphere_hit_mobys[i]) != 0;
                    s32 seen = coll_test_line(&d.q, &hitpos, 2, 0, 0) != 0;
                    if (seen && trace_result.moby == sphere_hit_mobys[i]) {
                        seen = 0;
                        hitpos = trace_result.point;
                    }
                    if (!blocked && seen)
                        continue;
                }
                point = unit(away(d.q, hitpos));
                {
                    vu0_q aim = point;
                    if (multiplayer_match_mode[0] == 1 || shot->owner == 0) {
                        damage = weapon_get_distance_damage(hero, 7, range, dist(hitpos, d.q), 0.0f);
                    } else {
                        damage = weapon_get_level_value((s32)shot->owner->inventory, 7, 1, 1);
                    }
                    if (multiplayer_match_mode[0] == 1) {
                        Hero *t = target_of(sphere_hit_mobys[i]);
                        if (t != 0 && t->f2F0 == 0 && vu0_lane_z(sphere_hit_mobys[i]->pos) - vu0_lane_z(moby->pos) > 0.5f)
                            damage *= 0.2f;
                    }
                    if (damage <= 0.0f)
                        continue;
                    if (shot->owner != 0 && shot->f22 == 0)
                        continue;
                    {
                    DamageRecord hit;
                    damage_record_init(&hit, moby, 0x81801, aim, damage);
                    set(&hit.vec, aim);
                    hit.vec = vu0_set_w(hit.vec, vu0_w_bits(0x45AFDF66));
                hit.f18 = 5;
                hit.f20 = 1;
                hit.f19 = ((u8 *)weapon_def_get(7, 0))[0x2F];
                if (multiplayer_match_mode[0] == 1)
                    hit.f19 = 3;
                hit.classId = sphere_hit_mobys[i]->classId;
                hit.f28 = shot->f38;
                if (weapon_get_omega_mod(shot->owner->inventory, 7) == 3)
                    hit.flags |= 0x800000;
                if (weapon_get_omega_mod(shot->owner->inventory, 7) == 7)
                    hit.flags |= 0x80;
                if (weapon_get_omega_mod(shot->owner->inventory, 7) == 8)
                    hit.flags |= 0x40;
                if (weapon_get_omega_mod(shot->owner->inventory, 7) == 6)
                    hit.flags |= 0x100;
                if (weapon_get_omega_mod(shot->owner->inventory, 7) == 5)
                    hit.flags |= 0x400;
                level2 = alpha_mod_installed_count(shot->owner->inventory, 7, 4);
                if (level2 > 0) {
                    hit.flags |= 0x20;
                    hit.f19 += level2;
                    hit.vec = vu0_scale_xyz(hit.vec, vu0_float_x((f32)level2 * damage_bonus_per_mod_l01 + 1.0f));
                }
                if (shot->team != 0)
                    hit.flags |= 0x2000000;
                moby_damage_queue(sphere_hit_mobys[i], &hit);
                }
                }
            }
        }
        {
            s32 mode = multiplayer_match_mode[0];
            if (mode == 1)
                player_mobys_clear_collision();
            if (mode != 1 || multiplayer_match_mode[0] != 1) {
                if (count != 0) {
                    count_hits(shot->owner->pad, 7);
                } else {
                    count_misses(shot->owner->pad, 4);
                }
            }
        }
        if (timer_tick(&shot->grow_timer))
            moby_set_state(moby, 2, -1);
    }
        /* fall through */
    case 2:
        callback_list_append(&D_00222A98, explosive_shot_blast_draw, moby);
        if (timer_tick_byte(&shot->timer))
            moby_set_state(moby, 3, -1);
        break;
    case 3:
        moby_delete(moby);
        break;
    }
}
