/* cflags: -ffast-math -mvu0-use-vf0-vf4 -fno-gcse @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
    void (*call)(s32);
} Hook;

typedef struct {
    u8 pad0[0x60];
    u8 blend[0x200];
} Vars;

typedef struct {
    vu0_q m[3];
    u8 pad30[0x10];
    vu0_q row0;
    u8 pad50[0x20];
    u8 *vars;
    u8 pad74[0x20];
    s32 player;
    f32 height;
} Camera;

typedef struct {
    u8 pad0[0x2F10];
    s32 f2F10;
} Player;

typedef struct {
    union {
        vu0_q q;
        f32 f[4];
    } carry;
    u8 pad10[0x250];
    vu0_q ride;
    u8 pad270[0x200];
} View;

typedef struct {
    u8 pad0[0xA8];
    u8 fA8[0x20];
} Options;

extern View D_L00_0022CD40[];
extern f32 D_L00_0021E350[2];
extern s32 camera_turn_speed_setting[][10];
extern Options D_00171DB8;
extern s32 D_0021E788;
s32 D_L00_00222060 = 30;
f32 D_L00_00222064 = 0.05f;
f32 D_L00_002220D0 = 0.01f;

extern Hook *func_0046DD08(s32, s32, s32);
extern Player *func_00511CC0(s32);
extern void func_004FEE88(vu0_q *, Camera *);
extern f32 func_00454328(f32, f32);
extern void func_L00_00589F28(Camera *, vu0_q);
extern void camera_follow_update_settings(Camera *);
extern void func_L00_0058B258(Camera *);
extern void func_L00_00590D90(Camera *);
extern void func_L00_0058B868(Camera *);
extern vu0_q quat_nlerp_shortest(vu0_q, vu0_q, f32);

/* A table entry of a hundredth, scaled and raised. */
static __inline__ f32 scaled(f32 value, f32 full, f32 gap, f32 low) {
    return value / full * gap + low;
}

/* Whether the value is at rest near zero. */
static __inline__ s32 resting(f32 target, f32 height) {
    s32 rest = 0;
    if (target == 0.0f && fabsf(height) <= D_L00_002220D0 * 0.020000001f) {
        rest = 1;
    }
    return rest;
}

/* Per-frame update of the follow camera: looks up the player's camera speed, eases the camera's height towards
   the carry height, runs the follow stages, then blends the orientation from the old one while a counter runs. */
void func_L00_00590E40(Camera *camera) {
    vu0_q start;
    vu0_q end;
    vu0_q place;
    vu0_q carry;
    vu0_q ride;
    vu0_q lanes;
    Vars *vars;
    u8 *blend;
    Hook *hook;
    s32 index;
    s32 acc;
    f32 step, w, part;

    vars = (Vars *)camera->vars;
    blend = vars->blend;
    hook = func_0046DD08(0x260A, 0, 4);
    if (hook != 0) {
        hook->call(0);
    }
    func_004FEE88(&start, camera);
    index = func_00511CC0(camera->player)->f2F10;
    D_L00_0021E350[camera->player] = scaled(camera_turn_speed_setting[D_00171DB8.fA8[index]][index], 100.0f, 0.0567232035f, 0.021816615f);
    lanes = D_L00_0022CD40[camera->player].carry.q;
    carry = lanes;
    step = vec_z(carry) - camera->height;
    if (step > 0.0f) {
        step = MIN(D_L00_002220D0 * 0.020000001f, step);
    } else if (step < 0.0f) {
        step = MAX(-(D_L00_002220D0 * 0.020000001f), step);
    }
    camera->height += step;
    if ((u8)resting(vec_z(carry), camera->height)) {
        camera->height = 0.0f;
    }
    ride = *(vu0_q *)(camera->player * sizeof(View) + (u32)&D_L00_0022CD40[0].ride);
    w = D_L00_0022CD40[camera->player].carry.f[3];
    place = vu0_add_xyz(vu0_set_z(carry, vu0_load_x(camera->height)), ride);
    if (D_0021E788 != 0) {
        w = 0.0f;
    }
    w = func_00454328(w, vec_w(ride));
    lanes = vu0_w_float(w);
    func_L00_00589F28(camera, vu0_set_w(place, lanes));
    camera_follow_update_settings(camera);
    func_L00_0058B258(camera);
    func_L00_00590D90(camera);
    func_L00_0058B868(camera);
    if ((s8)blend[0x10F] > 0) {
        blend[0x10F]--;
        func_004FEE88(&end, camera);
        part = (s8)blend[0x10F] / (f32)D_L00_00222060;
        part = D_L00_00222064 + (1.0f - D_L00_00222064) * (1.0f - part);
        vu0_quat_rows_held(camera->m, quat_nlerp_shortest(start, end, part), acc);
        camera->row0 = camera->m[0];
    } else {
        blend[0x10E] = 0;
    }
    if (hook != 0) {
        hook->call(1);
    }
}
