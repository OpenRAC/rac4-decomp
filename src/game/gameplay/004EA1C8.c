/* cflags: @divpad -mvu0-use-vf0-vf6 -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0xD0];
    vu0_q fD0;
    u8 padE0[0x2F8 - 0xE0];
    s16 f2F8;
    u8 pad2FA[0x2EF0 - 0x2FA];
    u8 *f2EF0;
} Player;

extern Player *local_hero_get(s32);
extern s32 D_0021EE2C;
extern s32 D_0021EE28;
extern vu0_q D_002212D0;

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;
    vu0_q *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

static __inline__ vu0_q up_axis(void) {
    vu0_q axis[1];

    axis[0] = vu0_rotated_axis();
    return axis[0];
}

/* The up direction at a point: against gravity, away from a centre, or straight up. */
void func_004EA1C8(vu0_q *pos, vu0_q *out, Player *player) {
    if (player == NULL) {
        player = local_hero_get(0);
    }
    if (player->f2F8 != 0 && D_0021EE2C == 0) {
        *out = *(vu0_q *)(player->f2EF0 + 0xE0);
    } else if (D_0021EE2C != 0) {
        *out = vu0_sub_xyz(D_002212D0, *pos);
        *out = vu0_set_z(*out, vu0_const_x(0));
        *out = unit_of(*out);
    } else if (D_0021EE28 != 0) {
        vu0_q centre = player->fD0;
        f32 length = 1.0f;

        if (vec_w(centre) > 0.0f) {
            length = -1.0f;
        }
        *out = vu0_sub_xyz(centre, *pos);
        *out = vu0_resize_copy(vu0_copy(*out), length);
    } else {
        *out = up_axis();
    }
}
