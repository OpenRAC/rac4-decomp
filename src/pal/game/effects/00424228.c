/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 f00[8];
    s32 f20[8];
    vu0_q f40;
    s32 f50;
    s32 f54;
    f32 f58;
    s32 f5C;
    s32 f60;
    f32 f64;
    u8 pad68[0xC];
    s32 f74;
    s32 f78;
} Vars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 f20;
    u8 pad21[0xF];
    u8 f30;
    u8 pad31;
    s16 f32;
    u8 pad34[0x78];
    Vars *vars;
    u8 padB0[8];
    void *owner;
    u8 padBC[4];
    vu0_q axes[3];
    f32 angles[4];
} Moby;

extern Moby *func_0046C1F0(s32, s32);
extern f32 func_00472F70(void);
extern void matrix_get_euler_angles(vu0_q *, f32 *);
extern s32 func_004EB0F8(vu0_q *, vu0_q *, s32);
extern vu0_q camera_position;
s32 D_0021E6E0 = 0;
s32 D_0021E6E4 = 0;
f32 D_0021E6E8 = 1.0f;
extern f32 D_002211A4, D_002211A8, D_002211AC, D_002211B0, D_002211B4, D_002211B8;

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* The cross product of two vectors. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* The axes of an object that looks from one point to another. */
static __inline__ void look(vu0_q *axes, vu0_q from, vu0_q to, vu0_q up) {
    vu0_q front = unit_of(vu0_sub_xyz(to, from));
    vu0_q side = unit_of(cross(up, front));

    axes[0] = front;
    axes[1] = side;
    axes[2] = cross(front, side);
}

/* Creates an object of class 0x2047 on the ground at a point, turned towards the camera, with its two tables cleared,
   and picks six new random numbers for the effect. */
Moby *func_00424228(void *owner, s32 kind, vu0_q *position, vu0_q *target) {
    Moby *moby = func_0046C1F0(0x2047, 0x980);

    if (moby != 0) {
        Vars *vars = moby->vars;
        vu0_q up;
        s32 i;

        moby->position = *position;
        func_004EB0F8(&moby->position, &up, 0);
        vu0_normalize(&up);
        look(moby->axes, moby->position, camera_position, up);
        matrix_get_euler_angles(moby->axes, moby->angles);
        moby->f30 = 0xFF;
        moby->f32 = 0xFF;
        moby->f20 = 0;
        vars->f58 = 1.5f;
        vars->f54 = 83;
        vars->f78 = kind;
        vars->f5C = 17;
        vars->f50 = 0;
        D_0021E6E0 = 0;
        D_0021E6E4 = 0;
        vars->f60 = 60;
        vars->f64 = 1.0f;
        moby->owner = owner;
        vars->f40 = *target;
        D_0021E6E8 = 1.0f;
        vars->f74 = 0;
        for (i = 0; i < 8; i++) {
            vars->f00[i] = 0;
            vars->f20[i] = 0;
        }
        D_002211A4 = func_00472F70();
        D_002211A8 = func_00472F70();
        D_002211AC = func_00472F70();
        D_002211B0 = func_00472F70();
        D_002211B4 = func_00472F70();
        D_002211B8 = func_00472F70();
    }
    return moby;
}
