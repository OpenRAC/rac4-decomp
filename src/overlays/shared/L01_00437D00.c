/* cflags: -mno-split-addresses */
#include "common.h"
typedef int Quad __attribute__((mode(TI)));
extern s32 D_0021DDB8;
extern u8 D_00222B28[];
extern void func_00450FC8(u8 *,f32,f32,f32,f32,s32,Quad *,s32,s32,s32,s32);
void func_L01_00437D00(Quad * input, Quad last, s32 colors, s32 texture, s32 period, f32 high, f32 span) {
    Quad buf[4];
    f32 t = (f32)(D_0021DDB8 % period) / (f32)period;
    buf[0]=input[0];
    buf[1]=input[1];
    buf[2]=input[2];
    buf[3]=last;
    func_00450FC8(D_00222B28,0.1f,high-span,high,t+t-1.0f,2,buf,texture,0,colors,2);
}
