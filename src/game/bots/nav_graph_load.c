/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u16 kind;
    u8 pad02[0xA];
    s32 target;
    vu0_q position;
} Node;

typedef struct {
    u8 pad0000[0x3000];
    s32 version;
    u8 pad3004[0x3014 - 0x3004];
    s32 count;
    Node *nodes;
    u8 pad301C[0x3050 - 0x301C];
    s32 loaded;
    u8 pad3054[4];
    s32 total;
    u8 pad305C[4];
    s32 *cuboids;
    u8 pad3064[4];
    s32 *spheres;
    u8 pad306C[4];
    s32 *cylinders;
    u8 pad3074[4];
    s32 *paths;
} Graph;

typedef struct {
    vu0_q rows[3];
    vu0_q position;
    u8 pad40[0x40];
} Volume;

typedef struct {
    s32 count;
    u8 pad04[0xC];
    vu0_q points[1];
} Path;

extern s32 nav_graph;
extern Volume *level_cuboids;
extern s32 cuboid_count;
extern Volume *level_spheres;
extern s32 sphere_count;
extern Volume *level_cylinders;
extern s32 cylinder_count;
extern s32 spline_count;
extern Path *level_splines[];

extern void *nav_graph_alloc(s32, u8 **, u8 *);
extern void fill_words(void *, s32, s32);
extern s32 nav_graph_load_groups(u8 *, u8 **, u8 *);
extern s32 nav_graph_load_nodes(u8 *, u8 **, u8 *);
extern s32 nav_graph_load_exits(u8 *, u8 **, u8 *);
extern s32 nav_graph_load_gates(u8 *, u8 **, u8 *);
extern s32 nav_graph_load_group_routes(u8 *, u8 **, u8 *);
extern s32 nav_graph_load_node_routes(u8 *, u8 **, u8 *);
extern s32 nav_graph_load_group_route_index(u8 *, u8 **, u8 *);
extern s32 nav_graph_load_node_route_index(u8 *, u8 **, u8 *);
extern s32 nav_graph_load_cuboid_ids(u8 *, u8 **, u8 *);
extern s32 nav_graph_load_sphere_ids(u8 *, u8 **, u8 *);
extern s32 nav_graph_load_cylinder_ids(u8 *, u8 **, u8 *);
extern s32 nav_graph_load_spline_ids(u8 *, u8 **, u8 *);
extern s32 nav_graph_load_area_exits(u8 *, u8 **, u8 *);
extern s32 nav_graph_load_areas(u8 *, u8 **, u8 *);

static __inline__ Graph *graph(void) {
    return (Graph *)nav_graph;
}

/* Reads the parts of the graph behind the cursor; not 0 when the memory does not suffice. */
static __inline__ s32 load(u8 *data, u8 **cursor, u8 *limit) {
    s32 *head = (s32 *)data;
    s32 failed;

    nav_graph = (s32)nav_graph_alloc(sizeof(Graph), cursor, limit);
    if (nav_graph != 0) {
        fill_words((void *)nav_graph, 0, sizeof(Graph));
        graph()->version = head[0];
        failed = nav_graph_load_groups(data + head[4], cursor, limit);
        failed |= nav_graph_load_nodes(data + head[5], cursor, limit);
        failed |= nav_graph_load_exits(data + head[6], cursor, limit);
        failed |= nav_graph_load_gates(data + head[7], cursor, limit);
        failed |= nav_graph_load_group_routes(data + head[8], cursor, limit);
        failed |= nav_graph_load_node_routes(data + head[9], cursor, limit);
        failed |= nav_graph_load_group_route_index(data + head[10], cursor, limit);
        failed |= nav_graph_load_node_route_index(data + head[11], cursor, limit);
        failed |= nav_graph_load_cuboid_ids(data + head[12], cursor, limit);
        failed |= nav_graph_load_sphere_ids(data + head[13], cursor, limit);
        failed |= nav_graph_load_cylinder_ids(data + head[14], cursor, limit);
        failed |= nav_graph_load_spline_ids(data + head[15], cursor, limit);
        failed |= nav_graph_load_area_exits(data + head[17], cursor, limit);
        failed |= nav_graph_load_areas(data + head[18], cursor, limit);
    } else {
        failed = 1;
    }
    return failed;
}

/* Counts to 70 million once for each number from code to 1, twice at the middle one. */
#define STALL(code)                                          \
    {                                                        \
        s32 step;                                            \
        s32 n;                                               \
                                                             \
        wait = 4;                                            \
        for (step = code; step > 0; step--) {                \
            for (wait = 0; wait < 70000000; wait++) {        \
            }                                                \
            if (step == (code + 1) / 2) {                    \
                for (wait = 0; wait < 70000000; wait++) {    \
                }                                            \
            }                                                \
            for (n = 10; n > step; n--) {                    \
            }                                                \
        }                                                    \
    }

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ void add_to(vu0_q *sum, vu0_q *v) {
    *sum = vu0_add_xyz(*sum, *v);
}

