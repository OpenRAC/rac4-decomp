/* cflags: @divpad -mvu0-use-vf0-vf6 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Hero *);
} HeroMethods;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *methods;
    u8 pad18[0x266D - 0x18];
    u8 is_local;
    u8 pad266E[0x26E4 - 0x266E];
    u8 *inventory;
    u8 pad26E8[0x2CD0 - 0x26E8];
    vu0_q view_camera_position;
    u8 pad2CE0[0x2F10 - 0x2CE0];
    s32 player_index;
    s32 team;
};

typedef struct {
    u8 pad0[0x30];
    s32 f30;
    u8 pad34[0x40 - 0x34];
    vu0_q velocity;
    u8 pad50[0x60 - 0x50];
    vu0_q up;
    u8 pad70[4];
    s32 f74;
    u8 pad78[0x82 - 0x78];
    s16 f82;
    u8 pad84[0x94 - 0x84];
    u8 f94;
    u8 f95;
    u8 pad96[0xC0 - 0x96];
    s16 owner_index;
    s16 fC2;
    u8 padC4;
    u8 fC5;
    s16 fC6;
    u8 padC8[0xD4 - 0xC8];
    f32 damage;
    f32 splash_damage;
    u8 padDC[0xE0 - 0xDC];
    s32 damage_flags;
    u8 padE4[0x1FC - 0xE4];
    s32 f1FC;
    s32 child_depth;
} MineVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 f20;
    u8 pad21[2];
    u8 alpha;
    u8 pad24[0x34 - 0x24];
    u16 mode_flags;
    u16 f36;
    u8 pad38[0x67 - 0x38];
    u8 f67;
    u8 pad68[0x70 - 0x68];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    MineVars *vars;
    u8 padB0[0xB8 - 0xB0];
    Moby *parent;
    u16 class_id;
};

typedef struct {
    vu0_q direction;
    Moby *source_moby;
    s32 f14;
    u8 f18;
    u8 f19;
    u16 f1A;
    f32 amount;
    s32 f20;
    u8 pad24[4];
    s32 f28;
} DamageRecord;

typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1C[0x26 - 0x1C];
    s16 f26;
    f32 f28;
    f32 f2C;
    u8 pad30[0x38 - 0x30];
} WeaponInfo;

typedef struct {
    u8 pad0[0x2F];
    u8 f2F;
} LevelInfo;

typedef struct {
    u8 pad0[0x104];
    s32 f104[20];
    s32 f154[20];
    u8 pad1A4[0x2A0 - 0x1A4];
} Stats;

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    f32 f2C;
    u8 pad30[0x470 - 0x30];
} Camera;

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x218 - 0xC];
    s32 f218;
    u8 pad21C[0x258 - 0x21C];
    s32 f258;
    u8 pad25C[0x7F8 - 0x25C];
    u8 f7F8;
} Session;

/* What the other players are told about the explosion. */
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    u8 f18;
} MineExplodeMessage;

typedef struct {
    s16 indices[64];
} List;

extern Session online_session_state_pal;
extern Stats hero_stats[];
extern s32 mine_dme_message_type[];
extern s32 is_online_game;
extern s32 object_id_none;
extern f32 mine_damage_scale_per_extra;
extern s32 D_002214F0;
extern Camera cameras[];
extern Moby *found_mobys[];
extern List mine_lists[];

