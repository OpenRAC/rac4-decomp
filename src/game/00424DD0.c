/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x46];
    u8 f46;
} Info;

typedef struct Object {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[4];
    Info *f24;
    u8 pad28[0xC];
    u16 f34;
    u8 pad36[0xAC - 0x36];
    struct Vars *fAC;
} Object;

typedef struct {
    u8 pad0[0x2EF0];
    Object *f2EF0;
} Owner;

typedef struct Vars {
    Object *f0[8];
    f32 f20[8];
    u8 pad40[0x78 - 0x40];
    Owner *f78;
} Vars;

extern Object *found_mobys[];
extern s32 func_00443A38(vu0_q *, s32, Object *, s32, f32);

/* Collects the objects of class 5 within 20 units of this one, with their squared distances. */
void func_00424DD0(Object *self) {
    vu0_q saved[1];
    Vars *vars = self->fAC;
    s32 count = func_00443A38(&self->f10, 1, self, 0, 20.0f);
    vu0_q v;
    s32 n = 0;
    s32 i;

    for (i = 0; i < count && i < 8; i++) {
        Object *hit = found_mobys[i];
        if (hit != vars->f78->f2EF0 && (hit->f34 & 0x1000) && hit != 0 && hit->f24 != 0 && hit->f24->f46 == 5) {
            vars->f0[n] = hit;
            v = vu0_sub_xyz(self->f10, hit->f10);
            v = vu0_reduce_xyz(vu0_square(v), vu0_ones());
            saved[0] = v;
            vu0_store_x(&vars->f20[n], v);
            n++;
        }
    }
}
