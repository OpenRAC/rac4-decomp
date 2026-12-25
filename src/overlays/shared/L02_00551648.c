/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xA8];
    void (*draw)(void *);
} Piece;

typedef struct {
    u8 pad0[0xC0];
    vu0_q basis[3];
} Moby;

extern s32 D_0021E748;

extern f32 func_00472690(void);
extern f32 func_004725D8(f32, f32);
extern Piece *func_0043DAF0(void *, s32, s32, s32, vu0_q, void *, vu0_q, s32, f32, f32, s32, s32, s32, s32);
extern void func_L02_004032A0(void *);

static inline void split(vu0_q lanes, f32 *pair) {
    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
}

static inline void turn_by(vu0_q *v, const vu0_q *m) {
    *v = vu0_turn_xyz(*v, m);
}

static __inline__ void add_to(vu0_q *a, const vu0_q *b) {
    *a = vu0_add_xyz(*a, *b);
}

/* Throws a spinning piece from a moby, in a random flat direction with a random rise; velocity's w is
 * read before it is set, as on the disc. */
void func_L02_00551648(Moby *moby, s32 kind, vu0_q scale, const vu0_q *color, vu0_q position, s32 flags)
{
    vu0_q tint[1];
    register vu0_q *light __asm__("$18") = tint; /* FAKEMATCH: a pin; tint's address and flags tie in uses and life, the allocator then takes flags first for $18. */

    struct { f32 x, y; } pair;
    vu0_q velocity;
    f32 angle;
    f32 speed;
    s32 vf15;
    f32 spin;
    Piece *piece;

    tint[0] = *color;
    angle = func_00472690();
    speed = func_004725D8(3.0f, 6.0f) * (1.0f / 60.0f);
    split(vu0_call_c60(angle, vf15), &pair.x);
    velocity = vu0_set_xyz(velocity, vu0_pack(vu0_pair_floats(pair.y * speed, pair.x * speed), vu0_pair_const(0, 0)));
    velocity = vu0_set_z(velocity, vu0_float_here(func_004725D8(3.0f, 6.0f) * (1.0f / 60.0f)));
    if (D_0021E748 != 0) {
        turn_by(&velocity, moby->basis);
    }
    add_to(&position, &velocity);
    spin = func_004725D8(90.0f, 270.0f);
    piece = func_0043DAF0(moby, 2, kind, flags, scale, light, position, 0xFF, spin, func_004725D8(25.0f, 30.0f), 0xB4, 0, 0x80, 0);
    if (piece != 0) {
        piece->draw = func_L02_004032A0;
    }
}
