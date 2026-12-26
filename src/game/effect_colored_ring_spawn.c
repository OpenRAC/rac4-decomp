#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef int u128 __attribute__((mode(TI)));
typedef struct {
    f32 x, y, z, w;
} Vec4 __attribute__((aligned(16)));

typedef struct {
    u8 pad00[0x24];
    f32 scale;
} MobyClass;

typedef struct {
    u8 pad00[0x10];
    u128 position;
    u8 pad20[4];
    MobyClass *cls;
    u8 pad28[8];
    u8 f30;
    u8 pad31;
    s16 f32_;
    u8 pad34[0x3C];
    f32 scale;
    u8 pad74[0x38];
    struct Vars *vars;
    u8 padB0[0x10];
    u8 matrix[0x30];
    u128 rotation;
} Moby;

struct Vars {
    f32 scale;
    f32 reach;
    f32 z;
    s32 colour;
    u8 fade;
};

extern Moby *moby_spawn(s32, s32);
extern void func_00476C38(Moby *);
extern void moby_set_rgb(Moby *, s32, s32, s32);
extern f32 rand_angle(void);
extern u128 gravity_get_direction(u128, s32);
extern void matrix_turn_half_away(void *, u128, void *);
extern void matrix_get_euler_angles(void *, void *);
extern void moby_update_bounds(Moby *);
extern s32 game_frame_count;
extern s32 D_0021EE28;

/* Spawns a coloured ring effect at a point, facing the given rotation or the local gravity. */
Moby *effect_colored_ring_spawn(Vec4 *pos, Vec4 *rotation, s32 colour, f32 scale, f32 reach) {
    u128 basis[3];
    Moby *moby;
    struct Vars *vars;
    s32 blue;

    moby = moby_spawn(0x307, 0x20);
    if (moby != 0) {
        vars = moby->vars;
        func_00476C38(moby);
        blue = (colour >> 16) & 0xFF;
        moby_set_rgb(moby, colour & 0xFF, (colour >> 8) & 0xFF, blue);
        vars->colour = game_frame_count;
        vars->z = vu0_lane_z(*(vu0_q *)pos);
        vars->scale = scale;
        vars->reach = reach;
        vars->fade = 0;
        moby->f30 = 0xFF;
        moby->f32_ = 0x40;
        moby->scale = moby->cls->scale * vars->scale;
        moby->position = *(u128 *)pos;
        if (rotation->x != 0.0f || rotation->y != 0.0f || rotation->z != 0.0f) {
            moby->rotation = *(u128 *)rotation;
        } else if (D_0021EE28 != 0) {
            u128 up = gravity_get_direction(moby->position, 0);
            matrix_turn_half_away(moby->matrix, up, basis);
            matrix_get_euler_angles(moby->matrix, &moby->rotation);
        } else {
            *(f32 *)((u8 *)moby + 0xF8) = rand_angle();
        }
        moby_update_bounds(moby);
    }
    return moby;
}
