/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_smoke_puff(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32);
extern void *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* Puts two half vectors together, the low one first. */
static __inline__ vu0_q join(vu0_q lo, vu0_q hi) { return pcpyld_asm(hi, lo); }

/* The vector at v brought to a length. */
static __inline__ vu0_q resized(const vu0_q *v, f32 length) {
    return vu0_resize_copy(*v, length);
}

/* Turns the direction at dir by a matrix; the result is it at a small random speed. */
static __inline__ vu0_q turn_to_speed(vu0_q *dir, const vu0_q *m) {
    vu0_q turned[1];

    *dir = turned[0] = vu0_turn4(*dir, m);
    return resized(dir, rand_range(0.3f, 0.5f));
}

/* Throws a small puff and a larger spark backwards out of a nozzle: the
 * direction is the matrix's backward axis at a random small speed. */
void ship_exhaust_spawn_puff(vu0_q pos, const vu0_q *matrix, f32 scale) {
    vu0_q m[4];
    vu0_q dir;
    u8 *puff;
    u8 *spark;
    vu0_q *from;
    vu0_q *way;

    dir = join(vu0_xy_const(0xBF800000, 0), vu0_z_const(0));
    m[0] = matrix[0];
    m[1] = matrix[1];
    m[2] = matrix[2];
    m[3] = matrix[3];
    dir = turn_to_speed(&dir, m);
    from = &pos;
    way = &dir;
    {
        s32 life = (s32)((f32)(rand_below(0x12) + 0x19) * scale);

        puff = particle_spawn_smoke_puff(from, way, 0x20606570, 0x202020, life, 0x15, (s32)((f32)rand_below(2) + 1050.0f), 0);
    }
    if (puff) {
        puff[9] = 0xF4;
    }
    dir = resized(&dir, rand_range(0.3f, 0.5f));
    spark = particle_spawn_size_color_blend(&pos, &dir, (s32)(scale * 20.0f), 0x1E, 0x80204070, 0, 210000.0f, 0.0f, 0.0f, 5);
    if (spark) {
        spark[9] = 0xF4;
    }
}
