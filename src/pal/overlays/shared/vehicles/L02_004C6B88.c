/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xC0 - 0x20];
    vu0_q matrix[3];
    f32 roll;
    f32 pitch;
    f32 yaw;
} Moby;

typedef struct {
    u8 pad0[0x190];
    vu0_q aim;
    Vec angles;
    u8 pad1B0[0x1CD - 0x1B0];
    u8 camera;
} Turret;

typedef struct {
    u8 pad0[0xB9];
    u8 active;
    u8 padBA[6];
} Slot;

extern Slot D_L02_0039AC30[];
extern vu0_q D_L02_002221D0;
vu0_q *D_L02_002221E0 = &D_L02_002221D0;
extern s32 D_00223220;
extern f32 func_00454328(f32, f32);
extern f32 func_00454370(f32, f32);
extern vu0_q vector_turn_around_axis(void *, vu0_q, vu0_q, vu0_q, s32, s32, f32, f32);
extern f32 collision_sweep_sphere(vu0_q, vu0_q, s32, void *, f32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern void func_L01_00522BE0(s32, vu0_q);
extern void func_L01_00522C48(s32, Vec *);
extern void func_0043A710(s32, s32, s32, f32, f32, f32, f32);

/* One quadword of scratch: the sine and cosine, then a vector. */
typedef union {
    f32 sc[2];
    vu0_q v;
} Scratch;

/* Aims a mounted camera along its gun: sets the angles, finds the point it looks at (pulled in by
   what is in the way) and sends both to the camera. v is read before it is set, as on the disc:
   only its w is left. */
void func_L02_004C6B88(Moby *moby, Turret *turret) {
    Vec angles;
    vu0_q offset;
    vu0_q muzzle;
    vu0_q target;
    f32 pitch;
    f32 hit;
    Scratch temp;
    vu0_q aim;

    pitch = moby->pitch * 0.2f;
    {
        s32 vf15;
        vu0_q v;

        vu0_sin_cos(moby->yaw, temp.sc, vf15);
        v = vu0_set_xyz(v, vu0_from_quad(vu0_pack(vu0_pair_floats(temp.sc[1] * -5.4f, temp.sc[0] * -5.4f), vu0_pair_const(0, 0))));
        offset = vu0_set_z(v, vu0_const_x(0x40533333));
    }
    angles.x = 0.0f;
    if (!D_L02_0039AC30[0].active && !D_L02_0039AC30[1].active && !D_L02_0039AC30[2].active && pitch < angles.x) {
        pitch *= -0.75f;
    }
    angles.y = func_00454328(pitch, 0.2617994f);
    angles.z = moby->yaw;
    angles.y = func_00454328(turret->angles.y, func_00454370(angles.y, turret->angles.y) * 0.048f);
    angles.z = func_00454328(turret->angles.z, func_00454370(angles.z, turret->angles.z) * 0.048f);
    aim = turret->aim;
    turret->angles = angles;
    temp.v = vu0_rotated_axis();
    target = vector_turn_around_axis(&D_00223220, aim, offset, temp.v, 0, 1, 0.036000002f, 0.0f);
    muzzle = vu0_turn_point(*D_L02_002221E0, moby->matrix, moby->position);
    target = vu0_add_xyz(target, moby->position);
    {
        vu0_q away = vu0_sub_xyz(muzzle, target);

        temp.v = vu0_sum_lo_xyz(vu0_mul(away, away), vu0_ones());
    }
    if (vu0_read_x(temp.v) < 4096.0f) {
        hit = collision_sweep_sphere(muzzle, target, 0x20004, moby, 0.3f);
        if (hit < 1.0f) {
            target = vector_lerp(muzzle, target, hit);
        }
    }
    target = vu0_sub_xyz(target, moby->position);
    turret->aim = target;
    target = vu0_add_xyz(target, moby->position);
    func_L01_00522BE0(turret->camera, target);
    func_L01_00522C48(turret->camera, &angles);
    func_0043A710(turret->camera, 0, 3, 1.5184364f, 0.005f, 0.2f, 0.0f);
}
