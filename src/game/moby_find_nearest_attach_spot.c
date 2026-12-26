/* cflags: -mvu0-use-vf0-vf5 -fno-gcse */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    s16 type;
    s16 f2;
    s32 f4;
    u16 point_id;
    s16 fA;
    u16 segment_id;
    s16 fE;
    f32 from[4];
    f32 to[4];
} Spot;

typedef struct {
    s32 count;
    u8 pad4[0x2C];
    u8 spots[1];
} SpotList;

typedef struct {
    u8 pad0[0x30];
    void *source;
    u8 pad34[4];
    u16 id;
    u8 pad3A[4];
    s8 index;
} Search;

extern SpotList *moby_build_volumes(void *);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* The squared length of the x, y and z lanes. */
static __inline__ f32 square_length(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum = vu0_reduce_xyz(vu0_square(v), vu0_ones());
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Finds the spot of the object's list that is nearest to a position and keeps its index and id. */
void moby_find_nearest_attach_spot(vu0_q position, Search *search) {
    SpotList *list;
    Spot *spot;
    f32 best;
    s32 i;

    if (search->source == 0) {
        return;
    }
    list = moby_build_volumes(search->source);
    if (list == 0) {
        return;
    }
    spot = (Spot *)list->spots;
    best = 10000.0f;
    for (i = 0; i < list->count; i++) {
        if (spot->type == 0) {
            f32 distance;
            if (spot == 0) {
                distance = -1.0f;
            } else {
                vu0_q point = join(vu0_load_pair(spot->from[0], spot->from[1]), vu0_load_pair(spot->from[2], spot->from[3]));
                distance = square_length(vu0_sub_xyz(point, vu0_from_quad(position)));
            }
            if (distance < best) {
                search->index = i;
                best = distance;
                search->id = spot->point_id;
            }
            spot = (Spot *)((u8 *)spot + 0x20);
        } else if (spot->type == 1) {
            f32 distance;
            if (spot == 0) {
                distance = -1.0f;
            } else {
                vu0_q from = join(vu0_load_pair(spot->from[0], spot->from[1]), vu0_load_pair(spot->from[2], 0));
                vu0_q to = join(vu0_load_pair(spot->to[0], spot->to[1]), vu0_load_pair(spot->to[2], 0));
                to = vu0_scale_xyz(vu0_sub_xyz(to, from), vu0_lit_x(0.5f));
                distance = square_length(vu0_sub_xyz(vu0_add_xyz(to, from), vu0_from_quad(position)));
            }
            if (distance < best) {
                search->index = i;
                best = distance;
                search->id = spot->segment_id;
            }
            spot = (Spot *)((u8 *)spot + 0x30);
        }
    }
    if (search->index < 0) {
        search->index = 0;
    }
}
