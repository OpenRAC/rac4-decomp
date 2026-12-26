/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x24];
    f32 scale;
} MobyClass;

typedef struct {
    s32 timer;
    f32 damage;
    f32 speed;
    u8 pad0C[4];
    vu0_q velocity;
    u8 pad20[0x10];
    u8 trail[0x10];
} Orb;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    MobyClass *class_data;
    u8 pad28[0x30 - 0x28];
    u8 update_dist;
    u8 f31;
    s16 draw_dist;
    u16 flags;
    u8 pad36[0x70 - 0x36];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    Orb *vars;
    u8 padB0[0xB8 - 0xB0];
    void *owner;
    u8 padBC[0xC0 - 0xBC];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

extern Moby *moby_spawn(s32, s32);
extern f32 rand_angle(void);
extern f32 math_atan2(f32, f32);
extern void copy_aligned(void *, const void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_00476C38(void *);
extern void moby_update_bounds(Moby *);

s32 artillery_shell_rise_frames = 0x50;
typedef struct {
    f32 value;
} FloatSetting;
FloatSetting artillery_shell_size_scale = {2.0f};
u32 artillery_shell_trail_colors[2] = {0x70606060, 0x506070};

/* Returns the length of a vector as a quadword. */
static __inline__ vu0_q length_xyz(vu0_q v) {
    vu0_q saved[2];
    vu0_q product = vu0_square(v);

    saved[1] = vu0_sqrt_slot_into(vu0_sum_xyz(product, vu0_ones()), saved, product);
    return saved[1];
}

/* Returns the horizontal length of a vector. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt_slot_x(vu0_sum_xy(vu0_mul(v, v)), &saved[0]);

    saved[1] = root;
    return vu0_read_x(root);
}

/* Builds the moby's three axes from three Euler angles. */
static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}



/* Spawns an orb that flies along a direction, turned to face it; a negative damage marks one aimed at the hero. */
Moby *artillery_shell_spawn_l05(void *owner, vu0_q *position, vu0_q *velocity, f32 damage, s32 aimed) {
    Moby *moby = moby_spawn(0x1D37, 0x50);
    Orb *shell;

    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->f31 = 1;
        moby->owner = owner;
        moby->state = 0;
        shell = moby->vars;
        func_00476C38(moby);
        moby->position = *position;
        shell->velocity = *velocity;
        vu0_store_x(&shell->speed, length_xyz(*velocity));
        shell->damage = damage;
        if (aimed) {
            shell->damage = -damage;
        }
        moby_set_state(moby, 1, -1);
        shell->timer = artillery_shell_rise_frames;
        moby->flags |= 0x100;
        moby->angle[0] = rand_angle();
        moby->angle[2] = math_atan2(vec_x(*velocity), vec_y(*velocity));
        moby->angle[1] = -math_atan2(length_xy(*velocity), vu0_lane_z(*velocity));
        euler_basis(moby, moby->angle);
        moby->scale = moby->class_data->scale * artillery_shell_size_scale.value;
        copy_aligned(shell->trail, artillery_shell_trail_colors, 0x10);
        moby_update_bounds(moby);
    }
    return moby;
}
