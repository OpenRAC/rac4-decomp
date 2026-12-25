/* cflags:  -Wuninitialized */
#include "pal/decomp.h"
#include "names/level_01.h"
typedef long long s128; typedef unsigned long long u128;

M2C_UNK func_00558818(M2C_UNK *, void *, u8 (*)[]); /* extern */
M2C_UNK func_L01_00434A20(f32);                     /* extern */
extern M2C_UNK draw_camera;
extern u8 D_003B1ED0[];

/* Advances the age of the effect by one, runs func_L01_00434A20 with it and updates the ribbon. */
void func_L01_00434C20(void *moby) {
    f32 age;
    void *vars;

    vars = M2C_FIELD(moby, void **, 0xAC);
    age = M2C_FIELD(vars, f32 *, 0x40) + 1.0f;
    M2C_FIELD(vars, f32 *, 0x40) = age;
    func_L01_00434A20(age);
    func_00558818(&draw_camera, vars + 0x50, (u8 (*)[]) D_003B1ED0);
}
