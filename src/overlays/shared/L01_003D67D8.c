/* cflags: -mvu0-use-vf0-vf2 -mno-split-addresses */
#include "common.h"
#include "vu0.h"

extern void func_004737F0(u8 *,s32,f32);
extern void func_L01_005A8A28(u8 *);
extern f32 func_004725D8(f32,f32);
extern void func_00473A88(u8 *,u8,s32);

void func_L01_003D67D8(u8 *actor)
{
    u8 *data=*(u8 **)(actor+0xac);
    *(vu0_q *)(data+0x4e0)=*(vu0_q *)(actor+0x10);
    func_004737F0(actor,0,0.0f);
    func_L01_005A8A28(actor);
    *(s32 *)(data+0x334)=0;
    *(s32 *)(data+0x33c)=3;
    // Start the local actor one unit above its recorded position.
    *(vu0_q *)(actor+0x10)=vu0_add_z(*(vu0_q *)(actor+0x10),vu0_scalar(0x3f800000));
    *(f32 *)(data+0x4d0)=func_004725D8(1.0f,3.0f);
    func_00473A88(actor,1,-1);
}
