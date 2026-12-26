#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef unsigned int Quadword __attribute__((mode(TI)));
extern char *moby_spawn(s32 classId, s32 privateSize);
extern void moby_update_bounds(void *object);
extern void func_00476C38(void *object);

/* Creates a class 0x27F light object at a position and fills its pvars from a descriptor;
   optional overrides the first quadword and value is stored at pvar+0x20. Returns the object or
   0. */
char *light_moby_spawn(const char *descriptor, const Quadword *position, u32 value, const Quadword *optional)
{
    char *moby = moby_spawn(0x27F, 0x80);
    if (moby != 0) {
        char *pvars;
        u8 mode;
        *(u8 *)(moby + 0x30) = 0xFF;
        *(u8 *)(moby + 0x31) = 1;
        *(u16 *)(moby + 0x34) |= 1;
        *(u8 *)(moby + 0x20) = 0;
        *(u8 *)(moby + 0x67) = 0;
        pvars = *(char **)(moby + 0xAC);
        *(Quadword *)(moby + 0x10) = *position;
        *(Quadword *)pvars = optional != 0 ? *optional : *(const Quadword *)descriptor;
        *(u32 *)(pvars + 0x20) = value;
        *(u16 *)(moby + 0x32) = *(const u8 *)(descriptor + 0x3C);
        *(u8 *)(pvars + 0x24) = *(const u8 *)(descriptor + 0x10);
        *(u8 *)(pvars + 0x25) = *(const u8 *)(descriptor + 0x11);
        *(u8 *)(pvars + 0x26) = *(const u8 *)(descriptor + 0x12);
        *(u8 *)(pvars + 0x27) = *(const u8 *)(descriptor + 0x13);
        *(u8 *)(pvars + 0x28) = *(const u8 *)(descriptor + 0x14);
        *(u8 *)(pvars + 0x29) = *(const u8 *)(descriptor + 0x15);
        *(u8 *)(pvars + 0x68) = *(const u8 *)(descriptor + 0x3D);
        *(u16 *)(pvars + 0x6C) = *(const u16 *)(descriptor + 0x40);
        *(u8 *)(pvars + 0x2A) = *(const u8 *)(descriptor + 0x16);
        *(u8 *)(pvars + 0x2B) = *(const u8 *)(descriptor + 0x17);
        *(u8 *)(pvars + 0x2C) = *(const u8 *)(descriptor + 0x18);
        *(u8 *)(pvars + 0x2D) = *(const u8 *)(descriptor + 0x19);
        *(u8 *)(pvars + 0x2E) = *(const u8 *)(descriptor + 0x1A);
        *(u8 *)(pvars + 0x69) = *(const u8 *)(descriptor + 0x3E);
        *(u16 *)(pvars + 0x6E) = *(const u16 *)(descriptor + 0x42);
        *(u8 *)(pvars + 0x2F) = *(const u8 *)(descriptor + 0x1B);
        *(u8 *)(pvars + 0x30) = *(const u8 *)(descriptor + 0x1C);
        *(u8 *)(pvars + 0x31) = *(const u8 *)(descriptor + 0x1D);
        *(u8 *)(pvars + 0x32) = *(const u8 *)(descriptor + 0x1E);
        *(u8 *)(pvars + 0x33) = *(const u8 *)(descriptor + 0x1F);
        *(u8 *)(pvars + 0x6A) = *(const u8 *)(descriptor + 0x3F);
        *(u16 *)(pvars + 0x70) = *(const u16 *)(descriptor + 0x44);
        *(f32 *)(pvars + 0x34) = *(const f32 *)(descriptor + 0x20);
        *(f32 *)(pvars + 0x38) = *(const f32 *)(descriptor + 0x24);
        *(f32 *)(pvars + 0x3C) = *(const f32 *)(descriptor + 0x28);
        *(f32 *)(pvars + 0x40) = *(const f32 *)(descriptor + 0x2C);
        *(f32 *)(pvars + 0x44) = *(const f32 *)(descriptor + 0x30);
        *(u8 *)(pvars + 0x6B) = *(const u8 *)(descriptor + 0x48);
        *(u16 *)(pvars + 0x72) = *(const u16 *)(descriptor + 0x46);
        *(u32 *)(pvars + 0x48) = *(const u32 *)(descriptor + 0x34);
        *(u32 *)(pvars + 0x4C) = *(const u32 *)(descriptor + 0x38);
        mode = *(const u8 *)(descriptor + 0x49);
        *(s32 *)(pvars + 0x64) = -1;
        *(u8 *)(pvars + 0x1C) = mode;
        moby_update_bounds(moby);
        func_00476C38(moby);
    }
    return moby;
}
