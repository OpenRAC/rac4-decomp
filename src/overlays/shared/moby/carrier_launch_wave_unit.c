/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
typedef struct {
    s32 joint;
    u8 pad4[0xC];
    vu0_q offset;
    f32 angle;
    u8 pad24[0xC];
} Attach;

typedef struct {
    u8 pad0[0x34];
    s32 count;
    Attach *attach;
} Settings;

typedef struct {
    u8 pad0[0x170];
    void *moby;
    Settings *settings;
    u8 pad178[4];
    void *encounter;
    u8 pad180[0x14];
    s32 index;
    u8 pad198[0x38];
    void *wave;
} CarrierVars;

typedef struct {
    u8 pad0[0xC0];
    vu0_q matrix[3];
    u8 padF0[8];
    f32 yaw;
} Moby;

typedef struct {
    f32 f0;
    f32 f4;
    f32 angle;
    f32 fC;
} __attribute__((aligned(16))) EulerRotation;

typedef struct {
    f32 speed;
    f32 scale;
    s32 pad8;
    void *target;
    u8 pad10[0x10];
} __attribute__((aligned(16))) Extra;

extern void moby_joint_world_position(void *, s32, vu0_q *);
extern f32 angle_add(f32, f32);
extern void encounter_wave_spawn_one(void *, void *, u128, void *, void *, void *);


/* Launches from the next attach point of the model, turned to the point's angle, and moves to the following one. */
void carrier_launch_wave_unit(Moby *moby, CarrierVars *vars) {
    EulerRotation turn;
    Extra extra;
    vu0_q point, offset;
    Settings *settings = vars->settings;
    Attach *attach = &settings->attach[vars->index];

    offset = vu0_turn(attach->offset, moby->matrix);
    __asm__("vmulx.x %0, %0, %1x" : "+j"(offset) : "j"(vu0_const_x(0x3F000000)));
    __asm__("vmulx.y %0, %0, %1x" : "+j"(offset) : "j"(vu0_const_x(0x3F000000)));
    moby_joint_world_position(vars->moby, attach->joint, &point);
    point = vu0_add_xyz(point, offset);
    turn.angle = angle_add(attach->angle, moby->yaw);
    extra.target = vars->moby;
    turn.f0 = 0.0f;
    turn.f4 = 0.0f;
    turn.fC = 0.0f;
    extra.speed = 5.0f;
    extra.scale = 1.0f;
    encounter_wave_spawn_one(vars->encounter, vars->wave, point, &turn, 0, &extra);
    vars->index = (vars->index + 1) % settings->count;
}
