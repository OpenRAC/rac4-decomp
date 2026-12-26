#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern void glow_strip_draw_for_moby(void *, u128, f32, f32, f32);
extern void func_L00_005B53C0(void *, s32);
extern void func_L00_005B5140(void *, s32, s32, s32);
extern void func_L00_005B57C0(void *, s32, s32, s32);
extern s32 quad_corners;

/* Calls `glow_strip_draw_for_moby` with the position, x as both its first two sizes and y as the third,
   then sets state on the shared quad at `quad_corners`. */
void surface_mark_draw_billboard(void *object, u128 *position, f32 x, f32 y) {
    glow_strip_draw_for_moby(object, *position, x, x, y);
    func_L00_005B53C0(&quad_corners, -2);
    func_L00_005B5140(&quad_corners, 2, 2, 1);
    func_L00_005B57C0(&quad_corners, 0xB, 1, 1);
}
