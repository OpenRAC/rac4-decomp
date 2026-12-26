/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0xC0 - 0x20];
    vu0_q mtx[3];
} Moby;

typedef struct {
    f32 f[8];
} Rows;

extern const Rows D_003B3780;
extern vu0_q item_dropship_exhaust_spark_positions[];
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
f32 item_dropship_exhaust_glow_base_size = 1.0f;
extern f32 item_dropship_glow_max_size[1];
s32 D_002227F0 = 0x60;
f32 D_002227F4 = 0.1f;

extern void draw_set_default_test(void);
extern f32 rand_range(f32, f32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern f32 lerp_float(f32, f32, f32);
extern void effect_draw_refracting_glow(const vu0_q *, s32, f32, f32, f32, void *);

/* The quadword of two halves. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* A random place on the line of one nozzle: even ones on the left, odd ones on the right. */
static __inline__ vu0_q nozzle_place(const Rows *rows, s32 i, const f32 *side, f32 near, f32 far) {
    f32 x = *side, row;

    if (!(i & 1)) {
        x = -*side;
    }
    row = rows->f[i / 4];
    return vector_lerp(join(vu0_xy_mixed(x, row), vu0_z_float_q(near)), join(vu0_xy_mixed(0.0f, row), vu0_z_float_q(far)), rand_range(0.0f, 1.0f));
}

/* A point moved up or down by chance. */
static __inline__ vu0_q shaken(const vu0_q *v) {
    f32 y = rand_range(-0.4f, 0.4f);

    return vu0_add_xyz(*v, join(vu0_xy_mixed(0, y), vu0_z_const(0)));
}

/* Moves the sparks below a ship, 32 behind its nozzles and 10 under it, and draws each as a billboard. */
void item_dropship_draw_exhaust_sparks(Moby *moby) {
    f32 side = 2.9f, near = -5.63f, far = -6.76f;
    Rows rows = D_003B3780;
    s32 i, j;

    if (multiplayer_match_mode == 0 && coop_campaign_active == 1) {
        return;
    }
    draw_set_default_test();
    for (i = 0; i < 32; i++) {
        vu0_q at, end;

        if (-8.0f > vu0_read_z(item_dropship_exhaust_spark_positions[i])) {
            at = nozzle_place(&rows, i, &side, near, far);
            end = shaken(&at);
        } else {
            vu0_q to;

            at = vu0_add_xyz(item_dropship_exhaust_spark_positions[i], join(vu0_xy_const(0, 0), vu0_z_const(0xBE800000)));
            to = nozzle_place(&rows, i, &side, near, far);
            end = shaken(&to);
        }
        item_dropship_exhaust_spark_positions[i] = at;
        at = vu0_turn(at, moby->mtx);
        at = vu0_add_xyz(at, moby->pos);
        vu0_turn_dead(end, moby->mtx);
        effect_draw_refracting_glow(&at, D_002227F0, lerp_float(item_dropship_exhaust_glow_base_size, item_dropship_glow_max_size[0], 0.5f), D_002227F4, 0.08f, 0);
    }
    for (j = 32; j < 42; j++) {
        vu0_q at;

        if (-26.4f > vu0_read_y(item_dropship_exhaust_spark_positions[j])) {
            f32 x, y, z;

            at = !(j & 1) ? join(vu0_xy_const(0x3FC00000, 0xC1BA6666), vu0_z_const(0x3F000000)) : join(vu0_xy_const(0xBFC00000, 0xC1BA6666), vu0_z_const(0x3F000000));
            x = rand_range(-1.4f, 1.4f);
            y = rand_range(-1.4f, 1.4f);
            z = rand_range(-1.8f, 1.8f);
            at = vu0_add_xyz(at, vu0_join(vu0_xy_floats(x, y), vu0_z_float_q(z)));
        } else {
            at = vu0_add_xyz(item_dropship_exhaust_spark_positions[j], join(vu0_xy_const(0, 0xBE99999A), vu0_z_const(0)));
        }
        item_dropship_exhaust_spark_positions[j] = at;
        at = vu0_turn(at, moby->mtx);
        at = vu0_add_xyz(at, moby->pos);
        effect_draw_refracting_glow(&at, D_002227F0, lerp_float(item_dropship_exhaust_glow_base_size, item_dropship_glow_max_size[0], 0.5f), D_002227F4, 0.08f, 0);
    }
}