extern void mine_spawn_explosion_debris(Moby *, vu0_q, vu0_q);
extern void mine_delete(Moby *);
extern void mine_throw(vu0_q *, Moby *, vu0_q *);
extern Moby *mine_spawn(Moby *, Hero *, vu0_q *, vu0_q *, s32, u32);
extern s32 mine_find_ground_point(Moby *, vu0_q *, vu0_q *);
extern void mine_water_burst(Moby *);
extern Moby *effect_ricochet_spawn(vu0_q, vu0_q, vu0_q, Hero *, s32, f32, s32);
extern void moby_timed_attachment_update(Moby *, MineVars *, s16, s32, s32);
extern u8 *func_00429F80(Moby *, Hero *, MineVars *, s32, s32);
extern void volley_fire(Moby *, s32, vu0_q, s32, s32, s32, s32, f32, f32);
extern s32 coll_sphere_mobys(vu0_q *, f32, s32, Moby *, s32);
extern f32 rand_range_pal(f32, f32);
extern void moby_damage_queue(Moby *, DamageRecord *);
extern void moby_index_list_remove(Moby *, s16 *);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern s32 weapon_get_level_pal(u8 *, s32);
extern f32 weapon_level_stat(s32, s32, s32, s32);
extern LevelInfo *weapon_def_get_pal(s32, s32);
extern WeaponInfo *alpha_mod_def_get(s32);
extern WeaponInfo *omega_mod_def_get(s32);
extern s32 alpha_mod_installed_count(u8 *, s32, s32);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The upward axis. */
static __inline__ vu0_q up_axis(void) {
    vu0_q r[1];

    r[0] = vu0_rotated_axis();
    return r[0];
}

/* Distance between two points. */
static __inline__ f32 distance(vu0_q from, vu0_q to) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(to, from);
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(way, way), vu0_ones(), acc), saved));
}

/* Distance between two points on the ground. */
static __inline__ f32 distance_flat(vu0_q from, vu0_q to) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(to, from);

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(way, way)), saved));
}

static __inline__ void count_hit(Hero *hero, s32 weapon) {
    s32 idx = hero->player_index;

    if (idx < 2) {
        hero_stats[idx].f104[weapon]++;
    }
}

static __inline__ void count_miss(Hero *hero, s32 weapon) {
    s32 idx = hero->player_index;

    if (idx < 2) {
        hero_stats[idx].f154[weapon]++;
    }
}

/* A coordinate in 1/64 of a unit, kept inside the level. */
static __inline__ s32 packed(f32 v) {
    u16 r[3];
    s32 n;

    v = v > 1024.0f ? 1024.0f : v;
    v = v < 0.0f ? 0.0f : v;
    n = (u16)(s32)(v * 64.0f);
    r[0] = n;
    return n;
}

/* One part of a value that is divided into equal parts. */
static __inline__ f32 part_of(f32 whole, s32 parts) {
    return whole / (f32)parts;
}

/* The scaled cross product of a vector and an axis. */
static __inline__ vu0_q right_of(vu0_q v, const vu0_q *axis) {
    vu0_q b = *axis;

    return vu0_cross_xyz(b, v, b);
}

static __inline__ vu0_q over(const vu0_q *axis, vu0_q v) {
    return vu0_cross_xyz(v, *axis, v);
}

/* The push of the explosion: mostly up, or mostly forward. */
static __inline__ void push4(vu0_q *out, vu0_q up, vu0_q forward) {
    if (is_online_game == 0) {
        up = vu0_scale_lit(up, 0.75f);
        *out = vu0_add_apart_xyz(up, vu0_scale_lit(forward, 0.25f));
    } else {
        up = vu0_scale_lit(up, 0.25f);
        *out = vu0_add_apart_xyz(up, vu0_scale_lit(forward, 1.5f));
    }
}

