/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vector;

typedef struct Moby Moby;

typedef struct ThrownMinePvars ThrownMinePvars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;          /* 0x10 */
    u8 state;           /* 0x20 */
    u8 pad21[3];
    u8 *cls;            /* 0x24 */
    u8 pad28[0xC];
    u16 flags;          /* 0x34 */
    u8 pad36[0x2A];
    s32 tint_color;            /* 0x60 */
    u8 pad64[3];
    u8 explode;         /* 0x67 */
    u8 pad68[8];
    u8 anim[0x28];      /* 0x70 */
    s32 collision;      /* 0x98 */
    s32 f9C;            /* 0x9C */
    u8 padA0[0xC];
    ThrownMinePvars *vars;         /* 0xAC */
    u8 padB0[8];
    s32 parent;         /* 0xB8 */
    s16 cls_id;         /* 0xBC */
    u8 padBE[0x32];
    f32 rotX;           /* 0xF0 */
    f32 rotY;           /* 0xF4 */
    f32 rotZ;           /* 0xF8 */
};

struct ThrownMinePvars {
    u8 pad0[0x40];
    Vector vel;         /* 0x40 */
    u8 pad50[0x30];
    s16 arm_frames;            /* 0x80 */
    u8 pad82[2];
    f32 homing_speed;    /* 0x84 */
    u8 pad88[4];
    Moby *stuck_to;        /* 0x8C */
    u8 pad90[4];
    u8 wet;             /* 0x94 */
    u8 thrown;          /* 0x95 */
    s16 hopState;       /* 0x96 */
    Moby *owner;        /* 0x98 */
    s16 life_timer;     /* 0x9C */
    s16 hopTimer;       /* 0x9E */
    u8 padA0[4];
    s32 wobbleA;        /* 0xA4 */
    s32 wobbleB;        /* 0xA8 */
    s32 sound;          /* 0xAC */
    f32 bounce;         /* 0xB0 */
    f32 bounceAngle;    /* 0xB4 */
    s32 bounceFrame;    /* 0xB8 */
    u8 padBC[4];
    u16 playerIndex;    /* 0xC0 */
    u8 padC2[0x136];
    s32 f1F8;           /* 0x1F8 */
};

typedef struct {
    u8 pad0[0x14];
    u8 *cls;            /* 0x14 */
    u8 pad18[0x25CC - 0x18];
    s32 state;          /* 0x25CC */
    u8 pad25D0[4];
    s32 state_type;          /* 0x25D4 */
    u8 pad25D8[0x266D - 0x25D8];
    u8 camera;          /* 0x266D */
    u8 pad266E[0x2CD0 - 0x266E];
    vu0_q pos;          /* 0x2CD0 */
    u8 pad2CE0[0x2EF0 - 0x2CE0];
    Moby *moby;         /* 0x2EF0 */
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 team10;         /* 0x2F10 */
    s32 team14;         /* 0x2F14 */
} Player;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;         /* 0x18 */
    s32 f1C;            /* 0x1C */
    Vector hit;         /* 0x20 */
    Vector f30;         /* 0x30 */
    Vector normal;      /* 0x40 */
} TraceResult;

/* damage record, 0x40 bytes: two of them are on the stack */
typedef struct {
    vu0_q dir;          /* 0x00 */
    Moby *moby;         /* 0x10 */
    s32 flags;          /* 0x14 */
    u8 b18;
    u8 b19;
    u16 id;             /* 0x1A */
    f32 damage;         /* 0x1C */
    s32 f20;            /* 0x20 */
    s32 f24;
    s32 f28;            /* 0x28 */
    s32 f2C;
} DamageRecord;

typedef struct {
    u8 pad0[0x20];
    f32 shake;          /* 0x20 */
    u8 pad24[4];
    s32 f28;            /* 0x28 */
    s32 f2C;            /* 0x2C */
    u8 pad30[0x440];
} Camera;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0xB];
    Moby *owner;        /* 0x1C */
} SoundSlot;

