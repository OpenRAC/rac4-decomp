/* cflags: -mvu0-use-vf0-vf2 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    u16 f10;
    u8 pad12[2];
    f32 f14;
} Vars;

extern u8 *func_0046C1F0(s32, s32);
extern void func_00477558(u8 *);
extern void func_00470990(u8 *, s32, s32, s32);
extern void func_L01_00447818(u8 *, f32, f32);
extern void func_00470FD0(u8 *);
extern void func_00474368(u8 *, s32, s32);

/* The matrix of the quaternion q by the VU0 program at 0xD28, stored to rows. No operand for ACC: the call stands between a div and its mflo. */
#define quat_rows(rows, q)                                                             \
    {                                                                                  \
        s32 in_, out_;                                                                 \
        __asm__("vmove.xyzw $vf15, %1" : "=h"(in_) : "j"(q) : "vf15");                 \
        __asm__("vcallms 0xD28\n\tvnop" : "=h"(out_) : "0"(in_) : "vf27", "vf28", "vf29"); \
        __asm__("sqc2 $vf27, %0" : "=m"((rows)[0]) : "h"(out_));                      \
        __asm__("sqc2 $vf28, %0" : "=m"((rows)[1]) : "h"(out_));                      \
        __asm__("sqc2 $vf29, %0" : "=m"((rows)[2]) : "h"(out_));                      \
    }

/* Spawns a tinted ring effect at pos, facing dir, that lasts n frames. */
u8 *func_L01_004478E8(vu0_q pos, vu0_q dir, s32 n, s32 color, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f) {
    u8 *moby = func_0046C1F0(0x20E2, 0x20);
    Vars *vars;
    vu0_q *mtx;
    f32 step;
    s32 blue;


    if (moby == NULL)
        return NULL;
    vars = *(Vars **)(moby + 0xAC);
    func_00477558(moby);

    blue = (color >> 16) & 0xFF;
    func_00470990(moby, color & 0xFF, (color >> 8) & 0xFF, blue);
    n = (n * 5 + 2) / 6;
    step = 127.0f / (f32)(s16)n;
    *(f32 *)(moby + 0x70) *= a;
    moby[0x30] = 0xFF;
    *(u16 *)(moby + 0x32) = 0x40;
    mtx = (vu0_q *)(moby + 0xC0);
    *(vu0_q *)(moby + 0x10) = pos;
    vars->f4 = step;
    vars->f0 = 127.0f;
    vars->f14 = d;
    vars->f8 = e;
    vars->f10 = n;
    vars->fC = f;
    *(u16 *)(moby + 0x34) |= 0x104;
    quat_rows(mtx, dir); func_L01_00447818(moby, b, c);
    func_00470FD0(moby);
    func_00474368(moby, 0, -1);
    return moby;
}
