#include "common.h"

extern void func_L00_005F9BC0(u8 *);
extern void func_L00_005FA008(u8 *, void *, s32);
extern void func_L00_005FE398(f32, f32, f32, f32, u8 *);
extern void func_L00_005FE408(u8 *, f32, f32, f32, f32, f32, f32, f32);
extern void func_L00_005FE4A8(u8 *, f32, f32, f32);
extern s32 func_L01_004BDD78();
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern u8 D_39EC48[];

typedef int Type1 __attribute__((mode(TI)));

/* Initialize the object and its state on first use. */
s32 func_L01_004BD6E0(u8 *object)
{
    u8 *data;
    Type1 position;

    if (object[0x20] != 0)
        return 0;

    data = *(u8 **)(object + 0xAC);
    func_L00_005F9BC0(object);
    func_L00_005FE398(0.7f, 0.1f, 0.8f, 1.5f, object);
    func_L00_005FE408(object, 0.004444444552063942f, 0.004444444552063942f,
                      0.021666666492819786f, 0.09166666865348816f, 0.0f, 0.0f, 0.0f);
    func_L00_005FE4A8(object, 0.0026179938577115536f, 0.0026179938577115536f, 0.05235988274216652f);
    func_L00_005FA008(object, D_39EC48, 0);
    *(s32 *)(data + 0x50) |= 0x302;
    *(f32 *)(data + 0x60) = 0.75f;
    *(f32 *)(data + 0x64) = 1.25f;
    *(f32 *)(data + 0x74) = 15.0f;
    position = *(Type1 *)(object + 0x10);
    *(s32 *)(data + 0x34C) = 0;
    *(Type1 *)(data + 0x3B0) = position;
    object[0x30] = 0xFF;
    func_L01_00591BD8(object, 1, 0);
    if (func_L01_004BDD78(object) != 0) {
        object[0x31] = 0;
        *(u16 *)(object + 0x34) |= 3;
        *(s32 *)(object + 0x98) = 0;
    }
    return 1;
}