extern Player *hero_pointers_pal[];
extern TraceResult trace_result;
extern Camera cameras[];
extern u8 thrown_mine_team_lists[];
extern u8 sphere_hit_mobys[];
extern u8 *particle_texture_table[];
extern s32 game_frame_count;
extern s32 guber_uid_type_shift;
extern u32 guber_uid_type_mask;
extern s32 water_tiles;
extern s32 D_L01_002238D8;
extern f32 thrown_mine_damage;
extern f32 thrown_mine_blast_radius;
extern f32 D_L01_00220F8C;

extern void mine_update(Moby *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 weapon_can_damage_moby(s32, Moby *, void *);
extern void moby_damage_queue(Moby *, void *);
extern vu0_q vector_reflect_off_plane(vu0_q, vu0_q);
extern s32 collision_hit_material(void);
extern void water_disturb_surface(s32, s32, s32, f32, f32, f32, f32);
extern u8 *water_ripple_spawn(void *, u8, u8, f32, f32);
extern f32 rand_angle_pal(void);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern s32 rand_below_pal(s32);
extern void particle_spawn_gray_speck(void *, void *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern f32 weapon_get_distance_damage(Player *, s32, f32, f32, f32);
extern void damage_record_init_pal(void *, Moby *, s32, vu0_q, f32);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_approach(f32, f32, f32);
extern f32 func_00476080(void *, f32, f32);
extern s32 moby_pvar_header_word08(Moby *);
extern void platform_move_pose(Moby *, Moby *, vu0_q, f32 *, vu0_q *, f32 *);
extern SoundSlot *sound_from_handle(s16);
extern void sound_stop_handle(s32);
extern u32 *moby_get_guber(Moby *);
extern s32 timer_tick_short(s16 *);
extern s32 sound_is_playing_on_moby_pal(Moby *, s16);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern s32 coll_test_sphere(void *, s32, Moby *, void *, f32);
extern s32 coll_sphere_push(vu0_q *, f32, s32, Moby *);
extern void moby_wobble_pal(Moby *, void *, void *, f32, f32, f32);
extern void moby_damage_queue_list(Moby *, vu0_q, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void particle_type_64_spawn(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern void particle_spawn_over_floor(vu0_q *, void *, f32, f32, u32);
extern s32 func_L01_005981F8(s32, s32, f32);
extern s32 color_swap_channels_pal(s32, s32);
extern void particle_spawn_falling_spark(void *, void *, s32, s32, f32, s32, s32, s32, s32, s32);
extern void moby_1c9e_spawn(Moby *, vu0_q *, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32);
extern void moby_index_list_remove(Moby *, void *);
extern void moby_delete_pal(Moby *);
extern void shadow_blob_add(Moby *, f32, f32);

s16 D_L01_00220F90 = 150;
s16 D_L01_00220F94 = 100;

/* A vector as a quadword. */
#define V(v) (*(vu0_q *)&(v))

/* The xyz dot product of a and b. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    f32 x = vu0_read_x(sum);

    saved[0] = sum;
    return x;
}

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones());

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/*
 * v scaled to a length; a zero vector stays zero. As vu0_resize_own, but vwaitq names the root it waits for: the
 * function never uses the result, and without the name GCC deletes the root. qmtc2 to the test stand on one line,
 * since ps2eeas puts two nops before a vrsqrt that starts a line.
 */
static __inline__ vu0_q resize(vu0_q v, f32 length) {
    vu0_q product, weight, sum, scale;
    vu0_q saved[2];
    s32 bits, word, acc, q;

    weight = vu0_ones();
    product = vu0_mul(v, v);
    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(acc));
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word)); __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum)); saved[0] = sum; __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum)); if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(v) : "h"(q));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(v));
    }
    return v;
}

