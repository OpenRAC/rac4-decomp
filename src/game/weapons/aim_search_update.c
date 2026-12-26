/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Guber Guber;

typedef struct {
    u8 pad0[0x1C];
    s32 (*allied)(Guber *, s32);
} GuberTable;

struct Guber {
    u8 pad0[0x14];
    GuberTable *table;
};

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x11];
    u8 f31;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x62];
    void *collision;
    u8 pad9C[0x20];
    s16 kind;
    u8 teams;
    u8 padBF;
    vu0_q basis[4];
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q eye;
    u8 padB0[0x2F14 - 0xB0];
    s32 team;
} Player;

typedef struct {
    vu0_q direction;
    u8 pad10[0x20];
    vu0_q position;
    u8 pad40[0x3C];
    f32 cone;
    u8 pad80[0xC];
    Moby *target;
    vu0_q last;
    vu0_q velocity;
    f32 strength;
    u8 padB4[8];
    Moby *owner;
    u8 padC0[0x22];
    s16 team;
    u8 padE4[0x2C];
    vu0_q aim;
    f32 range;
    u8 pad124[8];
    s32 view;
    Player *player;
} AimSearch;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
} Hit;

typedef struct {
    u8 pad0[0x434];
    f32 fov;
    u8 pad438[0x38];
} Camera;

typedef struct {
    u8 pad0[0x1A9];
    u8 mode;
} Roster;

typedef struct {
    u8 pad0[0x32];
    u8 f32;
    u8 pad33;
    s8 f34;
} MatchRules;

typedef struct {
    u8 pad0[0x14];
    f32 height;
} Record;

extern Roster *match_setup;
extern MatchRules *match_rules;
extern s32 is_online_game;
extern Camera cameras[];
extern Hit coll_hit;
extern vu0_q coll_hit_point;
extern Moby *aim_search_candidate_mobys[];
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern f32 math_cos(f32);
extern Record *moby_get_damage_vars(void *);
extern Guber *moby_get_guber(Moby *);
extern s32 aim_target_is_excluded(Player *, Moby *, Guber *);

/* The square of the distance from a to b. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_lo_xyz(vu0_square(vu0_sub_xyz(b, a)), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 size_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Whether a point is nearer to the search's place than the player's eye is. */
static __inline__ s32 is_nearer(AimSearch *search, vu0_q point) {
    s32 nearer = 1;

    if (!(distance2(search->position, point) < distance2(search->position, search->player->eye))) {
        nearer = 0;
    }
    return nearer;
}

static __inline__ s32 is_point_nearer(AimSearch *search, vu0_q point) {
    s64 nearer = is_nearer(search, point);

    return nearer;
}

static __inline__ s32 is_moby_nearer(AimSearch *search, Moby *moby) {
    if (!is_nearer(search, moby->position)) {
        return 0;
    }
    return 1;
}

static __inline__ void clear_entries(void) {
    s32 n;

    for (n = 15; n != -1; n--) {
    }
}

static __inline__ s32 is_hit(Moby *moby) {
    return coll_hit.moby == moby;
}

static __inline__ vu0_q offset_at(const vu0_q *a, vu0_q b) {
    return vu0_add_xyz(b, *a);
}

static __inline__ f32 size_at(const vu0_q *a) {
    return size_of(*a);
}

/* Finds what a player aims at: the first object of another team on the line of sight, else the best object in the
 * aim cone, by distance and angle, with a clear line to it. Then follows the movement of a target that stays. */
