/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x9B];
    s16 class_id;
    u8 padBE[0x42];
} Moby;

typedef struct {
    s32 f0;
    s32 focus_index;
    s32 kind;
    s32 area;
    s32 class_id;
    Moby *assigned;
    f32 score;
} SquadTask;

typedef struct {
    f32 best_score;
    Moby *best;
    SquadTask *task;
    void *squad;
    s32 f10;
} TaskSearch;

typedef struct {
    u8 pad0[0x10];
    Moby *target;
    u8 pad14[0x38];
    f32 target_score;
} Focus;

typedef struct {
    u8 pad0[4];
    void *f4;
    u8 pad8[0x14];
    s32 f1C;
    u8 pad20[2];
    u8 f22;
} Link;

typedef struct {
    f32 current;
    s32 maximum;
} Health;

typedef struct {
    u8 pad0[0xA0];
    f32 speed;
} Motion;

typedef struct {
    Moby *(*f0)(Moby *);
    u8 pad4[0xC];
    s32 (*allows_task_kind)(Moby *, s32);
} Hook;

typedef struct {
    f32 preferred_distance;
    f32 health_weight;
    f32 distance_weight;
} Weight;

extern Moby *D_002214F4;
extern Weight squad_task_weights[];
extern Focus *moby_pvar_header_word0c(Moby *);
extern Motion *moby_get_motion_vars_pal(Moby *);
extern Link *func_0045D890(Moby *);
extern Health *moby_get_damage_vars_pal(Moby *);
extern s32 link_has_ancestor(void *, void *);
extern s32 area_contains_point(vu0_q, s32);
extern s32 text_id_remap_pal(s32);
extern Hook *class_vtable_get_pal(s32, s32, s32);
extern f32 func_L01_005A6520(Moby *, Moby *);

/* The distance between two points. */
static __inline__ f32 distance(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(*a, *b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(d, d), vu0_ones()), saved));
}

/* Rates an object as the target of a search by its distance from the focus and by its health, and keeps it when it is
 * better than the best so far. */
void squad_task_rate_member(Moby *moby, TaskSearch *search) {
    if (moby != 0 && search != 0) {
        void *seeker = search->squad;
        SquadTask *query = search->task;
        Moby *focus = 0;
        f32 score = 0.0f;
        Focus *aim = moby_pvar_header_word0c(moby);
        Motion *motion = moby_get_motion_vars_pal(moby);
        Link *link = func_0045D890(moby);
        Health *health = moby_get_damage_vars_pal(moby);
        Hook *hook;

        if (seeker == 0 || query == 0 || search->squad == 0 || link == 0) {
            return;
        }
        if (link->f1C != 0) {
            s32 seen;

            if (link->f22 == 0) {
                return;
            }
            seen = link_has_ancestor(query, link->f4);
            if (link_has_ancestor(link->f4, query) != 0) {
                return;
            }
            if (seen == 0 && search->f10 == 0) {
                return;
            }
        }
        if (query->area != -1 && area_contains_point(moby->position, query->area) == 0) {
            return;
        }
        if (query->class_id != -1 && text_id_remap_pal(moby->class_id) != query->class_id) {
            return;
        }
        hook = class_vtable_get_pal(text_id_remap_pal(moby->class_id), 14, 28);
        if (hook != 0) {
            if (hook->f0 != 0) {
                Moby *other = hook->f0(moby);

                if (other != 0 && other->state != 0) {
                    return;
                }
            }
            if (hook->allows_task_kind != 0 && hook->allows_task_kind(moby, query->kind) == 0) {
                return;
            }
        }
        if (query->kind == 1 || query->kind == 2 || query->kind == 4 || query->kind == 3 || query->kind == 5) {
            if (query->focus_index != -1) {
                focus = &D_002214F4[query->focus_index];
            } else if (aim != 0 && aim->target != 0 && func_L01_005A6520(moby, aim->target) > aim->target_score) {
                focus = aim->target;
            }
            if (focus != 0) {
                f32 speed = 0.120000005f;

                if (motion != 0) {
                    speed = motion->speed;
                }
                score += squad_task_weights[query->kind].distance_weight * (distance(&focus->position, &moby->position) + 0.001f - squad_task_weights[query->kind].preferred_distance)
                         / (speed * 50.0f);
            }
        }
        if (health != 0 && health->current > 0.0f && health->maximum > 0) {
            score += squad_task_weights[query->kind].health_weight * (health->current / (f32)health->maximum);
        }
        if (moby == query->assigned) {
            query->score = score;
        }
        if (score <= 0.0f || score <= search->best_score) {
            return;
        }
        search->best_score = score;
        search->best = moby;
    }
}
