#include "common.h"
#include "names/pal/game.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u128 f0;
    u8 pad10[0x10];
    f32 f20;
    s32 f24;
    f32 color_mix_factor;
    f32 f2C;
} SurfacePieceVars;

extern s32 moby_get_motion_vars(void *o);
extern f32 moby_get_surface_area(u8 *moby);
extern void moby_get_random_surface_points(u8 *moby, u128 *points, s32 count, s32 arg3);
extern u8 *moby_spawn_pal(s32 classId, s32 flags);
extern s32 rand_below(s32 a0);
extern f32 rand_angle(void);
extern f32 rand_range(f32 a0, f32 a1);
extern s32 color_mix_pal(s32, s32, f32);
extern void moby_set_rgb(void *arg0, s32 arg1, s32 arg2, s32 arg3);

static inline void set_vec3(f32 *v, f32 x, f32 y, f32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

/* Spawns 2 to 24 class 0x2507 objects at points split between a moby and its linked object, each with a random vec3, scale and colour. */
void moby_scatter_surface_pieces(u8 *moby) {
    u128 points[24];
    u8 *other;
    u8 *child;
    SurfacePieceVars *vars;
    f32 first;
    f32 second;
    f32 total;
    s32 count;
    s32 secondCount;
    s32 firstCount;
    s32 i;
    s32 j;
    s32 n;
    s32 color;
    s32 red, green, blue;

    if (moby == NULL) {
        return;
    }
    other = (u8 *)moby_get_motion_vars(moby);
    if (other == NULL) {
        return;
    }
    for (j = 23; j != -1; j--) {
    }
    first = moby_get_surface_area(moby);
    if (other != NULL && *(u8 **)(other + 0x5C) != NULL) {
        second = moby_get_surface_area(*(u8 **)(other + 0x5C));
    } else {
        second = 0.0f;
    }
    total = first + second;
    count = (s32)total;
    if (count > 24) {
        count = 24;
    }
    if (count < 2) {
        count = 2;
    }
    secondCount = (s32)((f32)count * second / total);
    firstCount = count - secondCount;
    if (firstCount > 0) {
        moby_get_random_surface_points(moby, points, firstCount, -1);
    }
    if (secondCount > 0) {
        moby_get_random_surface_points(*(u8 **)(other + 0x5C), &points[firstCount], secondCount, -1);
    }
    n = firstCount + secondCount;
    for (i = 0; i < n; i++) {
        child = moby_spawn_pal(0x2507, 0x30);
        if (child != NULL) {
            child[0x30] = 0xFF;
            vars = *(SurfacePieceVars **)(child + 0xAC);
            *(u16 *)(child + 0x32) = *(u16 *)(moby + 0x32);
            *(u64 *)(child + 0x38) = *(u64 *)(moby + 0x38);
            *(u16 *)(child + 0x74) = (1 << rand_below(3)) | 0x8000;
            *(u32 *)(child + 0xB8) = (u32)moby;
            *(u16 *)(child + 0x34) |= 0x808;
            child[0x23] = 0x10;
            *(u128 *)(child + 0x10) = points[i];
            set_vec3((f32 *)(child + 0xF0), rand_angle(), rand_angle(), rand_angle());
            *(f32 *)(child + 0x70) = *(f32 *)(*(u8 **)(child + 0x24) + 0x24) * rand_range(0.5f, 0.75f);
            *(s32 *)(child + 0x98) = 0;
            vars->f20 = *(f32 *)(other + 0xE4);
            vars->f24 = 0;
            vars->color_mix_factor = rand_range(0.0f, 1.0f);
            vars->f2C = *(f32 *)(child + 0x70);
            *(f32 *)(child + 0x70) = *(f32 *)(child + 0x70) * 0.5f;
            vars->f0 = 0;
            color = color_mix_pal(0x80803030, 0x80806060, vars->color_mix_factor);
            blue = (color >> 16) & 0xFF;
            green = (color >> 8) & 0xFF;
            red = color & 0xFF;
            moby_set_rgb(child, red, green, blue);
        }
    }
}
