/* Not matching yet: SIZE ours 820 / disc 824 (tools/try_func.py func_L00_00590450 --diff). Not part of the build. */
/* cflags: -ffast-math -mvu0-use-vf0-vf4 @divpad */
#include "vu0.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
    void (*call)(s32);
} Hook;

typedef struct {
    u8 pad0[0x10F];
    u8 f10F;
} Blend;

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

extern View D_0022CC40[];
typedef struct { vu0_q q; u8 pad[0x460]; } Ride;
extern Ride D_0022CEA0[];
extern f32 D_0021E2D0[2];
extern s32 D_00171EF0[][10];
extern Options D_00171D38;
extern s32 D_0021E708;
s32 D_00221F70 = 0;
f32 D_00221F74 = 0;
f32 D_00221FE0 = 0;

extern Hook *func_0046D428(s32, s32, s32);
extern Player *func_00510BE8(s32);
extern void func_004FDE18(vu0_q *, Camera *);
extern f32 func_00453B10(f32, f32);
extern void func_L00_005895A8(Camera *, vu0_q);
extern void func_L00_0058B168(Camera *);
extern void func_L00_0058A8A0(Camera *);
extern void func_L00_005903A0(Camera *);
extern void func_L00_0058AEB0(Camera *);
extern vu0_q func_004FE228(vu0_q, vu0_q, f32);

static __inline__ vu0_q quad_of(vu0_q v) {
    vu0_q q = v;
    return q;
}

static __inline__ f32 z_of(const vu0_q *v) {
    return vec_z(*v);
}

/* A table entry of a hundredth, scaled and raised. */
static __inline__ f32 scaled(f32 value, f32 full, f32 gap, f32 low) {
    return value / full * gap + low;
}

/* Whether the value is at rest near zero. */
static __inline__ s32 resting(f32 target, f32 height) {
    s32 rest = 0;
    if (target == 0.0f && fabsf(height) <= D_00221FE0 * 0.016666668f) {
        rest = 1;
    }
    return rest;
}

register vu0_q vu0_vf27 __asm__("vf27");
register vu0_q vu0_vf28 __asm__("vf28");
register vu0_q vu0_vf29 __asm__("vf29");
/* The three rows of the rotation matrix of a quaternion, the first one written to two places. */
#define quat_rows_copy(rows, copy, q, acc)                                                  \
    {                                                                                              \
        s32 in_;                                                                                   \
        __asm__("vmove.xyzw $vf15, %1" : "=h"(in_) : "j"(q) : "vf15");                             \
        __asm__("vcallms 0xD28\n\tvnop"                                                            \
                : "=j"(vu0_vf27), "=j"(vu0_vf28), "=j"(vu0_vf29), "=l"(acc) : "h"(in_));       \
        (rows)[1] = vu0_vf28;                                                                      \
        (rows)[2] = vu0_vf29;                                                                      \
        (rows)[0] = vu0_vf27;                                                                      \
        (copy) = vu0_vf27;                  \
    }

/* Per-frame update of the follow camera: looks up the player's camera speed, eases the camera's height towards
   the carry height, runs the follow stages, then blends the orientation from the old one while a counter runs. */
void func_L00_00590450(Camera *camera) {
    vu0_q start;
    vu0_q end;
    vu0_q ride;
    vu0_q carry;
    vu0_q other;
    Vars *vars;
    u8 *blend;
    Hook *hook;
    s32 index;
    s32 acc;
    f32 step, w, part;

    vars = (Vars *)camera->vars;
    blend = vars->blend;
    hook = func_0046D428(0x260A, 0, 4);
    if (hook != 0) {
        hook->call(0);
    }
    func_004FDE18(&start, camera);
    index = func_00510BE8(camera->player)->f2F10;
    D_0021E2D0[camera->player] = scaled(D_00171EF0[D_00171D38.fA8[index]][index], 100.0f, 0.0567232035f, 0.021816615f);
    carry = D_0022CC40[camera->player].carry.q;
    step = vec_z(carry) - camera->height;
    if (step > 0.0f) {
        step = MIN(D_00221FE0 * 0.016666668f, step);
    } else if (step < 0.0f) {
        step = MAX(-(D_00221FE0 * 0.016666668f), step);
    }
    camera->height += step;
    if ((u8)resting(vec_z(carry), camera->height)) {
        camera->height = 0.0f;
    }
    other = *(vu0_q *)(camera->player * sizeof(View) + (u32)&D_0022CC40[0].ride);
    w = ((View *)(camera->player * sizeof(View) + (u32)D_0022CC40))->carry.f[3];
    ride = vu0_add_xyz(vu0_set_z(carry, vu0_load_x(camera->height)), other);
    if (D_0021E708 != 0) {
        w = 0.0f;
    }
    w = func_00453B10(w, vec_w(other));
    func_L00_005895A8(camera, vu0_set_w(ride, vu0_w_float(w)));
    func_L00_0058B168(camera);
    func_L00_0058A8A0(camera);
    func_L00_005903A0(camera);
    func_L00_0058AEB0(camera);
    if ((s8)blend[0x10F] > 0) {
        blend[0x10F]--;
        func_004FDE18(&end, camera);
        part = (s8)blend[0x10F] / (f32)D_00221F70;
        part = D_00221F74 + (1.0f - D_00221F74) * (1.0f - part);
        quat_rows_copy(camera->m, camera->row0, func_004FE228(start, end, part), acc);
    } else {
        blend[0x10E] = 0;
    }
    if (hook != 0) {
        hook->call(1);
    }
}
