#include "common.h"

extern f32 func_L00_005DD730(void *);
extern void func_L00_0066CC68(s32, s32);
extern s32 func_L00_0066D220(s32, s32, void *);
extern void func_L01_00493968(void *);
extern void func_L01_004939C0(void *);
extern void func_L01_00493B48(void *, s32);
extern s32 func_L01_00626740(s32, s32);

/* Updates a moby with a part that rises and sinks: keeps the progress at pvars +0x64 (0 lowered,
   1 raised) through the lowered, rising, raised and sinking states, then places the linked part. */
void func_L01_00493758(void *arg0)
{
    u8 *moby = arg0;
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 entered;

    switch (moby[0x20]) {
    case 0:
        func_L01_004939C0(moby);
        break;
    case 1:
        if ((moby[0xBE] ^ 1) & 1) {
            moby[0xBE] |= 1;
            entered = 1;
        } else {
            entered = 0;
        }
        if (entered) {
            *(u16 *)(moby + 0x36) &= ~0x10;
            *(f32 *)(vars + 0x64) = 0.0f;
        }
        break;
    case 2:
        if (!func_L01_00626740(0, (s32)moby))
            func_L00_0066D220(0, 4, moby);
        *(f32 *)(vars + 0x64) = func_L00_005DD730(moby) / 12.0f;
        if (moby[0x55] & 2) {
            func_L00_0066CC68(0, (s32)moby);
            func_L01_00493B48(moby, 3);
        }
        break;
    case 3:
        if ((moby[0xBE] ^ 1) & 1) {
            moby[0xBE] |= 1;
            entered = 1;
        } else {
            entered = 0;
        }
        if (entered) {
            *(u16 *)(moby + 0x36) |= 0x10;
            *(f32 *)(vars + 0x64) = 1.0f;
        }
        break;
    case 4:
        if (!func_L01_00626740(0, (s32)moby))
            func_L00_0066D220(0, 4, moby);
        *(f32 *)(vars + 0x64) = 1.0f - func_L00_005DD730(moby) / 5.0f;
        if (moby[0x55] & 2) {
            func_L00_0066CC68(0, (s32)moby);
            func_L01_00493B48(moby, 1);
        }
        break;
    case 5:
        break;
    }
    func_L01_00493968(moby);
}
