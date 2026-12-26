/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x31 - 0x20];
    u8 f31;
    u8 pad32[0xAC - 0x32];
    struct MobyData *data;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
} Moby;

typedef struct MobyData {
    u8 pad0[0x47C];
    s32 target_hero;
    u8 pad480[0x4A4 - 0x480];
    s32 attack_cooldown;
} MobyData;

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0x25CC - 0xB0];
    s32 state;
    u8 pad25D0[0x2E20 - 0x25D0];
    f32 health;
} Player;

typedef struct {
    vu0_q pos;
    u8 pad10[0x390 - 0x10];
    vu0_q facing;
    u8 pad3A0[0x470 - 0x3A0];
} Slot;

typedef struct {
    u8 pad0[0x6B0];
    Moby *turrets[6];
    u8 pad6C8[0x734 - 0x6C8];
    s32 turrets_per_hero[2];
} Data;

typedef struct {
    u8 pad0[0xB8];
    struct {
        u8 pad0[0xAC];
        Data *data;
    } *link;
} Object;

extern Slot cameras[];
extern Player *local_hero_get(s32);
extern s32 hero_vehicle_is_wrecked(void *);
extern Player *func_L00_00508518(void);
extern s32 station_turret_line_of_fire_clear(u8 *, s32);

static __inline__ vu0_q read_row(const vu0_q *row) {
    return *row;
}

/* Gives each of the two heroes one more free turret of the boss, up to two per hero, choosing
   the lowest score by distance, the camera's facing and whether the line of fire is clear. */
void station_boss_assign_turrets(Object *moby) {
    Data *boss_vars = moby->link->data;
    Player *players[2];
    vu0_q saved[2];
    s32 i;
    s32 slot;

    if (moby->link == 0) {
        return;
    }
    players[0] = local_hero_get(0);
    players[1] = local_hero_get(1);
    for (i = 0; i < 2; i++) {
        if (boss_vars->turrets_per_hero[i] < 2) {
            Player *hero = players[i];
            s32 t;

            if (!(hero->health <= 0.0f || (t = hero->state) == 0x39 || t == 0x68 || t == 0x6A || t == 0x76 || t == 0x7A ||
                  t == 0x7B || t == 0x7E || t == 0x7F || t == 0x94 || t == 0x99 || hero_vehicle_is_wrecked(hero))) {
                f32 best = 1000.0f;
                s32 best_slot = -1;

                for (slot = 0; slot < 6; slot++) {
                    Moby *m = boss_vars->turrets[slot];
                    MobyData *md;
                    Player *p2;
                    vu0_q diff;
                    f32 distance;
                    vu0_q dir;
                    vu0_q facing;
                    vu0_q dot;
                    vu0_q *unit;
                    vu0_q place;
                    vu0_q ones;
                    s32 acc;
                    f32 a;
                    f32 score;

                    if (m != 0 && m->class_id == 0x2689 && m->pad20[0] != 0xFE && m->pad20[0] != 0xFD && m->pad20[0] != 0 &&
                        m->pad20[0] < 4 && m->f31 != 0) {
                        md = m->data;
                        if (md->target_hero == -1 && md->attack_cooldown <= 0) {
                            p2 = players[i];
                            if (p2 == 0) {
                                p2 = func_L00_00508518();
                            }
                            diff = vu0_sub_xyz(m->pos, p2->pos);
                            distance = vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(diff, diff)), saved));
                            if (!(distance < 10.0f)) {
                                unit = &dir;
                                place = m->pos;
                                ones = vu0_ones();
                                dir = vu0_sub_xyz(place, cameras[i].pos);
                                facing = read_row(&cameras[i].facing);
                                vu0_normalize_in(unit, saved);
                                dot = vu0_sum_acc(vu0_mul(facing, dir), ones, acc);
                                saved[0] = dot;
                                a = -vu0_read_x(dot) + 2.0f;
                                a = a * a * a * 20.0f;
                                score = distance + a;
                                if (!station_turret_line_of_fire_clear((u8 *)moby, i)) {
                                    score += 50.0f;
                                }
                                if (score < best) {
                                    best = score;
                                    best_slot = slot;
                                }
                            }
                        }
                    }
                }
                if (best_slot != -1) {
                    boss_vars->turrets[best_slot]->data->target_hero = i;
                    boss_vars->turrets_per_hero[i]++;
                    return;
                }
            }
        }
    }
}
