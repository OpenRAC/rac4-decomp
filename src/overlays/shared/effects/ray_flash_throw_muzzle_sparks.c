/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 flags;
    u8 pad1[9];
    u8 side;
} RayFlashVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x50];
    f32 scale;
    u8 pad74[0x38];
    RayFlashVars *vars;
    u8 padB0[0x10];
    vu0_q forward;
} Moby;

extern u8 D_00222B50[8];
extern s32 vehicle_color_get(u64);
extern void ray_flash_throw_particles(Moby *, vu0_q *, void *, s32, s32, f32, f32, f32, f32, f32, u32, u32, s32, s32);

/* The point in front of (or behind) the moby, at a distance that its scale stretches. */
#define point_ahead(moby, reach) \
    vu0_add_xyz((moby)->position, vu0_scale_xyz(vu0_scale_xyz((moby)->forward, vu0_const_x(reach)), vu0_load_x((moby)->scale)))

/* Throws twenty sparks from the muzzle, in the owner's color or a grey one. */
void ray_flash_throw_muzzle_sparks(Moby *moby) {
    RayFlashVars *vars = moby->vars;
    vu0_q place;
    u32 color;
    f32 size;
    f32 wide;

    place = vars->side == 1 ? point_ahead(moby, 0x3E4CCCCD) : point_ahead(moby, 0xC04CCCCD);
    size = moby->scale * 1.25f;
    wide = moby->scale + moby->scale;
    if (vars->side == 1) {
        color = vehicle_color_get((u64)vars->flags >> 4) & 0xFFFFFF;
    } else {
        color = 0x407FFF;
    }
    ray_flash_throw_particles(moby, &place, D_00222B50, 0x14, 0xF, size * 0.8f, size, wide, wide, 0.0f, color | 0x7F000000, color, 0x61, 3);
}
