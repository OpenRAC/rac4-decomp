/* Not matching yet: BYTES 88/796 (51 words differ) (tools/try_func.py func_L01_0059B5C0 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    u8 pad0[0x20];
    u8 state;
} Moby;

typedef struct {
    u8 f0;
    u8 active;
    u8 pad2[0xE];
    vu0_q rotation;
    vu0_q scale;
    u8 pad30[0x10];
    Vec4 angles;
    Vec4 speed;
    Vec4 target;
    f32 factor;
    u8 pad74[4];
    Moby *owner;
} Joint;

extern void func_0046C718(Moby *, s32, Joint *);
extern void func_0046C7D0(Moby *, s64);
extern f32 func_00475D98(f32 *, f32 *, f32, f32, f32, f32, s32);

/* The x, y and z of other with the w of v. */
static __inline__ vu0_q vu0_set_xyz(vu0_q v, vu0_q other) {
    __asm__("vmove.xyz %0, %1" : "+j"(v) : "j"(other));
    return v;
}

/* The cosine and the sine of an angle, from the resident VU0 microprogram at 0xC60. */
static __inline__ void cos_sin(f32 angle, f32 *c, f32 *s) {
    f32 out[4];
    s32 high;
    f32 x, y;
    vu0_q pair;

    __asm__("mfc1 %0, %1" : "=r"(pair) : "f"(angle));
    __asm__("qmtc2.ni %1, $vf15" : "=m"(out[2]) : "r"(pair));
    __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(pair) : "0"(pair), "m"(out[2]) : "vf15");
    x = vec_x(pair);
    __asm__("prot3w %0, %1" : "=r"(high) : "r"(pair));
    __asm__("mtc1 %1, %0" : "=f"(y) : "r"(high));
    out[0] = x;
    out[1] = y;
    *c = x;
    *s = y;
}

/* The quaternion of three angles. */
static __inline__ void quat_from_angles(vu0_q *out, Vec4 *angles) {
    f32 cx, sx, cy, sy, cz, sz;
    f32 x, y, z, w;
    f32 cc, ss, sc, cs;

    cos_sin(angles->x * 0.5f, &cx, &sx);
    cos_sin(angles->y * 0.5f, &cy, &sy);
    cos_sin(angles->z * 0.5f, &cz, &sz);
    sc = sx * cz;
    ss = sx * sz;
    cs = cx * sz;
    cc = cx * cz;
    x = sy * cs - cy * sc;
    y = sy * cc + cy * ss;
    z = sc * sy - cs * cy;
    w = -(cy * cc + sy * ss);
    *out = vu0_pack(vu0_pair(vu0_bits(x), vu0_bits(y)), vu0_pair(vu0_bits(z), vu0_bits(w)));
}

/* Moves a joint's extra rotation towards its target and sets its quaternion and scale from it. Attaches the joint
 * entry to owner when it has something to do, and detaches it once it is back at rest. */
void func_L01_0059B5C0(Moby *owner, Joint *joint, s32 index, f32 acceleration, f32 damping) {
    if (joint->owner != 0) {
        if (joint->owner == owner) {
            goto same;
        }
        if (joint->active != 0 && joint->owner->state < 127) {
            func_0046C7D0(joint->owner, (s32)joint);
        }
        joint->active = 0;
    }
    joint->owner = owner;
same:
    if (joint->target.x == 0.0f && joint->target.y == 0.0f && joint->target.z == 0.0f && joint->factor == 1.0f &&
        fabs_asm(joint->angles.x) < 0.005f && fabs_asm(joint->angles.y) < 0.005f && fabs_asm(joint->angles.z) < 0.005f) {
        if (joint->active != 0) {
            func_0046C7D0(owner, (s32)joint);
        }
    } else {
        func_00475D98(&joint->angles.x, &joint->speed.x, joint->target.x, acceleration, damping, 0.0f, 0);
        func_00475D98(&joint->angles.y, &joint->speed.y, joint->target.y, acceleration, damping, 0.0f, 0);
        func_00475D98(&joint->angles.z, &joint->speed.z, joint->target.z, acceleration, damping, 0.0f, 0);
        if (joint->active == 0) {
            func_0046C718(owner, index, joint);
        }
        quat_from_angles(&joint->rotation, &joint->angles);
        joint->scale = vu0_set_xyz(joint->scale, vu0_pack(vu0_pair(*(u32 *)&joint->factor, *(u32 *)&joint->factor), vu0_pair(*(u32 *)&joint->factor, 0)));
        qzero(&joint->target);
        joint->factor = 1.0f;
    }
}
