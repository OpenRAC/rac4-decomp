/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct Player Player;

typedef struct {
    u8 pad00[0x3C];
    s32 (*f3C)(Player *, s32, s32, s32, s32);
} PlayerCalls;

struct Player {
    u8 pad00[0x14];
    PlayerCalls *calls;
    u8 pad18[0xA0 - 0x18];
    vu0_q position;
    u8 padB0[0x2F10 - 0xB0];
    s32 f2F10;
};

extern vu0_q D_0022CD80[2];
extern Player *D_00362C38[];

extern void func_L15_004A0E90(vu0_q);
extern void func_L01_00520A98(s32, vu0_q, vu0_q *, s32, s32, s32);
extern void func_L01_00520938(s32, vu0_q);
extern void func_L01_005209A0(s32, vu0_q *);
extern f32 func_004725D8(f32, f32);
extern s32 func_00472590(s32, s32);
extern s32 func_0047BDC0(f32, vu0_q, f32 *);

/* One row of a matrix from three floats, with 0 in w. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The three rows of the turn about x, y and z. */
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* A quadword from its two halves. */
static __inline__ vu0_q pack(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* A vector with its x, y and z set to a direction on the ground plane. */
static __inline__ vu0_q flat_direction(vu0_q v, f32 length, f32 angle) {
    f32 heading[2];
    vu0_q lanes, flat;
    s32 vf15;
    f32 x, y;

    lanes = vu0_call_c60(angle, vf15);
    heading[0] = vec_x(lanes);
    heading[1] = vec_x(__builtin_prot3w(lanes));
    x = heading[0];
    y = heading[1];
    x *= length;
    y *= length;
    flat = vu0_join(vu0_quad_floats(y, x), vu0_pair_const_q(0, 0));
    return vu0_set_xyz(v, flat);
}

/* A step straight up. */
static __inline__ vu0_q lift(f32 height) {
    return pack(vu0_xy_const(0, 0), vu0_z_float_q(height));
}

/* Three angles to four floats. */
static __inline__ void set_angle(f32 *angle, f32 x, f32 y, f32 z) {
    f32 w = 0.0f;

    angle[0] = x;
    angle[1] = y;
    angle[2] = z;
    angle[3] = w;
}

/* v times a matrix of four rows. */
static __inline__ vu0_q transform(vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    return r[0];
}

/* A random spot 20 to 40 units from a player, up to 5 units above it. (The do { } while (0) keeps its first call behind
 * the test of the spot before.) */
static __inline__ vu0_q spot_near(vu0_q target, Player *player) {
    f32 length, turn, height;
    vu0_q above;

    do {
        length = func_004725D8(20.0f, 40.0f);
    } while (0);
    turn = func_00472590(0, 360) * 0.017453292f;
    target = flat_direction(target, length, turn);
    height = func_004725D8(0.0f, 5.0f);
    above = player->position;
    above = vu0_add_xyz(above, lift(height));
    return vu0_add_xyz(target, above);
}

/* Shows the falling meteors to every player: the camera looks at them for two seconds, tilted, and two meteors start at
 * random spots around each. target is read before it is set, as on the disc: only its w is left. */
void func_L15_004A1150(void) {
    Player *player;
    s32 i, j;

    for (i = 0, player = D_00362C38[0]; i < 10; i++, player = D_00362C38[i]) {
        if (player != 0) {
            vu0_q look[1];
            f32 angle[4];
            vu0_q m[4];
            vu0_q target;

            player->calls->f3C(player, 0x39, 1, 0, 1);
            player->calls->f3C(player, 0x71, 1, 0, 1);
            func_L01_00520A98(player->f2F10, D_0022CD80[0], &D_0022CD80[1], 4, 0x78, 0);
            func_L01_00520938(player->f2F10,
                                vu0_add_xyz(D_0022CD80[0], pack(vu0_xy_const(0, 0), vu0_z_const(0xBFC00000))));
            look[0] = D_0022CD80[1];
            set_angle(angle, 0.0f, 0.69813168f, 0.0f);
            vu0_store_unit(&m[3]);
            euler_basis(m, angle);
            look[0] = transform(look[0], m);
            func_L01_005209A0(player->f2F10, look);
            for (j = 0; j < 2; j++) {
                for (target = spot_near(target, player); func_0047BDC0(100.0f, target, 0) == -1;
                     target = spot_near(target, player)) {
                }
                func_L15_004A0E90(target);
            }
        }
    }
}
