#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 quad_corners;
void glow_strip_draw(u128 v, f32 a, f32 b, f32 c);
void func_L00_005B53C0(void *p, s32 a);
void func_L00_005B5140(void *p, s32 a, s32 b, s32 c);
void func_L00_005B57C0(void *p, s32 a, s32 b, s32 c);

// Passes a quadword and two floats on to `glow_strip_draw`, then configures `quad_corners`.
void tracked_moby_draw_glow_strip(u128 *src, f32 a, f32 b) {
    glow_strip_draw(*src, a, a, b);
    func_L00_005B53C0(&quad_corners, -2);
    func_L00_005B5140(&quad_corners, 2, 2, 1);
    func_L00_005B57C0(&quad_corners, 0xB, 1, 1);
}