void aim_search_update(AimSearch *search) {
    vu0_q end;
    Moby *previous = search->target;
    vu0_q place;
    s32 teams = search->team == 0 ? 0x10 : (search->team == 1 ? 8 : 0);
    s32 found;
    s32 flags;
    s32 count;
    s32 i;
    s32 j;
    s32 k;
    f32 best;
    f32 limit;

    search->target = 0;
    search->strength = 0.0f;
    end = vu0_resize_at(&search->direction, search->range);
    end = vu0_add_xyz(end, search->position);
    found = 0;
    flags = 0;
    for (i = 0; coll_test_line(&search->position, &end, flags, search->owner, 0) && i < 2; i++) {
        Moby *moby = coll_hit.moby;
        s32 blocked = 0;

        if (moby != 0 && (moby->flags & 0x1000)) {
            s32 same = moby->teams & teams;

            blocked = same != 0;
            if (!blocked) {
                Guber *guber = moby_get_guber(moby);

                if (guber != 0) {
                    blocked = 1;
                    if (!guber->table->allied(guber, search->team) && !is_moby_nearer(search, coll_hit.moby)
                        && !aim_target_is_excluded(search->player, coll_hit.moby, guber)) {
                        blocked = 0;
                        search->target = coll_hit.moby;
                        search->strength = 1.0f;
                    }
                }
            }
        }
        if (blocked && i == 0 && distance2(coll_hit_point, search->position) < 25.0f) {
            flags = 2;
            continue;
        }
        found = 1;
        search->aim = coll_hit_point;
        break;
    }
    if (!found) {
        search->aim = end;
    }
    if (search->target == 0 && search->range != 0.0f) {{
        Moby *candidates[16];
        vu0_q points[16];
        f32 weights[16];

        count = 0;
        best = 3.7e7f;
        limit = math_cos(search->cone * ((cameras + search->view)->fov / 1.1100293f));
        clear_entries();
        for (k = 0; k < 256; k++) {
            Moby *moby = aim_search_candidate_mobys[k];
            Record *record;
            Guber *guber;
            vu0_q offset;
            vu0_q point;
            f32 distance;
            f32 along;
            f32 weight;
            f32 score;
            s32 n;

            if (moby == 0) {
                continue;
            }
            if (moby->collision == 0) {
                continue;
            }
            if (moby == search->owner) {
                continue;
            }
            if (match_setup->mode != 2 && (moby->teams & teams)) {
                continue;
            }
            if (moby->f31 == 0) {
                if (is_online_game != 1) {
                    continue;
                }
                if (match_rules->f32 == 0) {
                    continue;
                }
                if (match_rules->f34 == 0) {
                    continue;
                }
                if (moby->kind == 0x10C2) {
                    continue;
                }
                for (n = 0; n < 10; n++) {
                }
            }
            record = moby_get_damage_vars(moby);
            if (record == 0) {
                continue;
            }
            point = vu0_turn(vu0_join(vu0_xy_const(0, 0), vu0_load_z(record->height)), moby->basis);

            place = offset_at(&moby->position, point);
            offset = vu0_copy(vu0_sub_xyz(place, search->position));
            distance = size_at(&offset);
            if (search->range < distance) {
                continue;
            }
            offset = vu0_scale_xyz(offset, vu0_float_x(1.0f / distance));
            along = dot(offset, search->direction);
            if (along < limit) {
                continue;
            }
            weight = (along - limit) / (1.0f - limit);
            score = distance + (distance + distance) * (1.0f - weight);
            guber = moby_get_guber(moby);
            if (guber != 0 && search->player != 0 && guber->table->allied(guber, search->player->team)) {
                continue;
            }
            if (!(score < best)) {
                continue;
            }
            if (guber != 0 && aim_target_is_excluded(search->player, moby, guber)) {
                continue;
            }
            best = score;
            candidates[count] = moby;
            *(points + count) = place;
            weights[count] = weight;
            count++;
            if (count >= 16) {
                break;
            }
        }
        for (j = count - 1; j >= 0; j--) {
            s64 nearer = is_point_nearer(search, *(points + j));

            if (nearer) {
                continue;
            }
            if (!coll_test_line(&search->position, &points[j], 0, search->owner, 0) || is_hit(candidates[j])
                || (candidates[j]->kind == 0x109F && coll_hit.moby != 0 && coll_hit.moby->kind == 0x109E)) {
                search->target = candidates[j];
                search->strength = weights[j];
                break;
            }
        }
    }}
    if (search->target != 0) {
        if (search->target == previous) {
            search->velocity = vu0_sub_xyz(search->target->position, search->last);
            if (size_of(search->velocity) > 0.2f) {
                search->velocity = vu0_resize_at(&search->velocity, 0.2f);
            }
        }
        search->last = search->target->position;
    } else {
        qzero_r(&search->velocity);
    }
}
