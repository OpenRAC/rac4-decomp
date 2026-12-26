/* cflags: -fno-gcse -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad0[0x30];
    Moby *target;
    u8 pad34[0xA];
    u8 index;
} Vars;

typedef struct {
    s16 kind;
    u8 pad2[0xE];
    f32 first[4];
    f32 second[4];
} Entry;

typedef struct {
    s32 count;
    u8 pad4[0x2C];
    Entry entries[1];
} List;

extern s32 moby_is_dead_or_excluded_pal(void *);
extern void moby_find_nearest_attach_spot(vu0_q, Vars *);
extern List *moby_build_volumes(Moby *);

/* The square of the distance between two points. */
static __inline__ f32 distance2(vu0_q a, vu0_q b, vu0_q weight) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_square(vu0_sub_xyz(a, b)), weight, acc);
    return vu0_read_x(saved[0]);
}

/* Moves the object a quarter of the way to the chosen lock point of its target, unless that is a jump. */
void moby_move_toward_link_spot(Moby *moby, Vars *vars) {
    Moby *target = vars->target;
    List *list;
    Entry *entry;
    vu0_q point, old, step, position, weight;
    s32 i, count;

    if (target == 0 || moby_is_dead_or_excluded_pal(target) != 0) {
        return;
    }
    if (vars->index >> 7) {
        moby_find_nearest_attach_spot(moby->position, vars);
    }
    list = moby_build_volumes(target);
    if (list == 0) {
        return;
    }
    point = vu0_zero_r();
    entry = list->entries;
    i = 0;
    old = moby->position;
    step = vu0_const_x(0x3E800000);
    weight = vu0_ones();
    if (list->count > 0) {
        count = list->count;
        do {
            if (entry->kind == 0) {
                if (i == (s8)vars->index) {
                    vu0_q xy = vu0_load_pair(entry->first[0], entry->first[1]);
                    vu0_q zw = vu0_load_pair(entry->first[2], entry->first[3]);

                    point = vu0_join(xy, zw);
                }
                entry = (Entry *)entry->second;
            } else if (entry->kind == 1) {
                if (i == (s8)vars->index) {
                    vu0_q xy = vu0_load_pair(entry->first[0], entry->first[1]);
                    vu0_q zw = vu0_load_pair(entry->first[2], 0);
                    vu0_q xy2 = vu0_load_pair(entry->second[0], entry->second[1]);
                    vu0_q zw2 = vu0_load_pair(entry->second[2], 0);
                    vu0_q a = vu0_join(xy, zw);
                    vu0_q b = vu0_join(xy2, zw2);

                    point = vu0_add_xyz(vu0_scale_lit(vu0_sub_xyz(b, a), 0.5f), a);
                }
                entry = entry + 1;
            }
            i++;
        } while (i < count);
    }
    position = moby->position;
    position = vu0_add_xyz(position, vu0_scale_xyz(vu0_sub_xyz(point, position), step));
    moby->position = position;
    if (100.0f < distance2(old, position, weight)) {
        moby->position = old;
    }
}
