/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Player Player;
typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x1C];
    s32 (*f1C)(Player *, s32);
    u8 pad20[0x3C - 0x20];
    void (*f3C)(Player *, s32, s32, s32, s32);
    u8 pad40[0x4C - 0x40];
    s32 (*f4C)(Player *);
    u8 pad50[0x58 - 0x50];
    s32 (*f58)(Player *, s32);
} Methods;

struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0x2C - 0x20];
    u8 f2C;
    u8 pad2D[0x34 - 0x2D];
    u16 f34;
    u8 pad36[0x67 - 0x36];
    u8 f67;
    u8 pad68[2];
    s16 f6A;
    u8 pad6C[0x98 - 0x6C];
    s32 f98;
    u8 pad9C[0xB8 - 0x9C];
    Moby *parent;
    s16 cls;
};

struct Player {
    s32 f0;
    u8 pad4[0x14 - 0x4];
    Methods *vt;
    u8 pad18[0x3E8 - 0x18];
    s32 f3E8;
    u8 pad3EC[0x2662 - 0x3EC];
    u8 f2662;
    u8 pad2663[0x266D - 0x2663];
    u8 f266D;
    u8 pad266E[0x2EF0 - 0x266E];
    Moby *f2EF0;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    s32 f2F00;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 f2F10;
    u8 pad2F14[0x2F4C - 0x2F14];
    Moby *f2F4C;
    s32 f2F50;
    u8 pad2F54[0x2FEA - 0x2F54];
    u8 f2FEA;
};

typedef struct {
    u8 pad00[0x20];
    Moby *attacker;
    u8 pad24[5];
    u8 f29;
    u8 pad2A[0x3C - 0x2A];
    Moby *moby;
} Hit;

typedef struct {
    u8 pad00[0x30];
    f32 f30;
    u8 pad34[0xC4 - 0x34];
    f32 (*fC4)(Moby *, Hit *, f32);
} Info;

typedef struct {
    u8 pad000[0x250];
    vu0_q f250;
    u8 pad260[0x2B0 - 0x260];
    Moby *f2B0;
    u8 pad2B4[4];
    Player *f2B8;
    Player *f2BC;
    u8 pad2C0[8];
    s32 f2C8;
    u8 pad2CC[0x2D8 - 0x2CC];
    u32 f2D8;
    s16 f2DC;
    u8 pad2DE[0x2E8 - 0x2DE];
    f32 f2E8;
    u8 pad2EC[0x2FE - 0x2EC];
    u8 f2FE;
    u8 pad2FF[0x308 - 0x2FF];
    s32 f308;
    s32 f30C;
    s32 f310;
    s32 f314;
    u8 pad318[0x324 - 0x318];
    Info *f324;
    u8 pad328[8];
    s32 f330;
} Vehicle;

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    f32 f30;
    f32 f34;
    f32 f38;
    s16 f3C;
    s16 f3E;
    s16 f40;
    s16 f42;
    s16 f44;
    s16 f46;
    s16 f48;
    s16 f4A;
    f32 f4C;
    f32 f50;
    s32 pad54[3];
    u32 f60;
    u32 f64;
    u32 f68;
    s32 f6C;
    s16 f70;
    s16 f72;
    f32 f74;
    s32 pad78[2];
} Trail;

typedef struct {
    vu0_q push;
    Moby *source;
    s32 flags;
    u8 first;
    u8 second;
    u16 id;
    f32 damage;
    s32 f20;
} Damage;

typedef struct {
    u8 pad00[0x2A];
    s16 f2A;
} Health;

typedef struct {
    u8 on;
} Flag;

typedef struct {
    u8 pad00[0x1E];
    u8 f1E;
    u8 f1F;
} Totals;

typedef struct {
    u8 pad00[0x218];
    s32 f218;
} Profile;

f32 D_00220DA4 = 25.0f;
f32 D_00220DA8 = 4.0f;
f32 D_00220DB8[1] = {0.8f};
f32 D_00220DBC[1] = {0.050000004f};
f32 D_00220DC0[1] = {0.083333336f};
f32 D_00220DC4 = 0.08f;
f32 D_00220DC8 = 0.8f;
f32 D_00220DCC = 0.0f;
extern Totals D_00171B40;
extern Profile online_session_state;
extern s32 level_game_time[];
extern u8 D_001723B0[];
extern s32 D_001723B4[];
extern s32 game_frame_count[1];
extern s32 is_online_game;
extern s32 D_00220B88;
extern u32 D_00220B90;
extern s32 juggernaut_player;
extern s32 D_002212B0[2];
extern f32 level_death_height;
extern Hit damage_queue[];
extern Moby *found_mobys[];
extern Player *hero_list[];
extern Trail D_003CEFE0;

