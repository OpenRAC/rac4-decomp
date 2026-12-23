#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 D_00222010__pal;
extern s32 D_00222030;
extern f32 D_00222034;
extern f32 D_00222038;

extern void func_0047BA48(u128, s32, f32, f32);

void func_004F5920(void *obj)
{
    func_0047BA48(*(u128 *)&D_00222010__pal, D_00222030, D_00222034, D_00222038);
}
