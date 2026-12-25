#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xBC];
    u16 fBC;
} Moby;

typedef struct {
    u8 pad0[0x18];
    u8 f18;
    u8 f19;
    u16 f1A;
    u8 pad1C[4];
    s32 f20;
    u8 pad24[0xC];
} Message;

extern void func_004742B0(Message *, Moby *, s32, vu0_q, f32);
extern s32 coll_test_sphere(vu0_q *, s32, f32, Moby *, Message *);

/* Builds a damage message from the object and sends it along the line to the given point. */
s32 func_L01_00423208(Moby *m, vu0_q point, f32 range, f32 damage)
{
    Message msg;

    func_004742B0(&msg, m, 0x800, vu0_zero_r(), damage);
    msg.f18 = 3;
    msg.f20 = 1;
    msg.f19 = 2;
    msg.f1A = m->fBC;
    return coll_test_sphere(&point, 0, range, m, &msg);
}
