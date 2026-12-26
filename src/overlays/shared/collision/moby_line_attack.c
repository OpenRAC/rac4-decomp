/* cflags: -mvu0-use-vf0-vf15 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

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
    u16 source_class;
    u8 pad1C[0x14];
} DamageRecord;

extern void damage_record_init(void *, void *, s32, vu0_q, f32);
extern s32 coll_test_line(void *, void *, s32, void *, void *);

static __inline__ vu0_q copy_xyz(vu0_q d, vu0_q s) {
    __asm__("vmove.xyz %0, %1" : "+j"(d) : "j"(s));
    return d;
}

/* Casts a collision line that carries a damage record, with the push along the moby's forward
   vector or its yaw. Returns what the line query returns. */
s32 moby_line_attack(Moby *moby, void *from, void *to, s32 type, s32 b0, s32 b1, s32 flags, f32 amount, f32 push_strength) {
    s32 vf15;
    vu0_q xy[1];
    DamageRecord record;
    vu0_q push;

    if (moby->flags & 0x100) {
        push = moby->forward;
    } else {
        f32 *pair = (f32 *)xy;

        vu0_sin_cos(moby->yaw, pair, vf15);
        push = copy_xyz(push, vu0_pack(vu0_pair_floats(pair[1], pair[0]), vu0_pair_const(0, 0)));
    }
    push = vu0_scale_xyz(push, vu0_float_x(push_strength));
    push = vu0_set_z(push, vu0_const_x(0x3F800000));
    push = vu0_set_w(push, vu0_w_bits(0x45AFDF66));
    damage_record_init(&record, moby, type, push, amount);
    record.b18 = b0;
    record.b19 = b1;
    record.source_class = moby->cls;
    return coll_test_line(from, to, flags | 9, moby, &record);
}
