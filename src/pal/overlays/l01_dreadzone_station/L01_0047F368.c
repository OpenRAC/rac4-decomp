/* cflags: -O2 -G8 */
#include "common.h"

extern u8 D_L01_00221AF0[];
void *D_L01_00221B00 = D_L01_00221AF0;
u32 D_L01_00221B04 = 0x7F804020;
u32 D_L01_00221B08 = 0x00804020;
f32 D_L01_00221B10[2] __attribute__((aligned(8))) = { 1.0f, 0.0f };
f32 D_L01_00221B18[2] __attribute__((aligned(8))) = { 6.0f, 0.0f };
f32 D_L01_00221B20[2] __attribute__((aligned(8))) = { 4.0f, 0.0f };

extern s32 func_L01_00588B08(void *object);
extern void func_L01_00516098(u8 *obj);

/* Initialise a station block the first time, then always run the second update. */
void func_L01_0047F368(u8 *obj)
{
    u8 *block;

    block = *(u8 **)(obj + 0xAC);
    if (obj[0x20] == 0) {
        obj[0x20] = 1;
        *(void **)(block + 0x14) = D_L01_00221B10;
        *(void **)(block + 0x10) = D_L01_00221B18;
        *(s32 *)(block + 0xC) = 1;
        *(void **)(block + 0x4) = D_L01_00221B00;
        *(u32 *)(block + 0x18) = D_L01_00221B04;
        *(u32 *)(block + 0x1C) = D_L01_00221B08;
        *(void **)(block + 0x8) = D_L01_00221B20;
        *(s32 *)(block + 0x0) = 0;
        *(u32 *)(block + 0x20) = D_L01_00221B04;
        func_L01_00588B08(obj);
    }
    func_L01_00516098(obj);
}