/* The length of v without its height. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_xy(vu0_mul(v, v));

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* v with a length of one; a zero vector stays zero. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

/* v with a length of one on the ground, z and w kept. */
static __inline__ vu0_q unit_xy(vu0_q v) {
    vu0_unit_xy(&v);
    return v;
}

/* The sine and the cosine of an angle, also kept in a slot. */
#define SIN_COS(angle, s, c) \
    { \
        f32 sc[2]; \
        s32 vf15; \
        vu0_q y, lanes = vu0_call_c60(angle, vf15); \
        s = vec_x(lanes); \
        sc[0] = s; \
        __asm__("prot3w %0, %1" : "=r"(y) : "r"(lanes)); \
        c = vec_x(y); \
        sc[1] = c; \
    }

/* Another w lane for v. */
static __inline__ void set_w(vu0_q *v, vu0_q w) {
    *v = vu0_set_w(*v, w);
}

/* Remembers a bounce: its strength, its direction and the time. */
static __inline__ void start_bounce(f32 *bounce, f32 *angle, s32 *frame, f32 z) {
    f32 a;

    *bounce = fabs_asm(z) * 2.0f;
    a = -2.3561945f;
    if (0.0f < z) {
        a = 0.7853982f;
    }
    *angle = a;
    *frame = game_frame_count;
}

/* Stops the shot's sound. */
static __inline__ void stop_sound(Moby *moby, ThrownMinePvars *vars) {
    SoundSlot *slot;

    slot = sound_from_handle(vars->sound);
    if (slot != 0 && moby == slot->owner && slot->f10 != 0) {
        sound_stop_handle(vars->sound);
        vars->sound = -1;
    }
}

/* Puts the shot back into flight. */
static __inline__ void detach(Moby *moby, ThrownMinePvars *vars) {
    moby->state = 1;
    stop_sound(moby, vars);
    vars->arm_frames = 220;
    V(vars->vel) = vu0_set_z(V(vars->vel), vu0_const_x(0));
}