extern u32 func_00131850(f32);
extern s32 explosion_spawn(vu0_q, f32, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_004329D8(Trail *, s32);
extern void func_00438C90(s32, s32);
extern s32 func_00443A38(vu0_q *, f32, s32, Moby *, s32);
extern s32 func_0045CB50(void);
extern f32 rand_range(f32, f32);
extern void moby_damage_queue(Moby *, Damage *);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern Health *func_00476690(Moby *);
extern void moby_clear_tint(Moby *, void *);
extern void moby_update_tint(Moby *, s32);
extern vu0_q func_0047ACC0(vu0_q, s32);
extern void func_0047B320(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32,
                          s32, s32);
extern void func_0047B6A8(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern void moby_resolve_hit(Moby *, f32 *, f32 *, vu0_q *, u8 *, Hit *);
extern void moby_update_status_effects(Moby *);
extern void func_00496F10(s32, s32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern Player *func_00510C30(Player *);
extern s32 func_00510CA8(Moby *);
extern Player *func_00510EE0(Moby *);
extern s32 func_00517BB0(Player *, Moby *, s32);
extern void func_00519958(Player *, s32);
extern void func_0053CCF0(Vehicle *, u32, u16, s32);
extern void func_0053D450(Vehicle *, Player *, s32, s32);

static __inline__ Hit *hit_at(s32 i) {
    return damage_queue + i;
}

static __inline__ f32 min_of(f32 a, f32 b) {
    return b < a ? b : a;
}

static __inline__ f32 max_of(f32 a, f32 b) {
    return a < b ? b : a;
}

/* The hit that waits for a moby, or none. */
static __inline__ Hit *hit_on(Moby *moby, s32 mask) {
    if (moby->f2C == 0xFF || hit_at(moby->f2C)->moby != moby) {
        return 0;
    }
    return moby_damage_get(moby, mask, 0);
}

/* Whether the vehicle has fallen under the level's lowest height and is not wrecked yet. */
static __inline__ s32 is_lost(Vehicle *vehicle) {
    Flag lost;

    lost.on = 0;

    if (vehicle->f2E8 > 0.0f && vu0_lane_z(vehicle->f2B0->pos) < level_death_height && vehicle->f2B0->f67 != 7 &&
        vehicle->f2B0->f67 != 8 && vehicle->f2B0->f67 != 9 && vehicle->f2B0->f67 != 10) {
        lost.on = vehicle->f2B0->f67 != 11;
    }
    return lost.on;
}

static __inline__ vu0_q between(const vu0_q *from, const vu0_q *to) {
    vu0_q start = *from;

    return vu0_sub_xyz(*to, start);
}

/* The length of a vector's first three lanes. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Takes the hits on a vehicle: they cost it strength and push it, and when none is left it is wrecked. A wreck throws
   its riders out, damages what is near it and blows up. */
void vehicle_update_damage(Vehicle *vehicle) {
    Info *info = vehicle->f324;
    u8 react[16];
    f32 damage;
    f32 friendly;
    vu0_q dir;
    Hit *hit;

    moby_update_status_effects(vehicle->f2B0);
    if (vehicle->f330 != 0) {
        vehicle->f2B0->f2C = 0xFF;
        moby_update_tint(vehicle->f2B0, 0);
        return;
    }
    if (is_online_game == 1) {
        hit = hit_on(vehicle->f2B0, 0xFFFFFFF);
    } else {
        hit = hit_on(vehicle->f2B0, 1);
    }
    if (hit != 0 && hit->attacker != 0 &&
        ((vehicle->f2B8 != 0 && !func_00517BB0(vehicle->f2B8, hit->attacker, 0)) ||
         (vehicle->f2BC != 0 && !func_00517BB0(vehicle->f2BC, hit->attacker, 0)))) {
        vehicle->f2B0->f2C = 0xFF;
        return;
    }
    moby_resolve_hit(vehicle->f2B0, &damage, &friendly, &dir, react, hit);
    if (damage != 0.0f &&
        ((vehicle->f2B8 == 0 && vehicle->f2BC == 0 && D_001723B0[0] != 0) ||
         (vehicle->f2B8 != 0 && vehicle->f2B8->f266D != 0) ||
         (vehicle->f2BC != 0 && vehicle->f2BC->f266D != 0))) {
        if (hit->f29 >= 3 && (hit->attacker == 0 || hit->attacker->cls != 0x15A5)) {
            damage *= 2.5f;
        }
        if (info->fC4 != 0) {
            damage = info->fC4(vehicle->f2B0, hit, damage);
        } else if (is_online_game != 1) {
            if (hit->attacker != 0) {
                Moby *moby;

                for (moby = hit->attacker; moby != 0; moby = moby->parent) {
                    if (func_00510CA8(moby) || moby->cls == 0x268B) {
                        damage = 0.0f;
                        break;
                    }
                }
            }
        } else if (hit->attacker != 0) {
            Player *player = func_00510EE0(hit->attacker);

            if (player != 0 && player->vt->f1C(player, vehicle->f30C) &&
                (is_online_game != 1 || ((player->f0 & D_00220B90) >> D_00220B88) != 0 || player->f2F10 != juggernaut_player)) {
                damage = 0.0f;
            }
        }
        if (damage > 0.0f) {
            f32 left = vehicle->f2E8 - damage;

            if (vehicle->f2B8 != 0) {
                func_00517BB0(vehicle->f2B8, hit->attacker, 0);
            }
            if (vehicle->f2BC != 0) {
                func_00517BB0(vehicle->f2BC, hit->attacker, 0);
            }
            if ((vehicle->f2B8 != 0 || vehicle->f2BC != 0) && is_online_game == 0 && func_0045CB50()) {
                Player *player;
                s32 i;

                D_00171B40.f1E = 0;
                D_00171B40.f1F = 0;
                for (i = 0, player = hero_list[0]; i < 10; player = hero_list[++i]) {
                    if (player != 0) {
                        func_00496F10(player->vt->f4C(player), D_00171B40.f1E + 1);
                    }
                }
            }
            func_00476690(vehicle->f2B0)->f2A = 0x2F;
            vehicle->f314 = online_session_state.f218;
            func_0053CCF0(vehicle, func_00131850(left), 14, -1);
            if (hit->attacker != 0 && vehicle->f2B0->cls == 0x2054 && vehicle->f2B8 != 0) {
                f32 rate = max_of(min_of(1.0f - damage * D_00220DC4, D_00220DC8), D_00220DCC);
                vu0_q gap;
                f32 push;
                vu0_q way;

                vehicle->f250 = vu0_scale_xyz(vehicle->f250, vu0_float_x(rate));
                push = max_of(min_of(damage * D_00220DB8[0] * 0.016666668f, D_00220DC0[0]), D_00220DBC[0]);
                gap = vu0_sub_xyz(vehicle->f2B0->pos, hit->attacker->pos);
                way = vu0_resize_copy(gap, push);
                way = vu0_max_z(way, vu0_const_x(0xBE2AAAAB));
                way = vu0_min_z(way, vu0_const_x(0x3C888889));
                vehicle->f250 = vu0_add_xyz(vehicle->f250, way);
            }
        }
    }
    if (vehicle->f2E8 < 0.0f) {
        vehicle->f2E8 = 0.0f;
    }
    if (vehicle->f2E8 <= 0.0f && vehicle->f2B0->f67 != 9 && vehicle->f2B0->f67 != 11 && vehicle->f2B0->f67 != 10) {
        func_0053CCF0(vehicle, 0xFFFFFFFF, 6, D_001723B4[0]);
    } else if (is_lost(vehicle)) {
        vehicle->f2E8 = 0.0f;
        func_0053CCF0(vehicle, 0xFFFFFFFF, 6, D_001723B4[0]);
    }
    vehicle->f2B0->f2C = 0xFF;
    if ((vehicle->f2B0->f67 == 9 && level_game_time[0] >= vehicle->f2C8) ||
        (vehicle->f2B0->f67 == 11 && vehicle->f2C8 <= 0)) {
        Player *driver;
        vu0_q speed;

        vehicle->f2B0->f98 = 0;
        vehicle->f2B0->f34 |= 0x41;
        vehicle->f2D8 &= 0xFFFFFCFF;
        driver = vehicle->f2B8;
        if (driver != 0) {
            Player *other = func_00510C30(driver);

            if (other != 0) {
                vehicle->f308 = other->f2FEA + 1;
                func_00438C90(0x1C, driver->f2F00);
            }
            if (vehicle->f2D8 & 0x4800000) {
                if (vehicle->f2B0->f67 == 11) {
                    if (driver->vt->f58(driver, 0x94)) {
                        driver->vt->f3C(driver, 0x94, 0, 0, 0);
                    } else {
                        driver->vt->f3C(driver, 0x76, 0, 0, 0);
                    }
                    driver->f2662 = 2;
                    func_0053D450(vehicle, driver, 0, 0);
                    if (driver->vt->f58(driver, 0x94)) {
                        func_00519958(driver, 0);
                    } else {
                        driver->vt->f3C(driver, 0x76, 0, 0, 0);
                    }
                    driver->f2662 = 2;
                } else {
                    func_0053D450(vehicle, driver, 0, 0);
                    if (driver->vt->f58(driver, 0x39)) {
                        driver->vt->f3C(driver, 0x39, 1, 0, 1);
                    }
                }
            } else {
                driver->f2EF0->f98 = 0;
                driver->f2662 = 1;
            }
            driver->f2F4C = vehicle->f2B0;
            driver->f2F50 = game_frame_count[0];
            driver->f3E8 = 60;
        }
        if (vehicle->f2BC != 0) {
            Player *other = func_00510C30(vehicle->f2BC);

            if (other != 0) {
                vehicle->f308 = other->f2FEA + 1;
                func_00438C90(0x1C, vehicle->f2BC->f2F00);
            }
            if (vehicle->f2D8 & 0x4000000) {
                if (vehicle->f2BC->vt->f58(vehicle->f2BC, 0x39)) {
                    vehicle->f2BC->vt->f3C(vehicle->f2BC, 0x39, 1, 0, 1);
                } else {
                    vehicle->f2BC->vt->f3C(vehicle->f2BC, 0x76, 0, 0, 0);
                }
            } else {
                vehicle->f2BC->f2EF0->f98 = 0;
                vehicle->f2BC->f2662 = 1;
            }
            vehicle->f2BC->f2F4C = vehicle->f2B0;
            vehicle->f2BC->f2F50 = game_frame_count[0];
            vehicle->f2BC->f3E8 = 60;
        }
        moby_clear_tint(vehicle->f2B0, 0);
        speed = vector_limit_length(vehicle->f250, 0.083333336f);
        if (vehicle->f2B0->f67 == 11) {
            func_0047B320(vehicle->f2B0, 0x3FF, speed, 1.0f, 1.5f, 0.5f, 0.75f, 255, 1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f,
                          0, 3, 0, 0);
        } else {
            Damage blast;
            Trail trail;
            f32 size;
            vu0_q normal;

            switch (vehicle->f2DC) {
            case 1:
                size = 1.25f;
                break;
            case 5:
                size = 1.5f;
                break;
            case 2:
            case 6:
                size = 0.75f;
                break;
            case 0:
            default:
                size = 1.0f;
                break;
            }
            explosion_spawn(vehicle->f2B0->pos, size, 10.0f, 1, 25, 20, 20, 20, 45, 2, 0.0f, 0.0f, 0, 0, 0, 0, 1, 0, 0, 0,
                          0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                          *(vu0_q *)D_002212B0);
            if (is_online_game == 1) {
                f32 reach;
                s32 count;
                s32 i;

                reach = size * 4.0f + D_00220DA8;
                reach = max_of(reach, info->f30 + D_00220DA8);
                blast.f20 = 1;
                blast.source = vehicle->f2B0;
                blast.flags = 0x81801;
                blast.first = 2;
                blast.second = 3;
                blast.id = vehicle->f2B0->cls;
                count = func_00443A38(&vehicle->f2B0->pos, reach, 9, vehicle->f2B0, 0);
                for (i = 0; i < count; i++) {
                    vu0_q way = between(&vehicle->f2B0->pos, &found_mobys[i]->pos);
                    f32 distance = length_of(way);

                    if (distance <= info->f30) {
                        blast.damage = D_00220DA4;
                    } else {
                        blast.damage = max_of(min_of((distance - info->f30) / (reach - info->f30) * D_00220DA4,
                                                         D_00220DA4), 1.0f);
                    }
                    blast.push = vu0_scale_xyz(way, vu0_float_x(1.5f / distance));
                    blast.push = vu0_set_w(blast.push, vu0_w_bits(0x45AFDF66));
                    moby_damage_queue(found_mobys[i], &blast);
                }
            }
            normal = func_0047ACC0(vehicle->f2B0->pos, 1);
            trail = D_003CEFE0;
            trail.f38 = size * rand_range(1.2f, 2.0f);
            trail.f34 = 4.0f;
            trail.f74 = 3.0f;
            trail.f20 = normal;
            trail.f30 = 10.0f;
            trail.f42 = 35;
            trail.f40 = 45;
            trail.f70 = 2;
            trail.f4C = 0.45f;
            trail.f4A = 15;
            trail.f48 = 40;
            trail.f3E = 10;
            trail.f3C = 15;
            trail.f50 = 2.0f;
            trail.f0 = vehicle->f2B0->pos;
            func_004329D8(&trail, 5);
            func_0047B6A8(vehicle->f2B0, 0x3FF, speed, 1, 35, -1.0f, 3.0f, 6.0f, 5.0f, 15.0f, 255, -1.0f, -1.0f, 180, 0,
                          0);
        }
        vehicle->f2FE = vehicle->f2B0->f67 == 11;
        vehicle->f2B0->f67 = 10;
        vehicle->f2B0->f6A = 0;
        vehicle->f310 = game_frame_count[0];
    }
}
