/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/resident_data.h"
typedef int Quad __attribute__((mode(TI)));
extern s32 game_frame_count;
extern u8 draw_camera[];
extern void func_00450FC8(u8 *,f32,f32,f32,f32,s32,Quad *,s32,s32,s32,s32);
/* Draws a quad strip from four corner points with a texture offset that runs from -1 to 1 once
   every period frames. */
void func_L01_00437D00(Quad * corners, Quad last_corner, s32 colors, s32 texture, s32 period, f32 high, f32 span) {
    Quad buf[4];
    f32 phase = (f32)(game_frame_count % period) / (f32)period;
    buf[0]=corners[0];
    buf[1]=corners[1];
    buf[2]=corners[2];
    buf[3]=last_corner;
    func_00450FC8(draw_camera,0.1f,high-span,high,phase+phase-1.0f,2,buf,texture,0,colors,2);
}
