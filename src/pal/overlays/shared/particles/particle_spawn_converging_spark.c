/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x30];
    vu0_q f30;
    u8 pad40[0x64];
    s32 fA4;
} Type1;

typedef struct {
    u8 pad0[0xAC];
    Type1 *fAC;
} Type2;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Type3;

extern void func_00472FB8(vu0_q *, f32, f32);
extern Type3 *func_L01_005D2EA0(vu0_q *, vu0_q *, s32, f32);
extern s32 color_cycle_get(s32);

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Spawns a spark at a random place round a point, on the side the object faces, that flies back to the point. */
void particle_spawn_converging_spark(Type2 *self, vu0_q place) {
    Type1 *vars = self->fAC;
    vu0_q spot;
    vu0_q velocity;

    func_00472FB8(&spot, 1.2f, 1.2f);
    if (!(dot(spot, vars->f30) < 0.0f)) {
        Type3 *spark;

        velocity = vu0_resize_at(&spot, -0.084f);
        spot = vu0_add_xyz(spot, place);
        spark = func_L01_005D2EA0(&spot, &velocity, 17, 0.0f);
        if (spark != NULL) {
            if (vars->fA4 == 2) {
                spark->f4 = color_cycle_get(0x79);
                spark->fC = color_cycle_get(0x79);
            } else {
                spark->fC = spark->f4 = 0x7FFF4040;
            }
        }
    }
}
