/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q rows[4];
    u8 pad40[0x30];
    vu0_q angles;
} Place;

typedef struct {
    vu0_q q;
} Point;

typedef struct {
    u8 pad0[0x2E4];
    u8 team;
} Vars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[8];
    struct Moby *next_moby;
    u8 pad2C[0x80];
    Vars *pvars;
    u8 padB0[0xC];
    s16 class_id;
    u8 padBE[0x32];
    vu0_q fF0;
} Moby;

typedef struct {
    u8 pad0[0xAC8];
    s32 fAC8;
    s32 fACC;
} Choice;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x154];
    f32 radius;
    u8 pad208[0x2465];
    u8 is_local;
    u8 pad266E[0x882];
    void *moby;
    u8 pad2EF4[0x1C];
    s32 player_index;
    s32 team;
    u8 pad2F18[0x10];
    Choice *net_player;
    u8 pad2F2C[0x2B4];
    Moby *f31E0;
} Hero;

typedef struct {
    s32 f0[3];
    s32 fC[3];
    s32 f18[26];
    s32 f80[8];
    s32 fA0[50];
    s32 f168[3];
    s32 f174[3];
} Nodes;

typedef struct {
    s32 f0[64];
    s32 f100;
    s32 f104;
    s32 count;
} Spots;

typedef struct {
    u8 pad0[0x658];
    Nodes *node_table;
    s32 f65C;
    Spots *spawn_spots;
} Record;

typedef struct {
    u8 pad0[0x1A9];
    u8 game_mode;
    u8 pad1AA[5];
    u8 f1AF[1];
} Setup;

typedef struct {
    u8 pad0[0x25];
    s8 f25;
} Rules;

typedef struct {
    u8 pad0[0xC];
    Moby *(*fC)(s32);
} Hook;

typedef struct {
    vu0_q position;
    vu0_q f10;
    vu0_q f20;
} Hit;

f32 D_00220E50 = 0.075f;
extern Setup *match_setup;
extern Rules *match_rules;
extern Moby *moby_array;
extern Moby *D_00221414;
extern Place *level_cuboids;
extern s32 D_00222010[2];
extern Hit coll_hit_point;
extern s16 mine_lists[10][64];
extern Hero *hero_list[10];
extern Record match_stats;
extern void *libc_memset(void *, s32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern f32 math_atan2(f32, f32);
extern Hook *class_vtable_get(s32, s32, s32);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern void hero_find_free_spawn_spot(s32, vu0_q *, Hero *);
extern s32 func_00545778(Hero *, s32 *, s32);

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q v = vu0_sub_xyz(a, b);

    v = vu0_mul(v, v);
    return vu0_read_x(vu0_sqrt(vu0_reduce_xyz(v, vu0_ones()), saved));
}

/* The square of a vector's length. */
static __inline__ f32 length2(vu0_q v) {
    vu0_q saved[1];

    v = vu0_mul(v, v);
    saved[0] = vu0_reduce_xyz(v, vu0_ones());
    return vu0_read_x(saved[0]);
}

/* Moves a point by a vector. */
static __inline__ void move(vu0_q *point, vu0_q by) {
    *point = vu0_add_xyz(*point, by);
}

/* One row of a matrix. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Sets three angles with only a heading. */
static __inline__ void set_heading(f32 *angle, f32 z) {
    angle[0] = 0.0f;
    angle[1] = 0.0f;
    angle[2] = z;
    angle[3] = 0.0f;
}

/* A vector times a length. */
static __inline__ vu0_q times(const vu0_q *v, f32 length) {
    return vu0_scale_xyz(*v, vu0_float_x(length));
}

/* The sines and cosines of three angles, as pairs in one vector each. */
#define all_lanes(a, b, c, angle, vf15) \
    a = vu0_call_c60((angle)[0], vf15); \
    b = vu0_call_c60((angle)[1], vf15); \
    c = vu0_call_c60((angle)[2], vf15)

/* The matrix of three angles. */
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q a, b, c;

    all_lanes(a, b, c, angle, vf15);
    sc[0] = vec_x(a);
    sc[1] = vec_x(__builtin_prot3w(a));
    sx = sc[0];
    cx = sc[1];
    sc[0] = vec_x(b);
    sc[1] = vec_x(__builtin_prot3w(b));
    sy = sc[0];
    cy = sc[1];
    sc[0] = vec_x(c);
    sc[1] = vec_x(__builtin_prot3w(c));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* Chooses the place where a hero enters the game and writes its position and its angles. The mode of the game decides
 * among the team's nodes, a carried spawn point, or the spots of a free game that are far from the others. The disc has
 * the test for mode 3 with the same offset in both arms, and copies the angles of a found point only to a local. */
