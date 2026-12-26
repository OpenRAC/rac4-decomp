/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;
typedef struct {
    s32 kind;
    Moby *moby;
} Order;
typedef struct {
    u8 pad0[0x6BC];
    Order *order;
} Vars;
struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0xC];
    s16 oClass;
};
typedef struct {
    u8 pad0[0x2EC];
    Moby *held;
    u8 pad2F0[0x25CC - 0x2F0];
    s32 state;
    u8 pad25D0[0x2EF0 - 0x25D0];
    Moby *moby;
} Hero;

extern Hero *hero_pointers[10];
extern s32 func_00510CA8(Moby *);
extern Hero *mp_player_from_moby(Moby *);

static __inline__ Hero *hero_of(Moby *moby) {
    Hero *hero = mp_player_from_moby(moby);
    s32 i;

    if (!hero) {
        for (i = 0; hero = hero_pointers[i], i < 10; i++) {
            if (hero && hero->moby == moby) {
                break;
            }
        }
    }
    return hero;
}

static __inline__ vu0_q body(Moby *moby) {
    vu0_q v = vu0_add_z(moby->pos, vu0_const_x(0x3F800000));
    return vu0_set_w(v, vu0_w_bits(0x3FC00000));
}

static __inline__ vu0_q over(vu0_q v, vu0_q place) {
    f32 x = vec_x(place), y = vec_y(place);
    v = vu0_set_xy(v, vu0_join(vu0_quad_floats(x, y), vu0_pair_const(0, 0)));
    return vu0_add_w(v, vu0_const_x(0x3F800000));
}

/* Returns the ball that covers an object: a radius of 1.5 a little above it, wider and over the other object while it holds or is after one.
 * ball is read before it is set, as on the disc, when the object is neither a bot nor a player's. */
vu0_q moby_cover_sphere_get(Moby *moby) {
    vu0_q ball;

    if (!moby) {
        return 0;
    }
    if (moby->oClass == 0x268B) {
        Order *order = moby->vars->order;
        ball = body(moby);
        if (order && order->kind == 10 && order->moby) {
            ball = over(ball, order->moby->pos);
        }
    } else if (func_00510CA8(moby)) {
        Hero *hero = hero_of(moby);
        ball = body(moby);
        if (hero->state == 0x37 && hero->held) {
            ball = over(ball, hero->held->pos);
        }
    }
    return ball;
}