/* Another z lane for v. */
static __inline__ void set_z(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

/* v = (x, y, z, 0). */
static __inline__ void set_xyz0(vu0_q *v, f32 x, f32 y, f32 z) {
    *v = vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The x, y and z lanes of v; w stays. */
static __inline__ void set_xyz(vu0_q *v, f32 x, f32 y, f32 z) {
    vu0_q r;

    r = vu0_set_xyz(*v, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
    *v = r;
}

/* The damage of a shot, by the distance from the object that was hit. */
static __inline__ f32 shot_damage(Player *player, vu0_q *pos) {
    if (player != 0) {
        return weapon_get_distance_damage(player, 6, 0.35f, length(vu0_sub_xyz(trace_result.moby->pos, *pos)), 0.0f);
    }
    return weapon_get_distance_damage(player, 6, 0.35f, length(vu0_sub_xyz(trace_result.moby->pos, *pos)), 0.0f);
}

static __inline__ void copy(vu0_q *to, vu0_q *from) {
    *to = *from;
}

/* v turned about the z axis by an angle with this sine and cosine. */
static __inline__ vu0_q turn_by(vu0_q v, f32 s, f32 c) {
    f32 x, y, z;
    vu0_q out;

    x = vec_x(v);
    y = vec_y(v);
    z = vec_z(v);
    return vu0_set_xyz(out, vu0_join(vu0_quad_floats(x * c + y * s, y * c - x * s), vu0_z_and_zero(z)));
}

/* Tilts the object towards a surface with this direction. */
static __inline__ void lean(Moby *moby, vu0_q r) {
    f32 step = 0.05235988f;
    f32 x = vec_x(r);
    f32 y = vec_y(r);
    f32 z = vec_z(r);

    moby->rotX = angle_approach(moby->rotX, -math_atan2_pal(sqrt_asm(x * x + z * z), y), step);
    moby->rotY = angle_approach(moby->rotY, math_atan2_pal(z, x), step);
}

/* The same for a normal in the world; the program at 0xC60 writes ACC, which a sum before it uses (vu0_c60_acc). */
#define FACE(moby, normal, acc) \
    { \
        f32 sc[2]; \
        s32 vf15; \
        vu0_lanes_xy(vu0_c60_acc((moby)->rotZ, vf15, acc), sc); \
        lean(moby, turn_by(normal, sc[0], sc[1])); \
    }

/* The camera of a player. */
static __inline__ Camera *camera_of(Player *player) {
    return &cameras[(*(s32 (**)(Player *))(player->cls + 0x4C))(player)];
}

/* Per-tick update of a thrown or lobbed bomb shot: flight, collision, sticking, homing and blast. */
void thrown_mine_update(Moby *moby) {
    ThrownMinePvars *vars = moby->vars;
    Player *player;
    s32 moving;
    DamageRecord damage;
    vu0_q v30;
    vu0_q prev;

    if (!vars->thrown) {
        mine_update(moby);
        return;
    }
    {
        vu0_q xy = vu0_pair_const_q(0, 0);
        vu0_q zw = vu0_pair_const_q(0x3F800000, 0);

        v30 = vu0_join(xy, zw);
    }
    moving = 0;
    if (vars->playerIndex >= 8) {
        goto remove;
    }
    player = hero_pointers_pal[(s16)vars->playerIndex];
    moby->flags &= ~0x100;
    prev = moby->pos;
    if (!(moby->state & 4) && vars->thrown) {
        moby->pos = vu0_add_xyz(prev, V(vars->vel));
    }
    damage.moby = moby;
    damage.flags = 0x81801;
    if (vars->thrown) {
        damage.damage = thrown_mine_damage;
    } else {
        damage.damage = weapon_get_distance_damage(player, 6, 0.35f, length(vu0_sub_xyz(trace_result.moby->pos, moby->pos)), 0.0f);
    }
    damage.f20 = 1;
    damage.dir = V(vars->vel);
    damage.dir = unit_xy(damage.dir);
    damage.dir = vu0_set_z(damage.dir, vu0_const_x(0x3F800000));
    damage.b18 = 2;
    damage.b19 = 3;
    damage.id = moby->cls_id;
    set_w(&damage.dir, vu0_w_bits(0x45AFDF66));
    if (vars->thrown) {
        damage.f28 = vars->bounceFrame;
    }

    if (!(moby->state & 4) && coll_test_line(&prev, &moby->pos, 0x1000, moby, 0)) {
        if (moby->parent == (s32)trace_result.moby && vars->thrown) {
            return;
        }
        if (weapon_can_damage_moby(player->team14, trace_result.moby, 0)) {
            moby_damage_queue(trace_result.moby, &damage);
        }
        if (vars->thrown) {
            moby->explode = 1;
            moby->pos = V(trace_result.hit);
            resize(vector_reflect_off_plane(V(vars->vel), V(trace_result.normal)), 0.0400000028f);
            v30 = unit(V(trace_result.normal));
        }
        if (vars->wet == 0 && collision_hit_material() == 0 && vu0_lane_z(V(vars->vel)) < 0.0f) {
            vu0_q splash;
            vu0_q dir;
            u8 *fx;
            s32 i;

            water_disturb_surface(water_tiles, D_L01_002238D8, 1, vec_x(moby->pos), vec_y(moby->pos), 0.5f, -0.35f);
            V(vars->vel) = vu0_zero();
            vars->wet = 1;
            V(vars->vel) = vu0_set_z(V(vars->vel), vu0_const_x(0xBCF5C290));
            splash = moby->pos;
            splash = vu0_copy_z(splash, V(trace_result.hit));
            fx = water_ripple_spawn(&splash, 3, 0, 2.0f, 1.025f);
            if (fx != 0) {
                fx[0x23] = 0x70;
            }
            for (i = 0; i < 16; i++) {
                f32 ang = rand_angle_pal();
                f32 r = rand_range_pal(0.0f, 0.0600000024f);
                f32 s, c;
                f32 x, y, z;

                SIN_COS(ang, s, c)
                y = s * r;
                x = c * r;
                z = rand_range_pal(0.0600000024f, 0.13000001f);
                dir = vu0_pack(vu0_xy_floats(x, y), vu0_z_float(z));
                {
                    s32 n = rand_int_pal(0x5A, 0x78);
                    particle_spawn_gray_speck(&splash, &dir, rand_below_pal(2), n);
                }
            }
        } else if (vars->wet != 0 || collision_hit_material() != 0) {
            if (trace_result.moby != 0
                && weapon_can_damage_moby(player->team14, trace_result.moby, 0)
                && trace_result.moby->cls_id != moby->cls_id
                && player != 0
                && trace_result.moby != player->moby
                && trace_result.moby != (Moby *)moby->parent) {
                moby->explode = 1;
                if (moby->state != 1) {
                    f32 h;

                    moby->pos = V(trace_result.hit);
                    h = collision_ground_height(moby->pos, 0, 0, 0.5f, 32.0f);
                    moby->pos = vu0_set_z(moby->pos, vu0_float_x(h));
                }
            } else if (trace_result.moby != 0 && trace_result.moby->cls_id == moby->cls_id) {
                V(trace_result.normal) = vu0_sub_xyz(moby->pos, trace_result.moby->pos);
                if (vars->vel.z < -0.196000025f) {
                    moby->explode = 1;
                    moby->pos = V(trace_result.hit);
                    resize(vector_reflect_off_plane(V(vars->vel), V(trace_result.normal)), 0.0400000028f);
                    v30 = unit(V(trace_result.normal));
                } else {
                    vu0_q push;

                    moby->pos = V(trace_result.hit);
                    push = vu0_resize_copy(V(trace_result.normal), 0.00388000021f);
                    moby->pos = vu0_add_xyz(moby->pos, push);
                    V(vars->vel) = vector_reflect_off_plane(V(vars->vel), V(trace_result.normal));
                    V(vars->vel) = vu0_scale_xyz(V(vars->vel), vu0_const_x(0x3ECCCCCD));
                    {
                        vu0_q n = unit(V(trace_result.normal));
                        s32 acc;
                        {
                            vu0_q saved[2];
                            vu0_q sum = vu0_sum_acc(vu0_mul(n, v30), vu0_ones(), acc);

                            saved[0] = sum;
                        }
                        FACE(moby, V(trace_result.normal), acc)
                    }
                }
            } else if ((trace_result.moby != 0 && player != 0
                        && trace_result.moby != player->moby
                        && trace_result.moby != (Moby *)moby->parent)
                       || trace_result.f1C > 0) {
                if (vars->wet != 0 || collision_hit_material() == 0 || vu0_lane_z(V(vars->vel)) < -0.196000025f) {
                    moby->explode = 1;
                    moby->pos = V(trace_result.hit);
                    resize(vector_reflect_off_plane(V(vars->vel), V(trace_result.normal)), 0.0400000028f);
                    v30 = unit(V(trace_result.normal));
                } else {
                    vu0_q old;
                    vu0_q push;
                    vu0_q n;
                    vu0_q normal;

                    if (trace_result.moby != 0) {
                        moving = moby_pvar_header_word08(trace_result.moby);
                    }
                    moby->pos = V(trace_result.hit);
                    push = vu0_resize_copy(V(trace_result.normal), 0.00388000021f);
                    moby->pos = vu0_add_xyz(moby->pos, push);
                    old = V(vars->vel);
                    V(vars->vel) = vector_reflect_off_plane(V(vars->vel), V(trace_result.normal));
                    V(vars->vel) = vu0_scale_xyz(V(vars->vel), vu0_const_x(0x3F19999A));
                    V(vars->vel) = vu0_scale_z(V(vars->vel), vu0_const_x(0x3F000000));
                    if (vars->bounce == 0.0f) {
                        start_bounce(&vars->bounce, &vars->bounceAngle, &vars->bounceFrame, vec_z(old));
                    }
                    n = unit(V(trace_result.normal));
                    if (dot(n, v30) > 0.707f && vec_z(old) < 0.0f) {
                        f32 h = collision_ground_height(moby->pos, 0, 0, 0.5f, 32.0f);
                        moby->pos = vu0_max_z(moby->pos, vu0_float_x(h));
                        V(vars->vel) = vu0_scale_z(V(vars->vel), vu0_const_x(0xBF800000));
                        if (length(V(vars->vel)) < 0.0100000007f
                            || moving != 0) {
                            qzero(&vars->vel);
                            moby->state |= 4;
                            moby->collision = *(s32 *)(moby->cls + 0x10);
                            moby->f9C = 0;
                            if (trace_result.moby != 0 && moving != 0) {
                                vars->stuck_to = trace_result.moby;
                            }
                        }
                    }
                    /* retail turns a vector here that is never set on this path */
                    {
                        s32 acc;

                        FACE(moby, normal, acc)
                    }
                }
            }
        }
    } else if (moby->state & 4) {
        f32 h;
        s32 gone;

        func_00476080(moby->anim, *(f32 *)(moby->cls + 0x24) * 1.25f, *(f32 *)(moby->cls + 0x24) * 0.05f);
        h = collision_ground_height(moby->pos, 0, 0, 0.5f, 32.0f);
        if (vars->stuck_to != 0) {
            Moby *o = vars->stuck_to;

            if (o->state == 0xFE || vars->stuck_to->state == 0xFD) {
                moby->explode = 1;
                vars->stuck_to = 0;
            } else if (trace_result.moby != 0) {
                moving = moby_pvar_header_word08(trace_result.moby);
                if (moving != 0) {
                    platform_move_pose(moby, vars->stuck_to, moby->pos, &moby->rotX, &moby->pos, &moby->rotX);
                }
            }
            if (moving == 0) {
                detach(moby, vars);
                vars->stuck_to = 0;
            }
        } else if (!(moby->state & 0x10)) {
            if (vec_z(moby->pos) - h < 0.0160000008f) {
                moby->pos = vu0_set_z(moby->pos, vu0_float_x(h));
                vars->arm_frames = 0;
                if (trace_result.moby != 0 && moby_pvar_header_word08(trace_result.moby) != 0) {
                    vars->stuck_to = trace_result.moby;
                }
            } else {
                detach(moby, vars);
            }
        }

        gone = 0;
        if (vars->owner != 0) {
            u32 *r = moby_get_guber(vars->owner);
            Player *q = 0;
            if (r != 0 && ((r[0] & guber_uid_type_mask) >> guber_uid_type_shift) == 0) {
                q = (Player *)r;
            }
            if (q != 0 && (q->state_type == 0x14 || q->state == 0x7A)) {
                gone = 1;
            }
        }
        if (vars->owner == 0 || vars->owner->state == 0xFE || vars->owner->state == 0xFD || gone != 0
            || !(vars->owner->flags & 0x1000)) {
            if (moby->state & 0x10) {
                moby->state = 1;
                stop_sound(moby, vars);
                moby->tint_color = vars->f1F8;
                vars->arm_frames = 220;
                V(vars->vel) = vu0_set_z(V(vars->vel), vu0_const_x(0));
                vars->owner = 0;
            }
        }
        if (vars->owner != 0 && (moby->state & 0x10)) {
            DamageRecord homing;
            vu0_q to;
            vu0_q t, v, w;
            f32 amount;

            if (sound_is_playing_on_moby_pal(moby, vars->sound) == 0) {
                vars->sound = sound_play_moby_pal(1, 4, moby);
            }
            vars->homing_speed += 0.0160000008f;
            if (vars->homing_speed > 0.480000019f) {
                vars->homing_speed = 0.480000019f;
            }
            if (vars->hopState == 1) {
                moby->pos = vu0_add_z(moby->pos, vu0_const_x(0x3D75C290));
                if (timer_tick_short(&vars->hopTimer)) {
                    vars->hopTimer = 6;
                    vars->hopState = 2;
                }
            } else if (vars->hopState == 2) {
                moby->pos = vu0_sub_z(moby->pos, vu0_const_x(0x3D75C290));
                if (timer_tick_short(&vars->hopTimer)) {
                    vars->hopState = 0;
                }
            }
            v = vu0_resize_own(vu0_sub_xyz(vars->owner->pos, moby->pos), vars->homing_speed);
            to = v;
            w = vu0_add_xyz(moby->pos, v);
            copy(&v, &w);
            moby->pos = v;
            amount = shot_damage(player, &moby->pos);
            damage_record_init_pal(&homing, moby, 0x1801, to, amount);
            if (vars->thrown) {
                homing.b19 = 3;
            }
            t = moby->pos;
            t = vu0_add_z(t, vu0_const_x(0x3EB33333));
            if (coll_test_sphere(&t, 0x1000, moby, &homing, 0.35f) && trace_result.moby != 0
                && (trace_result.moby->flags & 0x1000)
                && trace_result.moby->cls_id != 0x363 && trace_result.moby->cls_id != 0x1099
                && trace_result.moby->cls_id != 0x458 && trace_result.moby->cls_id != 0x365
                && trace_result.moby->cls_id != 0x367) {
                moby->explode = 1;
            }
            t = moby->pos;
            t = vu0_add_z(t, vu0_const_x(0x3EE66666));
            if (coll_sphere_push(&t, 0.45f, 0, moby)) {
                moby->pos = vu0_add_xyz(moby->pos, vu0_sub_xyz(V(trace_result.f30), t));
            }
            if (timer_tick_short(&vars->life_timer)) {
                moby->explode = 1;
            }
            sound_play_moby_pal(1, 0, moby);
        }
        moby_wobble_pal(moby, &vars->wobbleA, &vars->wobbleB, 0.5235988f, 0.0104719764f, 0.00593411969f);
        if (moby->state & 4) {
            V(vars->vel) = vu0_sub_xyz(moby->pos, prev);
        }
    }

    if (moby->explode != 0 && player != 0) {
        f32 dist;
        f32 amount;

        dist = length_xy(vu0_sub_xyz(moby->pos, player->pos));
        if (vars->wet == 0) {
            f32 radius;
            s32 r;

            radius = 2.0f;
            if (vars->thrown) {
                radius = thrown_mine_blast_radius;
            }
            r = coll_test_sphere(&moby->pos, 0x1000, moby, 0, radius);
            amount = shot_damage(player, &moby->pos);
            moby_damage_queue_list(moby, moby->pos, sphere_hit_mobys, r, vars->thrown ? moby->parent : 0, 0x80801, 4, 3, -1,
                              vars->thrown ? thrown_mine_damage : amount, 0.25f, 1.5f);
        }
        if (vars->wet != 0) {
            vu0_q up;
            vu0_q vel;
            vu0_q q;
            vu0_q w;
            vu0_q start;
            vu0_q vel2;
            vu0_q ringPos;
            vu0_q ringVel;
            vu0_q gz;
            f32 h;
            s32 i;
            s32 j;
            s32 k;
            s32 b;
            s32 g;
            s32 r;

            up = vu0_add_z(moby->pos, vu0_const_x(0x40600000));
            h = collision_ground_height(up, 0, 0, 0.5f, 32.0f);
            for (i = 0; i < 150; i++) {
                f32 x = rand_range_pal(-1.0f, 1.0f);
                f32 y = rand_range_pal(-1.0f, 1.0f);
                f32 z = rand_range_pal(-0.5f, -2.0f);
                set_xyz0(&vel, x, y, z);
                vel = vu0_resize_at(&vel, rand_range_pal(0.0800000057f, 0.160000011f));
                particle_spawn_over_floor(&moby->pos, &vel, rand_range_pal(0.05f, 0.1f) * 210000.0f, h, 0x88A0A0A0);
            }
            r = 0x60;
            g = 0x60;
            b = 0x7F;
            gz = vu0_float_x(h);
            for (j = 0; j < 150; j++) {
                f32 x = rand_range_pal(-0.0150000006f, 0.0150000006f);
                f32 y = rand_range_pal(-0.0150000006f, 0.0150000006f);
                f32 z = rand_range_pal(0.0800000057f, 0.320000023f);
                f32 rr, rx, ry;
                f32 ang;
                f32 s, c;

                set_xyz0(&q, x, y, z);
                rr = rand_range_pal(0.0f, 0.35f);
                ang = rand_angle_pal();
                SIN_COS(ang, s, c)
                ry = s * rr;
                rx = c * rr;
                w = vu0_set_xyz(w, vu0_pack(vu0_pair_floats(rx, ry), vu0_pair_const(0, 0)));
                w = vu0_add_xyz(w, moby->pos);
                w = vu0_set_z(w, vu0_float_x(h + 0.5f));
                q = vu0_sub_z(q, vu0_float_x(rr * 0.0200000014f * 8.0f));
                particle_type_64_spawn(&w, &q, 0, rand_range_pal(0.35f, 1.25f), h, 0.00800000038f, (0x16 << 24) | (b << 16) | (g << 8) | r, (b << 16) | (g << 8) | r, 1);
            }
            for (k = 0; k < 20; k++) {
                s32 ca;
                s32 cb;
                f32 x, y, z;
                f32 gspeed;
                f32 life;
                s32 n;

                ca = func_L01_005981F8(0x7F000000, (0x7F << 24) | (b << 16) | (g << 8) | r, rand_range_pal(0.25f, 1.0f));
                cb = func_L01_005981F8(0, ((b / 2) << 16) | ((g / 2) << 8) | (r / 2), rand_range_pal(0.5f, 1.0f));
                x = rand_range_pal(-3.0f, 3.0f);
                y = rand_range_pal(-3.0f, 3.0f);
                z = rand_range_pal(0.0800000057f, 0.280000031f);
                set_xyz(&start, x, y, z);
                start = vu0_resize_at(&start, rand_range_pal(1.5f, 3.0f) * 0.0200000014f);
                gspeed = rand_range_pal(3.0f, 6.0f) * 0.0200000014f;
                ringPos = moby->pos;
                ringPos = vu0_set_z(ringPos, gz);
                set_z(&start, gspeed);
                ca = color_swap_channels_pal(ca, 0);
                cb = color_swap_channels_pal(cb, 0);
                life = rand_range_pal(31500.002f, 52500.0f);
                n = rand_int_pal(0x4B, 0x7D);
                particle_spawn_falling_spark(&ringPos, &start, ca, cb, life, n, 1, *particle_texture_table[11], -1, 0);
            }
        } else {
            moby_1c9e_spawn(moby, &moby->pos, vars->thrown ? D_L01_00220F8C : 1.0f, 2.0f, 0.0f, 1.0f, 0, 1.4f, 0x7F,
                              0x30, D_L01_00220F90, D_L01_00220F94, 0);
        }
        moby->explode = 0;
        sound_play_moby_pal(2, 0, moby);
        if (player != 0 && player->camera != 0) {
            Camera *e;

            e = &cameras[(*(s32 (**)(Player *))(player->cls + 0x4C))(player)];
            if (dist < 8.0f) {
                e->shake = 0.55f - dist * 0.0225f;
            } else {
                e->shake = 0.100000024f;
            }
            camera_of(player)->f28 = 0x36;
            camera_of(player)->f2C = 0;
        }
        moby_index_list_remove(moby, thrown_mine_team_lists + player->team10 * 128);
remove:
        moby_delete_pal(moby);
    } else {
        shadow_blob_add(moby, 0.25f, 0.0f);
    }
}
