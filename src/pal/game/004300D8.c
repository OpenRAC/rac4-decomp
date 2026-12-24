/* cflags: -mvu0-use-vf0-vf2 */
/* PAL version of func_0042FC88: speeds, gravity and lifetimes converted to 50 Hz frames, and the secondary
   burst lasts two frames instead of three. */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q transform;
} EffectOwner;

typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 style;
    u8 pad4[6];
    u16 count;
} Particle;

extern u8 *D_00270A18[];
extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern void func_00472798(vu0_q *, f32, f32);
extern void func_0046D258(EffectOwner *, s32, vu0_q *);
extern void func_004EB0F8(vu0_q *, vu0_q *, s32);
extern void *func_004945C0(s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern Particle *func_00492E68(vu0_q *, s32, vu0_q *, u32, s32, f32, f32, f32, f32);

/* Scatter particles around an object and add a secondary burst. */
void func_004300D8(EffectOwner *owner)
{
    vu0_q position, jitter, velocity, secondary_velocity, secondary_jitter;
    s32 n;
    Particle *particle;

    if (owner == 0)
        return;
    for (n = 0; n < 8; n++) {
        s32 joint = func_00472590(0, 12);
        f32 brightness = 32760.0f;
        f32 size;
        f32 gravity;
        u32 color;
        s32 duration;
        Particle *spark;

        func_0046D258(owner, joint, &position);
        size = 70560.0f;
        gravity = -0.000040000003f;
        if ((u32)joint < 2) {
            brightness = 73710.0f;
            size = 158760.0f;
            gravity = -0.000084f;
        }

        func_00472798(&jitter, -0.02f, 0.02f);
        position = vu0_add_xyz(position, jitter);
        func_004EB0F8(&owner->transform, &velocity, 0);
        {
            f32 random = func_004725D8(0.4f, 1.0f);
            velocity = vu0_scale_f(velocity, random * 0.020000001f);
        }
        if (func_00472560(4) != 0)
            color = (u32)func_00472590(64, 100) | 0x5F404000;
        else
            color = ((u32)func_00472590(150, 100) << 16) | 0x5F002C2C;

        duration = (func_00472590(10, 15) * 5 + 2) / 6;
        spark = func_004945C0((s32)&position, (s32)&velocity, duration, color,
                                 1, 0x4F, 0, 0, size, brightness, gravity);
        if (spark != 0)
            spark->texture = D_00270A18[91][0];
    }

    {
        const f32 base_scale = 0.4f;
        s32 count;
        f32 size;
        u32 color;
        func_004EB0F8(&owner->transform, &secondary_velocity, 0);
        {
            f32 random = func_004725D8(base_scale, 1.0f);
            secondary_velocity = vu0_scale_f(secondary_velocity, random * 0.020000001f);
        }
        func_00472798(&secondary_jitter, -0.02f, 0.02f);
        position = vu0_add_xyz(position, secondary_jitter);

        count = func_00472560(5) + 1;
        size = func_004725D8(0.25f, base_scale) * 210000.0f;
        color = (u32)func_00472590(64, 80) | 0x00404000;
        particle = func_00492E68(&position, count, &secondary_velocity, color, 0,
                                 0.0f, 0.99f, 0.995f, size);
        if (particle != 0) {
            particle->style = (func_00472560(2) != 0) ? 0x44 : 0x48;
            particle->count = 2;
        }
    }
}
