/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 D_1B6700[];
extern s32 D_00167F34[];
extern void func_01EB4E98(void);
extern void func_01EB4F80(void);
extern void func_01EB4FF0(void);
extern void func_01EB4E10(void);
extern void func_01EB4E40(void);
extern void func_01EB4E68(void);
extern void func_01EB4DB0(void);
extern void func_01EB4DD0(void);
extern void func_01EB4DE8(void);
extern void func_01EB5018(void);
extern void func_01EB5398(void);
extern void func_01EB53D8(void);
extern void func_01EB5458(void);
extern void func_01EB5540(void);
extern void func_01EB55C0(void);
extern void func_01EB56A0(void);
extern void func_01EB5758(void);
extern void func_01EB5810(void);
extern void func_01EB58E8(void);
extern void func_01EB59A0(void);
extern void func_01EB5A28(void);
extern void func_01EB5A58(void);
extern void func_01EB5A88(void);
extern void func_01EB5B08(void);
extern void func_01EB5B88(void);
extern void func_01EB5BC8(void);
extern void func_01EB5EA0(void);

/* Fills the entry table at D_1B6700, publishes it and returns it. */
s32 *func_01EB4B60(void)
{
    D_1B6700[0] = (s32)func_01EB4E98;
    D_1B6700[1] = (s32)func_01EB4F80;
    D_1B6700[2] = (s32)func_01EB5018;
    D_1B6700[3] = (s32)func_01EB5398;
    D_1B6700[4] = (s32)func_01EB53D8;
    D_1B6700[5] = (s32)func_01EB5458;
    D_1B6700[6] = (s32)func_01EB5540;
    D_1B6700[7] = (s32)func_01EB55C0;
    D_1B6700[8] = (s32)func_01EB56A0;
    D_1B6700[9] = (s32)func_01EB5758;
    D_1B6700[0xA] = (s32)func_01EB5810;
    D_1B6700[0xB] = (s32)func_01EB58E8;
    D_1B6700[0xD] = (s32)func_01EB5A28;
    D_1B6700[0xE] = (s32)func_01EB5A58;
    D_1B6700[0xF] = (s32)func_01EB5A88;
    D_1B6700[0xC] = (s32)func_01EB59A0;
    D_1B6700[0x10] = (s32)func_01EB5B08;
    D_1B6700[0x11] = (s32)func_01EB5B88;
    D_1B6700[0x12] = (s32)func_01EB5BC8;
    D_1B6700[0x13] = (s32)func_01EB4FF0;
    D_1B6700[0x14] = (s32)func_01EB4DB0;
    D_1B6700[0x15] = (s32)func_01EB4DD0;
    D_1B6700[0x16] = (s32)func_01EB4DE8;
    D_1B6700[0x17] = (s32)func_01EB4E10;
    D_1B6700[0x18] = (s32)func_01EB4E40;
    D_1B6700[0x19] = (s32)func_01EB4E68;
    D_1B6700[0x1A] = (s32)func_01EB5EA0;
    D_00167F34[0] = (s32)D_1B6700;
    return D_1B6700;
}
