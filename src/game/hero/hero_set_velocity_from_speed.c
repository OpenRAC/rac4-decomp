/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad000[0x20];
    vu0_q basis[4];
    u8 pad060[0xB8 - 0x60];
    f32 yaw;
    u8 pad0BC[0x130 - 0xBC];
    vu0_q velocity;
    u8 pad140[0x2D4 - 0x140];
    f32 pitch;
    u8 pad2D8[0x1784 - 0x2D8];
    f32 speed;
    u8 pad1788[0x2659 - 0x1788];
    u8 floating;
} Hero;

extern s32 D_00222010[2];
extern vu0_q vector_from_angles(void *, f32, f32, f32);

/* The vector (cos, sin, 0) of an angle times a length. */
static __inline__ vu0_q ahead(f32 angle, f32 length) {
    f32 pair[2];
    f32 s, c;
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    s = pair[0];
    c = pair[1];
    return vu0_join(vu0_quad_floats(c * length, s * length), vu0_pair_const(0, 0));
}
/* v by the four rows of m. */
static __inline__ vu0_q turn_by(const vu0_q *m, vu0_q v) {
    vu0_q r[1];
    r[0] = vu0_turn4(v, m);
    return r[0];
}

/* Sets the hero's velocity from his speed and a yaw, his own yaw where angle is above pi: along the yaw in the frame of
 * basis while he floats, else along the yaw and his pitch. dir is read before it is set, as on the disc: only its w is
 * left, and it only reaches the fourth row. */
void hero_set_velocity_from_speed(Hero *hero, f32 wanted_yaw) {
    f32 yaw = hero->yaw;
    f32 speed;
    vu0_q velocity;

    if (wanted_yaw <= 3.1415927f) {
        yaw = wanted_yaw;
    }
    speed = hero->speed;
    if (hero->floating != 0) {
        vu0_q dir;
        velocity = turn_by(hero->basis, vu0_set_xyz(dir, ahead(0.0f, speed)));
    } else {
        velocity = vector_from_angles(D_00222010, speed, yaw, hero->pitch);
    }
    hero->velocity = velocity;
}
