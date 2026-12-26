/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"

typedef struct Moby {
    u8 pad00[0xA8];
    void (*update)(struct Moby *);
    u8 padAC[0x14];
    vu0_q rows[3];
} Moby;

typedef struct {
    f32 f[4];
} __attribute__((aligned(16))) Turn;

extern s32 moby_debris_piece_turn_with_moby[2];
extern f32 rand_angle_pal(void);
extern f32 rand_range_pal(f32, f32);
extern Moby *moby_spawn_debris(Moby *, s32, s32, s32, vu0_q, void *, vu0_q, s32, f32, f32, s32, s32, s32, s32);
extern void humming_debris_part_update(Moby *);

static __inline__ void flat_direction(vu0_q *direction, f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    *direction = vu0_set_xyz(*direction, vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0)));
}

static __inline__ void set_z(vu0_q *v, vu0_q z) {
    *v = vu0_set_z(*v, z);
}

static __inline__ void add_to(vu0_q *v, vu0_q delta) {
    *v = vu0_add_xyz(*v, delta);
}

/* Throws a piece of the given class off in a random direction, turned by the moby's own rows in some game modes.
 * turn is a struct by value: the caller hands over its address, and the copy at the start of the stack is the compiler's.
 * offset is read before it is set, as on the disc: only its w is left. */
void moby_throw_debris_piece(Moby *moby, s32 class_id, vu0_q position, Turn turn, vu0_q velocity, s32 arg5) {
    vu0_q offset;
    f32 angle, length;
    f32 spin;
    Moby *piece;

    angle = rand_angle_pal();
    length = rand_range_pal(3.0f, 6.0f) * 0.020000001f;
    flat_direction(&offset, angle, length);
    set_z(&offset, vu0_float_x(rand_range_pal(3.0f, 6.0f) * 0.020000001f));
    if (moby_debris_piece_turn_with_moby[0] != 0) {
        offset = vu0_turn_xyz(offset, moby->rows);
    }
    add_to(&velocity, offset);
    spin = rand_range_pal(90.0f, 270.0f);
    piece = moby_spawn_debris(moby, 2, class_id, arg5, position, &turn, velocity, 0xFF, spin, rand_range_pal(25.0f, 30.0f), 0xB4, 0, 0x80, 0);
    if (piece != 0) {
        piece->update = humming_debris_part_update;
    }
}
