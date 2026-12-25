#include "common.h"
#include "names/level_01.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    u8 x10[0x10];
    u8 x20[0x10];
    s32 x30;
    u8 pad34[0x44 - 0x34];
    s32 x44;
} Obj;

typedef struct {
    u8 pad0[0xAC];
    Obj *xAC;
} Mob;

f32 D_002218E4 = 0;
f32 D_002218E8 = 0;
f32 lob_gravity = 0;
f32 lob_throw_speed = 0;

extern void func_004E9498(void *, void *, u128 *, f32, f32, s32, f32, f32, s32);
extern s32 func_L01_00635CA8(void *, u128 *, void *, Obj *, void *, Mob *, s32, s32, s32, s32, f32);

/* Solves the throw velocity for the muzzle position and predicts the arc from it, storing the
   result in pvars. */
void func_L01_0046E0E8(Mob *moby, void *hero, u128 muzzle) {
    u128 position_buf[1];
    Obj *vars;
    u128 *position = position_buf;

    position_buf[0] = muzzle;
    vars = moby->xAC;

    func_004E9498(hero, vars->x20, position, D_002218E8, D_002218E4, vars->x44,
                  lob_throw_speed * 0.016666668f, lob_gravity * 0.00027777778f, 0);
    vars->x30 = func_L01_00635CA8(hero, position, vars->x20, vars, vars->x10, moby, 1, 0, 0, 0, lob_gravity * 0.00027777778f);
}