/* The mean of a path's points. */
static __inline__ vu0_q middle(Path *path) {
    vu0_q sum = join(vu0_xy_const(0, 0), vu0_z_const(0));
    s32 i;

    for (i = 0; i < path->count; i++) {
        add_to(&sum, &path->points[i]);
    }
    return vu0_scale_xyz(sum, vu0_float_x(1.0f / i));
}

/* Whether two points differ by more than 0.01 on an axis. */
static __inline__ s32 apart(vu0_q a, vu0_q b) {
    return vu0_moved(a, b, vu0_const_x(0x3C23D70A));
}

/* Look a node up by position: gives the volume or path that it stands on, or the count when there is none. */
static __inline__ s32 find_cuboid(Node *node) {
    s32 k;

    for (k = 0; k < cuboid_count; k++) {
        if (!apart(level_cuboids[k].position, node->position)) {
            node->target = k;
            return k;
        }
    }
    return k;
}

static __inline__ s32 find_sphere(Node *node) {
    s32 k;

    for (k = 0; k < sphere_count; k++) {
        if (!apart(level_spheres[k].position, node->position)) {
            node->target = k;
            return k;
        }
    }
    return k;
}

static __inline__ s32 find_cylinder(Node *node) {
    s32 k;

    for (k = 0; k < cylinder_count; k++) {
        if (!apart(level_cylinders[k].position, node->position)) {
            node->target = k;
            return k;
        }
    }
    return k;
}

static __inline__ s32 find_path(Node *node) {
    s32 k;

    for (k = 0; k < spline_count; k++) {
        if (!apart(middle(level_splines[k]), node->position)) {
            node->target = k;
            return k;
        }
    }
    return k;
}

/* Loads the level's navigation graph behind the cursor and checks that every node still stands on the volume or path
 * it names; when one does not, looks all of them up again by position. Gives the new end of the memory, or the old one
 * after a long wait when the data does not fit. */
u8 *nav_graph_load(u8 *data, u8 *start, u8 *limit) {
    u8 *cursor = start + (-((s32)start & 0xF) & 0xF);
    volatile s32 wait; /* volatile: a delay counter: only so do its empty loops stay, and in memory */
    Node *node;
    s32 i;
    s32 k;
    s32 stale;
    s32 missing;

    if (load(data, &cursor, limit)) {
        STALL(4);
        nav_graph = 0;
        return start;
    }
    stale = 0;
    for (i = 0, node = graph()->nodes; i < graph()->count && !stale; i++, node++) {
        switch (node->kind) {
        case 1:
            k = graph()->cuboids[node->target];
            if (k > cuboid_count || apart(level_cuboids[k].position, node->position)) {
                stale = 1;
            } else {
                node->target = k;
            }
            break;
        case 2:
            k = graph()->spheres[node->target];
            if (k > sphere_count || apart(level_spheres[k].position, node->position)) {
                stale = 1;
            } else {
                node->target = k;
            }
            break;
        case 3:
            k = graph()->cylinders[node->target];
            if (k > cylinder_count || apart(level_cylinders[k].position, node->position)) {
                stale = 1;
            } else {
                node->target = k;
            }
            break;
        case 4:
        case 5: {
            s32 path = graph()->paths[node->target];

            if (path > spline_count) {
                stale = 1;
            } else if (apart(middle(level_splines[path]), node->position)) {
                stale = 1;
            }
            if (!stale) {
                node->target = graph()->paths[node->target];
            }
            break;
        }
        }
    }
    missing = 0;
    if (stale) {
        Node *lost;
        s32 n;
        s32 found;

        for (n = 0, lost = graph()->nodes; n < graph()->count && !missing; n++, lost++) {
            switch (lost->kind) {
            case 1:
                found = find_cuboid(lost);
                if (found >= cuboid_count) {
                    missing = 1;
                }
                break;
            case 2:
                found = find_sphere(lost);
                if (found >= sphere_count) {
                    missing = 1;
                }
                break;
            case 3:
                found = find_cylinder(lost);
                if (found >= cylinder_count) {
                    missing = 1;
                }
                break;
            case 4:
            case 5:
                found = find_path(lost);
                if (found >= spline_count) {
                    missing = 1;
                }
                break;
            }
        }
    }
    if (missing) {
        STALL(9);
        nav_graph = 0;
        return start;
    }
    *(s32 *)(nav_graph + 0x3058) = graph()->count;
    graph()->loaded = 1;
    return cursor;
}
