/* cflags: -mvu0-use-vf0-vf4 @divpad -ffast-math */
#include "vu0.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    s32 count;
    u8 pad4[0xC];
    vu0_q points[1];
} Path;

typedef struct {
    u8 pad0[0x10];
    Path *path;
    u8 pad14[0xC];
} Entry;

typedef struct {
    s32 entry[4], from[4], to[4];
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern Path *level_splines[];
extern Entry *D_00221454;

/* The square root of a lane x. */
static __inline__ f32 root_of(vu0_q sum)
{
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* Store a length in the last lane of a point. */
static __inline__ void set_length(vu0_q *point, f32 length)
{
    *point = vu0_set_w(*point, vu0_w_float(length));
}

/* Set a path between two others and store the length of each step. */
void progress_mover_blend_rail(Moby *moby, s32 index, f32 part)
{
    Vars *vars = moby->vars;
    Entry *entry;
    Path *from, *to;
    s32 count, i, acc;

    if ((u32)index >= 4)
        return;
    if (vars->entry[index] == -1 || vars->from[index] == -1 || vars->to[index] == -1)
        return;
    entry = &D_00221454[vars->entry[index]];
    from = level_splines[vars->from[index]];
    to = level_splines[vars->to[index]];
    if (entry == 0 || from == 0 || to == 0)
        return;
    count = from->count;
    if (count > to->count)
        count = to->count;
    if (count > entry->path->count)
        count = entry->path->count;
    part = part < 1.0f ? part : 1.0f;
    part = part > 0.0f ? part : 0.0f;
    for (i = 0; i < count; i++) {
        vu0_q b = to->points[i];
        u32 at = i * 16 + (u32)entry->path;

        *(vu0_q *)(at + 16) = vu0_lerp_acc(from->points[i], b, vu0_float_here(part), acc);
        if (i != count - 1) {
            vu0_q b1 = *((vu0_q *)(i * 16 + (u32)entry->path) + 2), a1 = *((vu0_q *)(i * 16 + (u32)entry->path) + 1);

            set_length(&entry->path->points[i], root_of(vu0_sum_after(vu0_square(vu0_sub_xyz(a1, b1)), vu0_ones(), acc)));
        }
    }
}