void hero_get_spawn_point(Hero *hero, vu0_q *position, vu0_q *angles, s32 first_spawn) {
    f32 best = 0.0f;
    s32 *nodes = 0;
    s32 *others = 0;
    s32 point = -1;
    Moby *found = 0;
    s32 count = 0;
    s32 mode = match_rules->f25;
    s32 i, j;
    vu0_q up, step;
    Point from, to;

    switch (mode) {
    case 0:
    case 1:
    case 2:
        if (hero->team == 0) {
            nodes = match_stats.node_table->f0;
        } else if (hero->team == 1) {
            nodes = match_stats.node_table->fC;
        } else if (hero->team == 2) {
            nodes = match_stats.node_table->f168;
        } else if (hero->team == 3) {
            nodes = match_stats.node_table->f174;
        }
        others = match_stats.node_table->f18;
        if (mode == 0 && hero->is_local) {
            Moby *moby;

            for (moby = D_00221414; moby; moby = moby->next_moby) {
                if (moby->class_id == 0x2075 && moby->pvars->team == hero->team) {
                    count++;
                    if (rand_below(count) == 0) {
                        found = moby;
                    }
                }
            }
        }
        if (mode == 0 && !first_spawn && hero->is_local && !hero->f31E0 && count == 0) {
            mode = 3;
            nodes = match_stats.spawn_spots->f0;
        }
        break;
    case 3:
        nodes = match_stats.spawn_spots->f0;
        break;
    default:
        nodes = match_stats.node_table->f0;
        others = match_stats.node_table->f18;
        break;
    }
    if (mode == 3) {
        if (first_spawn) {
            point = func_00545778(hero, nodes, 64);
        } else if (match_stats.spawn_spots->f104) {
            s32 left;

            left = rand_below(64);
            i = 0;
            while (left > 0 || nodes[i] == -1) {
                i++;
                if (i >= 64) {
                    i = 0;
                }
                if (left > 0 && nodes[i] != -1) {
                    left--;
                }
            }
            point = nodes[i];
        } else {
            f32 score[64];

            libc_memset(score, 0, 0x100);
            for (j = 0; j < 10; j++) {
                if (hero_list[j]) {
                    for (i = 0; i < 64; i++) {
                        if (nodes[i] != -1) {
                            vu0_q place = level_cuboids[nodes[i]].rows[3];
                            f32 d = distance(hero_list[j]->position, place);

                            if (d >= 40.0f) {
                                f32 past = d - 40.0f;

                                score[i] += (1.0f - past * past * 0.00006103515625f) * 1000.0f;
                            } else {
                                f32 past = d - 40.0f;

                                score[i] += (1.0f - past * past * 0.00390625f) * 1000.0f;
                            }
                        }
                    }
                }
            }
            for (j = 0; j < 10; j++) {
                if (j != hero->player_index) {
                    s32 k;

                    for (k = 1; k <= mine_lists[j][0]; k++) {
                        Moby *mine = &moby_array[mine_lists[j][k]];

                        if (mine) {
                            for (i = 0; i < 64; i++) {
                                if (nodes[i] != -1) {
                                    if (distance(mine->position, level_cuboids[nodes[i]].rows[3]) < 4.0f) {
                                        score[i] += -1000.0f;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (match_setup->game_mode == 1) {
                for (i = 0; i < 64; i++) {
                    if (nodes[i] != -1) {
                        s32 node;

                        for (node = 0; node < 3; node++) {
                            if (hero->team != 0 && nodes[i] == match_stats.node_table->f0[node]) {
                                score[i] = 0.0f;
                            }
                            if (hero->team != 1 && nodes[i] == match_stats.node_table->fC[node]) {
                                score[i] = 0.0f;
                            }
                            if (hero->team != 2 && nodes[i] == match_stats.node_table->f168[node]) {
                                score[i] = 0.0f;
                            }
                            if (hero->team != 3 && nodes[i] == match_stats.node_table->f174[node]) {
                                score[i] = 0.0f;
                            }
                        }
                    }
                }
            }
            {
                f32 best_score[64];
                s32 best_node[64];
                s32 choice;

                for (i = 0; i < 64; i++) {
                    best_score[i] = -1000000.0f;
                    best_node[i] = -1;
                }
                for (i = 0; i < 64; i++) {
                    for (j = 0; j < match_stats.spawn_spots->count; j++) {
                        if (nodes[i] != -1 && score[i] > best_score[j]) {
                            s32 k;

                            for (k = match_stats.spawn_spots->count - 1; k >= j + 1; k--) {
                                best_score[k] = best_score[k - 1];
                                best_node[k] = best_node[k - 1];
                            }
                            best_score[j] = score[i];
                            best_node[j] = nodes[i];
                            break;
                        }
                    }
                }
                choice = rand_below(match_stats.spawn_spots->count);

                for (i = 0; i < match_stats.spawn_spots->count; i++) {
                }
                point = best_node[choice];
            }
        }
    } else if (mode == 0) {
        if (hero->is_local) {
            if (hero->f31E0) {
                *position = hero->f31E0->position;
                move(position, vector_from_angles(D_00222010, 2.0f, hero->player_index * 6.2831855f * 0.125f, 0.0f));
                *position = vu0_add_z(*position, vu0_const_x(0x3FC00000));
                *angles = hero->f31E0->fF0;
                hero->f31E0 = 0;
                return;
            }
            if (found) {
                f32 turn[4];
                vu0_q m[3];
                s32 acc;
                vu0_q xy = vu0_pair_const_q(0, 0x3F800000);
                vu0_q zw = vu0_pair_const_q(0, 0);
                vu0_q way = vu0_join(xy, zw);

                *position = found->position;
                set_heading(turn, rand_range(0.0f, 6.282185f));
                euler_basis(m, turn);
                way = vu0_turn4_row(way, m[0], m[1], m[2], vu0_unit_r(), acc);
                way = vu0_resize_at(&way, 2.0f);
                move(position, way);
                *position = vu0_add_z(*position, vu0_scalar(0x3FC00000));
                *(vu0_q *)turn = found->fF0;
                return;
            }
        }
        point = nodes[match_setup->f1AF[hero->team]];
    } else if (mode == 1) {
        if (hero->is_local && hero->f31E0) {
            *position = hero->f31E0->position;
            *angles = hero->f31E0->fF0;
            hero->f31E0 = 0;
            return;
        }
        point = nodes[match_setup->f1AF[hero->team]];
    } else if (mode == 2) {
        if (first_spawn) {
            Hook *hook = class_vtable_get(0x266E, 0, 0x18);

            if (hook && hook->fC) {
                Moby *moby = hook->fC(hero->team);

                if (moby) {
                    *position = moby->position;
                    move(position, vector_from_angles(D_00222010, 2.0f, hero->player_index * 6.2831855f * 0.125f, 0.0f));
                    *position = vu0_add_z(*position, vu0_const_x(0x3FC00000));
                    *angles = moby->fF0;
                    ((f32 *)angles)[2] = math_atan2(vec_x(*position) - vec_x(moby->position), vec_y(*position) - vec_y(moby->position));
                    return;
                }
            }
        }
        point = nodes[rand_below(3)];
    } else if (hero->net_player) {
        if (hero->net_player->fAC8 != -1) {
            if (hero->team == match_stats.node_table->f80[hero->net_player->fAC8]) {
                point = nodes[hero->net_player->fAC8];
            }
        } else if (hero->net_player->fACC != -1) {
            if (hero->team == match_stats.node_table->fA0[hero->net_player->fACC]) {
                point = others[hero->net_player->fACC];
            }
        }
    }
    if (point == -1) {
        nodes = match_stats.spawn_spots->f0;
        for (i = 0; i < 64; i++) {
            if (nodes[i] != -1) {
                s32 k;
                Hero *other;
                f32 farthest = 0.0f;
                vu0_q at = level_cuboids[nodes[i]].rows[3];

                for (k = 0, other = hero_list[0]; k < 10; other = hero_list[++k]) {
                    if (other && other != hero) {
                        f32 d = length2(vu0_sub_xyz(other->position, at));

                        if (farthest < d) {
                            farthest = d;
                        }
                    }
                }
                if (best < farthest || point == -1) {
                    best = farthest;
                    point = nodes[i];
                }
            }
        }
        if (point == -1) {
            point = nodes[0];
            if (point == -1) {
                return;
            }
        }
    }
    *position = level_cuboids[point].rows[3];
    if (mode == 3) {
        move(position, vector_from_angles(D_00222010, hero->radius * 4.0f, hero->player_index * 6.2831855f * 0.125f, 0.0f));
        up = times(&level_cuboids[point].rows[2], hero->radius * 1.05f);
        *position = vu0_add_xyz(*position, up);
        hero_find_free_spawn_spot(point, position, hero);
        *position = vu0_sub_xyz(*position, up);
    } else {
        step = vector_from_angles(D_00222010, hero->radius * 4.0f, hero->player_index * 6.2831855f * 0.125f, 0.0f);
        *position = vu0_add_xyz(*position, step);
        up = times(&level_cuboids[point].rows[2], hero->radius * 1.05f);
        *position = vu0_add_xyz(*position, up);
        hero_find_free_spawn_spot(point, position, hero);
        *position = vu0_sub_xyz(*position, up);
    }

    from.q = *position;
    to.q = *position;
    move(&from.q, vu0_scale_xyz(level_cuboids[point].rows[2], vu0_const_x(0x40000000)));
    move(&to.q, vu0_scale_xyz(level_cuboids[point].rows[2], vu0_const_x(0xC1F00000)));
    if (coll_test_line(&from.q, &to.q, 0x1022, hero->moby, 0)) {
        *position = coll_hit_point.position;
        step = vu0_resize_at(&coll_hit_point.f20, D_00220E50);
        *position = vu0_add_xyz(*position, step);
    }
    *angles = level_cuboids[point].angles;
}
