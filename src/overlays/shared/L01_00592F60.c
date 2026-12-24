/* cflags: -mvu0-use-vf0-vf15 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x34];
    u16 flags;
    u8 pad36[0x86];
    s16 cls;
    u8 padBE[2];
    vu0_q forward;
    u8 padD0[0x28];
    f32 yaw;
} Moby;

typedef struct {
    u8 pad0[0x18];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 pad1C[0x14];
} Record;

extern void func_004742B0(void *, void *, s32, vu0_q, f32);
extern s32 func_00441088(void *, void *, s32, void *, void *);

static __inline__ vu0_q copy_xyz(vu0_q d, vu0_q s) {
    __asm__("vmove.xyz %0, %1" : "+j"(d) : "j"(s));
    return d;
}

/* Casts a collision line carrying a damage record, pushing along the object's axis or facing. */
s32 func_L01_00592F60(Moby *moby, void *from, void *to, s32 type, s32 b0, s32 b1, s32 flags, f32 damage, f32 scale) {
    s32 vf15;
    vu0_q xy[1];
    Record record;
    vu0_q push;

    if (moby->flags & 0x100) {
        push = moby->forward;
    } else {
        f32 *pair = (f32 *)xy;

        vu0_sin_cos(moby->yaw, pair, vf15);
        push = copy_xyz(push, vu0_pack(vu0_pair_floats(pair[1], pair[0]), vu0_pair_const(0, 0)));
    }
    push = vu0_scale_xyz(push, vu0_float_x(scale));
    push = vu0_set_z(push, vu0_const_x(0x3F800000));
    push = vu0_set_w(push, vu0_w_bits(0x45AFDF66));
    func_004742B0(&record, moby, type, push, damage);
    record.b18 = b0;
    record.b19 = b1;
    record.h1A = moby->cls;
    return func_00441088(from, to, flags | 9, moby, &record);
}
