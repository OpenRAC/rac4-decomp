/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct Type1 Type1;
typedef struct Type2 {
    vu0_q f0[6];
    vu0_q f60;
    vu0_q f70;
    u8 pad80[8];
    s32 f88;
    u8 pad8C[8];
    s32 f94;
    u8 pad98[0x15];
    u8 fAD;
} Type2;
struct Type1 {
    u8 pad0[0xAC];
    Type2 *fAC;
    u8 padB0[8];
    Type1 *fB8;
};

extern u8 D_0021E92F[8];
void moby_joint_world_position(Type1 *, s32, vu0_q *);
Type1 *func_004321D8(Type1 *, vu0_q *, vu0_q, vu0_q, vu0_q, s32, s32, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Fires a shot from the object's current muzzle, 0.3 of the barrel's direction added to its own. */
void func_004315B0(Type1 *self) {
    vu0_q m;
    vu0_q side;
    vu0_q dir;
    Type2 *vars = self->fAC;
    s32 i = D_0021E92F[vars->fAD];
    Type1 *shot;
    s32 none = -1;

    moby_joint_world_position(self, i + 1, &m);
    side = unit_of(vu0_sub_xyz(*(vars->f0 + i), vars->f70));
    dir = unit_of(vu0_add_xyz(vars->f60, vu0_scale_xyz(side, vu0_const_x(0x3E99999A))));
    shot = func_004321D8(self, &m, side, *(vars->f0 + i), dir, vars->f88, none, 0.5f);
    if (shot != 0) {
        Type2 *other = shot->fAC;

        shot->fB8 = self;
        other->f94 = none;
    }
}
