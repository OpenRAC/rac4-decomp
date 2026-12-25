#include "common.h"

int func_L01_00597190(float x, float y, float z, void *object, int bone, int mode, int first, int second, int third);

/* Calls func_L01_00597190 on the linked moby twice, with slots 5 and 0, passing the pvar byte at
   +0x28C as a float; bit 0x1000 of pvars +0x32C selects 0x800 over 1. */
void func_L01_0045CE10(void *moby)
{
    void *extension;
    extension = *(void **)((s8 *)moby + 0xAC);
    func_L01_00597190(0.5f, (f32)*(u8 *)((s8 *)extension + 0x28C), 1.0f,
        *(void **)((s8 *)extension + 0x5F0), 5,
        (*(u16 *)((s8 *)extension + 0x32C) & 0x1000) ? 0x800 : 1, 0, 1, 0);
    func_L01_00597190(0.5f, (f32)*(u8 *)((s8 *)extension + 0x28C), 1.0f,
        *(void **)((s8 *)extension + 0x5F0), 0,
        (*(u16 *)((s8 *)extension + 0x32C) & 0x1000) ? 0x800 : 1, 0, 1, 0);
}
