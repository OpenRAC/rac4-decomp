/* Not matching yet: BYTES 75/396 (tools/try_func.py func_L01_00446848 --diff). Not part of the build. */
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

extern u8 *func_0046B930(s32, s32);
extern void func_00476C38(u8 *);
extern void func_004700B0(u8 *, s32, s32, s32);
extern void func_L01_00446778(u8 *, f32, f32);
extern void func_004706F0(u8 *);
extern void func_00473A88(u8 *, s32, s32);

/* Spawns a tinted ring effect at pos, facing dir, that lasts n frames. */
u8 *func_L01_00446848(vu0_q pos, vu0_q dir, s32 n, s32 color, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f) {
    u8 *moby = func_0046B930(0x20E2, 0x20);
    Vars *vars;
    vu0_q *mtx;
    f32 step;

    if (moby == NULL)
        return NULL;
    vars = *(Vars **)(moby + 0xAC);
    func_00476C38(moby);
    func_004700B0(moby, color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF);
    step = 127.0f / (f32)(s16)n;
    *(f32 *)(moby + 0x70) *= a;
    moby[0x30] = 0xFF;
    *(u16 *)(moby + 0x32) = 0x40;
    mtx = (vu0_q *)(moby + 0xC0);
    __asm__("vmove.xyzw $vf15, %0\n\tvcallms 0xD28\n\tvnop" : : "j"(dir) : "vf15", "vf27", "vf28", "vf29");
    *(vu0_q *)(moby + 0x10) = pos;
    vars->f0 = 127.0f;
    vars->f4 = step;
    vars->fC = f;
    vars->f14 = d;
    vars->f8 = e;
    vars->f10 = n;
    __asm__("sqc2 $vf27, %0" : "=m"(mtx[0]));
    __asm__("sqc2 $vf29, %0" : "=m"(mtx[2]));
    __asm__("sqc2 $vf28, %0" : "=m"(mtx[1]));

    *(u16 *)(moby + 0x34) |= 0x104;
    func_L01_00446778(moby, b, c);
    func_004706F0(moby);
    func_00473A88(moby, 0, -1);
    return moby;
}