/* Hurts everything near the explosion, harder the closer it is to the middle. */
static __inline__ void hurt_near(Moby *moby, Hero *hero, MineVars *vars) {
    DamageRecord damage;
    vu0_q forward;
    f32 radius, power;
    s32 level, extra, count, i;

    power = vars->damage;
    if (hero) {
        level = weapon_def_get_pal(6, 0)->f2F;
    } else {
        power = weapon_level_stat(6, 0, 0, 1);
        level = 0;
    }
    damage.source_moby = moby;
    damage.f14 = vars->damage_flags | 0x80801;
    damage.amount = power;
    damage.f20 = 1;
    damage.f18 = 4;
    damage.f19 = level;
    if (is_online_game == 1) {
        damage.f19 = 3;
    }
    damage.f28 = -1;
    damage.f1A = moby->class_id;
    if (vars->f82 == -1) {
        forward = vars->up;
        forward = unit_of(forward);
    } else {
        forward = up_axis();
    }
    radius = 6.0f;
    if (hero) {
        s32 wide = alpha_mod_installed_count(hero->inventory, 6, 5);

        if (wide > 0) {
            WeaponInfo info = *alpha_mod_def_get(5);

            radius += info.f18 * (f32)wide;
        }
        if (is_online_game == 1) {
            player_mobys_restore_collision_except(hero->team);
        }
        extra = alpha_mod_installed_count(hero->inventory, 6, 4);
    } else {
        extra = 0;
    }
    if (extra > 0) {
        damage.f14 |= 0x20;
        damage.f19 += extra;
    }
    if (vars->fC5 != 0) {
        radius = part_of(radius, 5);
    }
    count = coll_sphere_mobys(&moby->position, radius, 0x1000, moby, 0);

    for (i = 0; i < count; i++) {
        vu0_q away, side;

        away = unit_of(vu0_sub_xyz(found_mobys[i]->position, moby->position));
        side = unit_of(right_of(away, &forward));
        away = unit_of(over(&forward, side));
        push4(&damage.direction, away, forward);
        damage.direction = vu0_set_w(damage.direction, vu0_w_bits(0x45AFDF66));
        damage.direction = vu0_scale_xyz(damage.direction, vu0_float_x((f32)extra * mine_damage_scale_per_extra + 1.0f));
        if (is_online_game == 1) {
            if (hero) {
                f32 from = 3.0f;
                f32 reach = radius;
                f32 far = distance(moby->position, found_mobys[i]->position);

                reach -= from;
                far -= from;
                if (far < 0.0f) {
                    far = 0.0f;
                }
                damage.amount = vars->splash_damage + (reach - far) / reach * (vars->damage - vars->splash_damage);
            } else {
                damage.amount = weapon_level_stat(6, 0, 0, 1);
            }
        }
        if (damage.amount > 0.0f) {
            moby_damage_queue(found_mobys[i], &damage);
        }
    }
    if (is_online_game != 1 && hero) {
        if (count) {
            count_hit(hero, 6);
        } else {
            count_miss(hero, 6);
        }
    }
}

/* The camera of a hero. */
static __inline__ Camera *camera_of(Hero *hero) {
    return &cameras[hero->methods->f4C(hero)];
}

/* Shakes the camera of the hero who threw it, when he is near. */
static __inline__ void shake(Moby *moby, Hero *hero) {
    f32 far = distance_flat(hero->view_camera_position, moby->position);

    if (far <= 20.0f && hero->is_local) {
        camera_of(hero)->f20 = far < 8.0f ? 0.55f - far * 0.0225f : 0.100000024f;
        camera_of(hero)->f28 = 0x36;
        camera_of(hero)->f2C = 0.0f;
    }
}

/* True while messages are held back. */
static __inline__ s32 is_held(void) {
    return online_session_state_pal.f258;
}

/* Sends a message to every other player. */
static __inline__ void broadcast(const void *packet, s32 size) {
    if (!is_held()) {
        dme_send_app(online_session_state_pal.f7F8 | 0x40, online_session_state_pal.f8, -1, mine_dme_message_type[0], size, (void *)packet);
    }
}

/* Tells the other players about the explosion. */
static __inline__ void send(Moby *moby, Hero *hero, MineVars *vars, u8 mode) {
    MineExplodeMessage packet;
    vu0_q position;
    s32 x, y, z;

    packet.f18 = 0xE;
    packet.f14 = (hero->player_index << 16) | vars->fC2;
    packet.fC = 0x10;
    if (mode == 1) {
        packet.fC = 0x50;
    }
    position = moby->position;
    x = packed(vec_x(position));
    y = packed(vec_y(position));
    z = packed(vec_z(position));
    packet.f10 = object_id_none;
    packet.f8 = online_session_state_pal.f218;
    packet.f0 = x;
    packet.f2 = y;
    packet.f4 = z;
    broadcast(&packet, 0x1C);
}

/* Blows up a thrown mine: a second one may jump out of it, everything near is hurt, then come
   the flash or the water splash, the extra shots of its kind, the camera shake and, unless mode
   is 2, the message to the other players. */
