/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u16 f0;
    u8 f2;
    u8 pad3[0xD];
    vu0_q position;
} NavArea;

typedef struct {
    u8 pad0[0x3014];
    s32 area_count;
    NavArea *areas;
} NavGraph;

extern NavGraph *nav_graph;
extern s32 shape_contains_point(NavArea *, const vu0_q *, vu0_q *);
extern f32 shape_scaled_distance_squared(NavArea *, const vu0_q *, vu0_q *);

/* The squared length of a vector, in x. */
static __inline__ vu0_q length_squared(vu0_q v, vu0_q ones) {
    vu0_q sum, product;

    __asm__("vmul.xyzw %1, %2, %2\n\tvadday.x ACC, %1, %1y\n\tvmaddz.x %0, %3, %1z"
            : "=j"(sum), "=&j"(product) : "j"(v), "j"(ones));
    return sum;
}

/* The area that holds the point, or else the closest one, and its distance; 0xFFFF for none. */
u16 nav_graph_find_area(const vu0_q *point, f32 *distance) {
    NavGraph *world = nav_graph;
    s32 best;
    NavArea *area, *end;
    f32 inside, outside;
    s32 i;

    if (world == 0) {
        return 0xFFFF;
    }
    best = 0xFFFF;
    inside = outside = 1000000.0f;
    area = world->areas;
    end = area + world->area_count;

    for (i = 0; area < end; area++, i++) {
        vu0_q saved[1], where;
        if ((area->f2 ^ 1) & 1) {
            continue;
        }
        if (area->f0 == 5) {
            continue;
        }
        if (shape_contains_point(area, point, &where)) {
            register vu0_q ones __asm__("vf3"); /* FAKEMATCH: a pin; loop.c moves the ones of any other variable out of the loop and spills them, and local-alloc gives them $vf2. */
            vu0_q d;

            __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(ones));
            d = length_squared(vu0_sub_xyz(*point, area->position), ones);

            saved[0] = d;
            if (vu0_read_x(d) < inside) {
                best = i;
                outside = 0.0f;
                inside = vu0_read_x_again(d);
            }
        } else if (0.0f < outside) {
            f32 d = shape_scaled_distance_squared(area, point, &where);
            if (d < outside) {
                outside = d;
                best = i;
            }
        }
    }
    if (distance != 0) {
        *distance = 0.0f < outside ? sqrt_asm(outside) : 0.0f;
    }
    return best;
}
