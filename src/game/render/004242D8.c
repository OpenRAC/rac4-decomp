/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/resident_data.h"
typedef int Quad __attribute__((mode(TI)));
extern s32 game_frame_count;
extern u8 D_00221288[];
extern void func_00450FC8(u8 *,f32,f32,f32,f32,s32,Quad *,s32,s32,s32,s32);
/* Draws a quad with the three given corners plus the fourth value, scrolling its texture over
   the given period in frames. */
void func_004242D8(Quad * corners, Quad fourth_corner, s32 colors, s32 texture, s32 period, f32 high, f32 span) {
    Quad buf[4];
    f32 phase = (f32)(game_frame_count % period) / (f32)period;
    buf[0]=corners[0];
    buf[1]=corners[1];
    buf[2]=corners[2];
    buf[3]=fourth_corner;
    func_00450FC8(D_00221288,0.1f,high-span,high,phase+phase-1.0f,2,buf,texture,0,colors,2);
}

