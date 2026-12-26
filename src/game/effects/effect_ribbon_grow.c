/* cflags:  -Wuninitialized */
#include "pal/decomp.h"
#include "names/game.h"
#include "names/game_data.h"
typedef long long s128; typedef unsigned long long u128;

M2C_UNK ribbon_group_restart_ribbons(M2C_UNK *, void *, u8 (*)[]); /* extern */
M2C_UNK effect_ribbon_place_points(f32);                     /* extern */
extern M2C_UNK D_00221288;
extern u8 effect_ribbon_style[];

/* Grows the effect's radius by one unit and updates it. */
void effect_ribbon_grow(void *moby) {
    f32 radius;
    void *vars;

    vars = M2C_FIELD(moby, void **, 0xAC);
    radius = M2C_FIELD(vars, f32 *, 0x6C) + 1.0f;
    M2C_FIELD(vars, f32 *, 0x6C) = radius;
    effect_ribbon_place_points(radius);
    ribbon_group_restart_ribbons(&D_00221288, vars + 0x80, (u8 (*)[]) effect_ribbon_style);
}
