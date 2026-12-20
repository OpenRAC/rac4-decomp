#include "common.h"

extern f32 func_L00_005DD730(void *);
extern void func_L00_0066CC68(s32, s32);
extern s32 func_L00_0066D220(s32, s32, void *);
extern void func_L01_00493968(void *);
extern void func_L01_004939C0(void *);
extern void func_L01_00493B48(void *, s32);
extern s32 func_L01_00626740(s32, s32);

/* Update the object's state and transition progress. */
void func_L01_00493758(void *arg0)
{
    u8 *o = arg0;
    u8 *s = *(u8 **)(o + 0xAC);
    s32 changed;

    switch (o[0x20]) {
    case 0:
        func_L01_004939C0(o);
        break;
    case 1:
        if ((o[0xBE] ^ 1) & 1) {
            o[0xBE] |= 1;
            changed = 1;
        } else {
            changed = 0;
        }
        if (changed) {
            *(u16 *)(o + 0x36) &= ~0x10;
            *(f32 *)(s + 0x64) = 0.0f;
        }
        break;
    case 2:
        if (!func_L01_00626740(0, (s32)o))
            func_L00_0066D220(0, 4, o);
        *(f32 *)(s + 0x64) = func_L00_005DD730(o) / 12.0f;
        if (o[0x55] & 2) {
            func_L00_0066CC68(0, (s32)o);
            func_L01_00493B48(o, 3);
        }
        break;
    case 3:
        if ((o[0xBE] ^ 1) & 1) {
            o[0xBE] |= 1;
            changed = 1;
        } else {
            changed = 0;
        }
        if (changed) {
            *(u16 *)(o + 0x36) |= 0x10;
            *(f32 *)(s + 0x64) = 1.0f;
        }
        break;
    case 4:
        if (!func_L01_00626740(0, (s32)o))
            func_L00_0066D220(0, 4, o);
        *(f32 *)(s + 0x64) = 1.0f - func_L00_005DD730(o) / 5.0f;
        if (o[0x55] & 2) {
            func_L00_0066CC68(0, (s32)o);
            func_L01_00493B48(o, 1);
        }
        break;
    case 5:
        break;
    }
    func_L01_00493968(o);
}
