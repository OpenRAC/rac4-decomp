/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    s32 f0;
    f32 range;
    u8 pad8[8];
    f32 center[4];
} CollisionSphere;

typedef struct {
    s32 f0;
    s32 size;
    u8 pad8[8];
    CollisionSphere spheres[1];
} CollisionSphereTable;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0x50];
    f32 scale;
    u8 pad74[0x24];
    CollisionSphereTable *table;
    u8 pad9C[0x24];
    vu0_q basis[4];
} Moby;

static __inline__ void copy_rows(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = vu0_axis_w();
}

static __inline__ void store(f32 *p, vu0_q v) {
    *(vu0_q *)p = v;
}

/* Stores a sphere of the object's table: a world point in the object's own axes, its radius and its range, all in model units. */
void moby_set_collision_sphere(Moby *moby, s32 index, vu0_q *center, f32 radius, f32 range) {
    u8 *data = (u8 *)moby->table;

    if (index < ((CollisionSphereTable *)data)->size >> 5) {
        vu0_q inverse[4];
        vu0_q local[1];
        vu0_q offset, p;
        f32 scale;

        data += index * sizeof(CollisionSphere) + 0x10;

        copy_rows(inverse, moby->basis);
        scale = 1024.0f / moby->scale;
        p = moby->pos;
        offset = *center;
        vu0_transpose(inverse, inverse);
        offset = vu0_sub_xyz(offset, p);
        local[0] = vu0_turn4(offset, inverse);
        *(vu0_q *)((CollisionSphere *)data)->center = vu0_scale_xyz(local[0], vu0_float_x(scale));
        ((CollisionSphere *)data)->range = range * scale;
        ((CollisionSphere *)data)->center[3] = radius * scale;
    }
}
