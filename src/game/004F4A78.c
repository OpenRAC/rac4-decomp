/* cflags: */
/* C from the PAL source 004F5AF8.c) (same code), renamed to the US addresses retail uses. */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern f32 D_00221F3C;
extern s32 D_00221F30;
extern s32 D_00221F10;
extern f32 D_00221F34;
extern f32 D_00221F38;
extern s32 D_00221218;

extern void func_004F48F8(u8 *obj, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
extern void func_0046C978(u8 *obj, s32 flag, void *out);
extern f32 func_00453B10(f32, f32);
extern f32 func_00453940(f32);
extern void func_004493E8(void *, void (*)(void *), void *);
extern void func_004F48B8(void *);

void func_004F4A78(u8 *obj)
{
    u128 buf;
    f32 f;

    *(u16 *)(obj + 0x34) |= 0x10;
    func_004F48F8(obj, 0x38, 0x88, 0x40, 0x80, 0x18, 0x40, 0x18, 0x64);
    func_0046C978(obj, *(s16 *)(obj + 0xBC) == 10, &buf);
    D_00221F3C = func_00453B10(D_00221F3C, 0.06690429f);
    f = func_00453940(D_00221F3C);
    *(u128 *)&D_00221F10 = buf;
    D_00221F34 = 0.04f;
    D_00221F38 = 0.07f;
    D_00221F30 = (((s32)((f * 0.5f + 0.5f) * 13.0f) + 0x17) << 24) | 0xC0;
    func_004493E8(&D_00221218, func_004F48B8, obj);
}
