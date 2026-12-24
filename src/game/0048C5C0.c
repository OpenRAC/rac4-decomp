/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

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

extern s32 D_002214D8;
extern Volume *D_00221478;
extern s32 D_0022147C;
extern Volume *D_0022148C;
extern s32 D_00221490;
extern Volume *D_00221494;
extern s32 D_00221498;
extern s32 D_0022149C;
extern Path *D_0026F640[];

extern void *func_0048B818(s32, u8 **, u8 *);
extern void func_00453608(void *, s32, s32);
extern s32 func_0048B840(u8 *, u8 **, u8 *);
extern s32 func_0048B968(u8 *, u8 **, u8 *);
extern s32 func_0048BA50(u8 *, u8 **, u8 *);
extern s32 func_0048BB38(u8 *, u8 **, u8 *);
extern s32 func_0048BC20(u8 *, u8 **, u8 *);
extern s32 func_0048BD08(u8 *, u8 **, u8 *);
extern s32 func_0048BDF0(u8 *, u8 **, u8 *);
extern s32 func_0048BEC0(u8 *, u8 **, u8 *);
extern s32 func_0048BF90(u8 *, u8 **, u8 *);
extern s32 func_0048C078(u8 *, u8 **, u8 *);
extern s32 func_0048C160(u8 *, u8 **, u8 *);
extern s32 func_0048C248(u8 *, u8 **, u8 *);
extern s32 func_0048C330(u8 *, u8 **, u8 *);
extern s32 func_0048C440(u8 *, u8 **, u8 *);

static __inline__ Graph *graph(void) {
    return (Graph *)D_002214D8;
}

/* Reads the parts of the graph behind the cursor; not 0 when the memory does not suffice. */
static __inline__ s32 load(u8 *data, u8 **cursor, u8 *limit) {
    s32 *head = (s32 *)data;
    s32 failed;

    D_002214D8 = (s32)func_0048B818(sizeof(Graph), cursor, limit);
    if (D_002214D8 != 0) {
        func_00453608((void *)D_002214D8, 0, sizeof(Graph));
        graph()->version = head[0];
        failed = func_0048B840(data + head[4], cursor, limit);
        failed |= func_0048B968(data + head[5], cursor, limit);
        failed |= func_0048BA50(data + head[6], cursor, limit);
        failed |= func_0048BB38(data + head[7], cursor, limit);
        failed |= func_0048BC20(data + head[8], cursor, limit);
        failed |= func_0048BD08(data + head[9], cursor, limit);
        failed |= func_0048BDF0(data + head[10], cursor, limit);
        failed |= func_0048BEC0(data + head[11], cursor, limit);
        failed |= func_0048BF90(data + head[12], cursor, limit);
        failed |= func_0048C078(data + head[13], cursor, limit);
        failed |= func_0048C160(data + head[14], cursor, limit);
        failed |= func_0048C248(data + head[15], cursor, limit);
        failed |= func_0048C330(data + head[17], cursor, limit);
        failed |= func_0048C440(data + head[18], cursor, limit);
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

    for (k = 0; k < D_0022147C; k++) {
        if (!apart(D_00221478[k].position, node->position)) {
            node->target = k;
            return k;
        }
    }
    return k;
}

static __inline__ s32 find_sphere(Node *node) {
    s32 k;

    for (k = 0; k < D_00221490; k++) {
        if (!apart(D_0022148C[k].position, node->position)) {
            node->target = k;
            return k;
        }
    }
    return k;
}

static __inline__ s32 find_cylinder(Node *node) {
    s32 k;

    for (k = 0; k < D_00221498; k++) {
        if (!apart(D_00221494[k].position, node->position)) {
            node->target = k;
            return k;
        }
    }
    return k;
}

static __inline__ s32 find_path(Node *node) {
    s32 k;

    for (k = 0; k < D_0022149C; k++) {
        if (!apart(middle(D_0026F640[k]), node->position)) {
            node->target = k;
            return k;
        }
    }
    return k;
}

/* Loads the level's navigation graph behind the cursor and checks that every node still stands on the volume or path
 * it names; when one does not, looks all of them up again by position. Gives the new end of the memory, or the old one
 * after a long wait when the data does not fit. */
u8 *func_0048C5C0(u8 *data, u8 *start, u8 *limit) {
    u8 *cursor = start + (-((s32)start & 0xF) & 0xF);
    volatile s32 wait; /* volatile: a delay counter: only so do its empty loops stay, and in memory */
    Node *node;
    s32 i;
    s32 k;
    s32 stale;
    s32 missing;

    if (load(data, &cursor, limit)) {
        STALL(4);
        D_002214D8 = 0;
        return start;
    }
    stale = 0;
    for (i = 0, node = graph()->nodes; i < graph()->count && !stale; i++, node++) {
        switch (node->kind) {
        case 1:
            k = graph()->cuboids[node->target];
            if (k > D_0022147C || apart(D_00221478[k].position, node->position)) {
                stale = 1;
            } else {
                node->target = k;
            }
            break;
        case 2:
            k = graph()->spheres[node->target];
            if (k > D_00221490 || apart(D_0022148C[k].position, node->position)) {
                stale = 1;
            } else {
                node->target = k;
            }
            break;
        case 3:
            k = graph()->cylinders[node->target];
            if (k > D_00221498 || apart(D_00221494[k].position, node->position)) {
                stale = 1;
            } else {
                node->target = k;
            }
            break;
        case 4:
        case 5: {
            s32 path = graph()->paths[node->target];

            if (path > D_0022149C) {
                stale = 1;
            } else if (apart(middle(D_0026F640[path]), node->position)) {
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
                if (found >= D_0022147C) {
                    missing = 1;
                }
                break;
            case 2:
                found = find_sphere(lost);
                if (found >= D_00221490) {
                    missing = 1;
                }
                break;
            case 3:
                found = find_cylinder(lost);
                if (found >= D_00221498) {
                    missing = 1;
                }
                break;
            case 4:
            case 5:
                found = find_path(lost);
                if (found >= D_0022149C) {
                    missing = 1;
                }
                break;
            }
        }
    }
    if (missing) {
        STALL(9);
        D_002214D8 = 0;
        return start;
    }
    *(s32 *)(D_002214D8 + 0x3058) = graph()->count;
    graph()->loaded = 1;
    return cursor;
}
