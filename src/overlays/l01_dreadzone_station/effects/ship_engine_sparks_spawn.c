/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    vu0_q r[3];
} Matrix;

extern s32 D_0023F670[];
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_smoke_puff(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32);
extern u8 *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

static __inline__ void glow(vu0_q *from, vu0_q *way) {
    s32 life = rand_below(0x12) + 0x19;
    u8 *part = particle_spawn_smoke_puff(from, way, 0x20606570, 0x202020, life, 0x15, (s32)(rand_below(2) + 1050.0f), 0);

    if (part) part[9] = 0x40;
}

static __inline__ void spark(vu0_q *from, vu0_q *way) {
    u8 *part = particle_spawn_size_color_blend(from, way, rand_int(0x14, 0x14), 0x1E, 0x80204070, 0, 157500.0f, 0.0f, 0.0f, 5);

    if (part) part[9] = 0x40;
}

/* Sends two bursts of sparks from a point along one axis of a matrix. */
void ship_engine_sparks_spawn(vu0_q pos, vu0_q *matrix) {
    vu0_q m[3];
    vu0_q direction;
    s32 kind;

    kind = D_0023F670[0]; m[0] = matrix[0]; m[1] = matrix[1]; m[2] = matrix[2];
    matrix = m;
    if (kind == 10) { vu0_q xy = vu0_xy_const(0x3F800000, 0); direction = vu0_join(xy, vu0_z_const(0)); } else { vu0_q xy = vu0_xy_const(0xBF800000, 0); direction = vu0_join(xy, vu0_z_const(0)); }
    direction = vu0_turn(direction, matrix);
    direction = vu0_resize_at(&direction, rand_range(0.3f, 0.5f));
    glow(&pos, &direction);
    /* FAKEMATCH: no instruction, one more use of pos's address. gcse keeps both addresses over the calls; sched1 sets the copy of pos's two
     * instructions before that of axis's, so pos lives longer with the same two uses and global.c would give it $s4, not $s3. */
    __asm__("" : : "r"(&pos));
    direction = vu0_resize_at(&direction, rand_range(0.3f, 0.5f));
    spark(&pos, &direction);
}
