/* cflags:  -Wuninitialized */
#include "pal/decomp.h"
typedef long long s128; typedef unsigned long long u128;

M2C_UNK func_00452790(M2C_UNK *, void *, u8 (*)[]); /* extern */
M2C_UNK func_00424378(f32);                     /* extern */
extern M2C_UNK D_00221288;
extern u8 D_003CFC88[];

/* Grows the effect's radius by one unit and updates it. */
void func_00424578(void *moby) {
    f32 radius;
    void *vars;

    vars = M2C_FIELD(moby, void **, 0xAC);
    radius = M2C_FIELD(vars, f32 *, 0x6C) + 1.0f;
    M2C_FIELD(vars, f32 *, 0x6C) = radius;
    func_00424378(radius);
    func_00452790(&D_00221288, vars + 0x80, (u8 (*)[]) D_003CFC88);
}
