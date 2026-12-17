#include "common.h"

typedef unsigned int Quad __attribute__((mode(TI)));
extern void func_L00_00710C48(u8 *);
extern void func_00484098(u8 *);
extern s32 func_00488870(u8 *, f32, f32, f32, f32);
extern s32 func_004888E0(u8 *, f32, f32, f32, f32, f32, f32, f32);
extern s32 func_00488980(u8 *, f32, f32, f32);
extern void func_004844E0(u8 *, u64 *, u64 *);
extern void func_L01_005BAEC0(u8 *, u8 *, s32, f32, f32);
extern void func_0047BC38(u8 *, s32);
extern void func_L01_005B0B70(u8 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_0056E7F8(u8 *);
extern void func_L01_005A8928(u8 *);
extern void func_L01_00588B08(u8 *);
extern void func_00473A88(u8 *, s32, s32);
extern f32 func_00472630(f32, f32);
extern f32 func_004725D8(f32, f32);
extern u64 D_00397060[];
extern s32 D_0021DE10;
extern s32 D_0021EBD8;

s32 func_L01_0043A0B8(u8 *obj)
{
    u8 *p;
    s32 count;
    Quad pos;

    if (obj[0x20]) return 0;
    p = *(u8 **)(obj + 0xAC);
    func_L00_00710C48(obj);
    func_00484098(obj);
    func_00488870(obj, 0.7f, 0.1f, 0.8f, 1.5f);
    func_004888E0(obj, 0.00444444455f, 0.00444444455f, 0.0583333373f, 0.091666669f, 0.0f, 0.0f, 0.0f);
    func_00488980(obj, 0.0069813174f, 0.0069813174f, 0.20943953f);
    func_004844E0(obj, D_00397060, NULL);
    *(f32 *)(p + 0x104) = 1.25f;
    *(u32 *)(p + 0xF0) |= 0x302;
    *(f32 *)(p + 0x100) = 0.75f;
    *(f32 *)(p + 0x114) = 15.0f;
    func_L01_005BAEC0(p + 0x3E0, obj + 0x10, 0x8300, 1.0f, 4.0f);
    *(s16 *)(p + 0x6C) = 1;
    *(s16 *)(p + 0x6A) = 1;
    func_0047BC38(obj, 0x10);
    count = *(s32 *)(p + 0x34C);
    if (count <= 0) count = 1;
    p[0x37E] = 0;
    *(s32 *)(p + 0x34C) = count;
    p[0x378] = 20;
    p[0x37A] = 14;
    *(f32 *)(p + 0x35C) = 0.5f;
    *(f32 *)(p + 0x348) = (f32)count;
    p[0x350] = p[0x350] ? p[0x350] : 1;
    func_L01_005B0B70(obj, 10, -1, 2, 7, 0xFFFF, 0xFFFF, -1, -1);
    *(f32 *)(p + 0xE4) = 1.5f;
    *(s32 *)(p + 0xE8) = 4;
    p[0xE0] = 0;
    *(u16 *)(obj + 0x36) |= 0x10;
    *(s8 *)(p + 0x2B8) = -1;
    if (p[0x460]) {
        func_L01_0056E7F8(obj);
        if (!p[0x461]) {
            func_L01_005A8928(obj);
            func_00473A88(obj, 12, -1);
        } else {
            func_00473A88(obj, 11, -1);
        }
    } else {
        func_L01_0056E7F8(obj);
        func_L01_00588B08(obj);
        func_L01_005A8928(obj);
        func_00473A88(obj, 13, -1);
    }
    pos = *(Quad *)(obj + 0x10);
    *(Quad *)(p + 0x4D0) = 0;
    *(s32 *)(p + 0x4A0) = 0;
    *(s32 *)(p + 0x4A4) = 0;
    *(s32 *)(p + 0x4A8) = 0;
    *(Quad *)(p + 0x4C0) = pos;
    *(f32 *)(p + 0x494) = func_00472630(10.0f, 30.0f);
    *(f32 *)(p + 0x4B4) = func_004725D8(3.7f, 4.3f);
    *(f32 *)(obj + 0x70) = *(f32 *)(*(u8 **)(obj + 0x24) + 0x24) * 1.25f;
    if ((D_0021DE10 == 1 || D_0021DE10 == 21) && D_0021EBD8 == 20)
        *(s16 *)(obj + 0x32) = 0x100;
    return 1;
}
