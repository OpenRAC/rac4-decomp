/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Object {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x2C - 0x21];
    u8 f2C;
    u8 pad2D[0xAC - 0x2D];
    struct Vars *fAC;
} Object;

typedef struct Vars {
    u8 *f0;
    s16 f4;
} Vars;

typedef struct {
    u8 pad0[0x3C];
    Object *f3C;
} Slot;

typedef struct {
    u8 pad0[0x2CC];
    f32 f2CC;
    u8 pad2D0[0x2EC - 0x2D0];
    Object *f2EC;
} Player;

extern Slot D_0023EFC0[];
extern Player *D_00362BF8[];
extern s32 timer_tick_short(s16 *);
extern void func_0046C6B0(Object *);
extern f32 func_00472EB8(f32, f32);
extern void func_00474368(Object *, s32, s32);
extern u8 *moby_damage_get(Object *, s32, s32);
extern s32 func_004E2EF0(s32, s32, Object *);
extern void func_L00_005F32B0(Object *);
extern void func_L01_0055DE78(vu0_q, vu0_q, s32, s32, s32, f32, f32, f32);
extern vu0_q func_L01_005A3798(Object *, s32);
extern void moby_spawn_copy(Object *, s32, s32);

/* The object's own hit record, or NULL. */
static __inline__ u8 *own_hit(Object *self) {
    if (self->f2C == 0xFF || (&D_0023EFC0[0] + self->f2C)->f3C != self) {
        return NULL;
    }
    return moby_damage_get(self, 0x0FFFFFFF, 0);
}

/* Updates a container: it bursts when it is hit, or 60 frames after a player standing on it is nearly still. Bursting
   throws two sprays of debris and drops what it held. */
void func_L04_004059F0(Object *self) {
    Vars *vars = self->fAC;

    switch (self->f20) {
    case 0:
        vars->f4 = 60;
    case 1: {
        Player *player;
        s32 i;

        vars->f0 = own_hit(self);
        if (vars->f0 != NULL) {
            func_00474368(self, 3, -1);
            break;
        }
        for (i = 0, player = D_00362BF8[0]; i < 10; player = D_00362BF8[++i]) {
            if (player != NULL && player->f2EC == self && player->f2CC < 0.02f) {
                func_00474368(self, 2, -1);
                break;
            }
        }
        break;
    }
    case 2:
        timer_tick_short(&vars->f4);
        if (vars->f4 > 0) {
            vars->f0 = own_hit(self);
            if (vars->f0 == NULL) {
                break;
            }
        }
        func_00474368(self, 3, -1);
        break;
    case 3: {
        vu0_q way;
        f32 length;

        way = func_L01_005A3798(self, 1);
        length = func_00472EB8(0.040000003f, 0.080000006f);
        way = vu0_resize_at(&way, length);
        func_L01_0055DE78(self->f10, way, 10, 0x80108010, 0, 0.008f, 0.99f, 1.0196999f);
        length = func_00472EB8(0.075f, 0.13000001f);
        way = vu0_resize_at(&way, length);
        func_L01_0055DE78(self->f10, way, 10, 0x80108010, 0, 0.010000001f, 0.99f, 1.0098f);
        func_L00_005F32B0(self);
        moby_spawn_copy(self, 0x273B, 0);
        func_004E2EF0(0, 0, self);
        func_0046C6B0(self);
        break;
    }
    }
}
