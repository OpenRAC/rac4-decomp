#include "common.h"

extern s32 func_0045E038(s32);
extern void func_00461E08(int arg0);
extern void func_00461E48(int arg0);
extern void func_0049BFC0(s32, s32, s32, f32, f32, f32, f32);
extern void func_004A13A0(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 func_004A1A60(s32 *arg0, s32 arg1);
extern void func_004DB1D8(s32);
extern s32 func_004FC518(void);
extern s32 func_00505238(s32 handle, u32 value);
extern s32 D_0021EDD4;
extern s32 D_0021EDD8;
extern const char D_0021FC68[];
extern s32 D_00221B78;
extern u8 D_00321B98[];
extern u8 D_00322EA4[];

/* Updates two text entries from the selected item and clears a flag. */
void func_004DA740(void) {
    u8 *b;
    u8 *e;
    u8 *s1;
    char *p;
    s32 i;
    s32 s0;
    f32 x, y, z, w;

    b = D_00322EA4;
    if (*(s32 *)(b + 0x50) != 0) {
        i = *(s32 *)(b + 0x54);
        e = 0;
        if (i >= 0) {
            e = (u8 *)*(s32 *)(b + 0x34) + i * 0x18;
        }
        s1 = *(u8 **)(e + 8);
        if (func_004FC518() >= *(s32 *)(s1 + 8)) {
            s0 = func_004A1A60(&D_00221B78, 0x17);
            func_00505238(s0, func_0045E038(*(s32 *)(s1 + 0xC)));
            s0 = func_004A1A60(&D_00221B78, 0x12);
            func_00505238(s0, func_0045E038(*(s32 *)(s1 + 0x14)));
        } else {
            s0 = func_004A1A60(&D_00221B78, 0x17);
            func_00505238(s0, func_0045E038(0x16F));
            s0 = func_004A1A60(&D_00221B78, 0x12);
            func_00505238(s0, func_0045E038(0x16F));
        }
        func_004A13A0(D_00322EA4, &x, &y, &z, &w);
        func_0049BFC0(0, 0, 0, x, y, z, w);
        if (D_0021EDD4 == 0 && D_0021EDD8 == 1) {
            if (*(s32 *)(D_00322EA4 + 0x94) == 0) {
                func_00461E08(*(s32 *)(s1 + 4));
            } else {
                func_00461E48(*(s32 *)(s1 + 4));
            }
        } else {
            func_00461E08(*(s32 *)(s1 + 4));
        }
        func_004DB1D8(*(s32 *)(s1 + 4));
    } else {
        s0 = func_004A1A60(&D_00221B78, 0x12);
        func_00505238(s0, func_0045E038(0x2F29));
        func_00505238(func_004A1A60(&D_00221B78, 0x17), (u32)D_0021FC68);
    }
    p = D_00321B98;
    *(s32 *)(p + 4) &= ~2;
}