void func_00415F40__pal(Moby *moby, Hero *hero, u8 mode) {
    MineVars *vars = moby->vars;
    vu0_q ground, up, forward;

    if (mode == 0 && vars->f1FC != 0 && vars->child_depth < 2 && D_002214F0 >= 0x15) {
        vu0_q velocity;
        Moby *child;
        f32 x = rand_range_pal(-8.0f, 8.0f) * 0.020000001f;
        f32 y = rand_range_pal(-8.0f, 8.0f) * 0.020000001f;
        f32 z = rand_range_pal(3.0f, 8.0f) * 0.020000001f;

        velocity = vu0_pack(vu0_xy_floats(x, y), vu0_z_float(z));
        child = mine_spawn(moby->parent, hero, &moby->position, &velocity, 1, 0xFFFFFFFF);
        if (child != 0) {
            MineVars *child_vars = child->vars;

            if (vars->child_depth != 0) {
                child_vars->child_depth = vars->child_depth + 1;
            } else {
                child_vars->child_depth = 1;
            }
            child_vars->owner_index = vars->owner_index;
            child_vars->fC6 = vars->fC6;
            child->alpha = 0x30;
            child->scale *= 2.0f - (f32)vars->child_depth * 0.5f;
            child->mode_flags |= 0x200;
            child->f36 |= 8;
            child_vars->f1FC = 1;
            mine_throw(&moby->position, child, &velocity);
        }
    }
    if (vars->f94 == 0) {
        if (vars->f30 == 0) {
            hurt_near(moby, hero, vars);
        }
    }
    if (is_online_game == 1) {
        player_mobys_clear_collision();
    }
    mine_find_ground_point(moby, &ground, &moby->position);
    if (vars->f94 != 0) {
        mine_water_burst(moby);
    } else {
        if (vars->f82 == -1) {
            forward = unit_of(vars->up);
        }
        {
            u64 xy = vu0_pair_const(0, 0);
            u64 zw = vu0_pair_const(0x3F800000, 0);

            up = vu0_pack(xy, zw);
        }
        if (hero && vars->fC6 == 0x10) {
            WeaponInfo info = *omega_mod_def_get(4);
            s32 level = weapon_get_level_pal(hero->inventory, 6);
            f32 power;

            if (level < 10) {
                power = info.f2C * (f32)(level + 1);
            } else {
                power = info.f2C * 10.0f + (f32)(level - 9) * info.f2C * 0.111111f;
            }
            volley_fire(moby, info.f28, 0, 0x800, info.f26 - (info.f26 >> 2), info.f26 + (info.f26 >> 2), 6, 0.20000002f, power);
        }
        if (hero && vars->fC6 == 2) {
            s32 level = weapon_get_level_pal(hero->inventory, 6);
            f32 power;

            if (level < 10) {
                power = (f32)(level + 1) * 3.0f;
            } else {
                power = (f32)(level - 9) * 0.333333f + 30.0f;
            }
            if (is_online_game == 1) {
                power = 10.0f;
            }
            effect_ricochet_spawn(moby->position, vars->velocity, vars->up, hero, vars->f74, power, 6);
        } else if (hero && vars->fC6 == 4) {
            moby_timed_attachment_update(moby, vars, -1, 0x10, 0);
            func_00429F80(moby, hero, vars, 6, vars->f30 != 0);
        } else if (fabsf(vu0_lane_z(moby->position) - vu0_lane_z(ground)) < 2.0f) {
            mine_spawn_explosion_debris(moby, 0, up);
        } else if (vars->f95 == 0) {
            mine_spawn_explosion_debris(moby, 0, up);
        }
    }
    moby->f67 = 0;
    sound_play_moby_pal(2, 0, moby);
    if (hero) {
        shake(moby, hero);
    }
    if (mode != 2 && hero) {
        send(moby, hero, vars, mode);
    }
    moby->scale *= 1.75f;
    moby_break_into_pieces(moby, 3, 0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
    if (hero) {
        moby_index_list_remove(moby, mine_lists[hero->player_index].indices);
    } else if (vars->owner_index >= 0 && vars->owner_index < 10) {
        moby_index_list_remove(moby, mine_lists[vars->owner_index].indices);
    }
    mine_delete(moby);
}
