/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern void func_0011A5D0(u8 *, u8 *);
extern void func_0011A9EC(void *, void *);
extern s32 func_0011AB04(u8 *);
extern void func_01F0C090(const char *, s32);
extern u8 D_0019B460[];
extern u8 D_0019B540[];
extern s64 D_0019B558[];
extern u8 D_0019B570[];
extern u8 D_0019B578[];
extern u8 D_0019B5C8[];
extern u8 D_0019B608[];
extern u8 D_0019B658[];
extern u8 D_0019B678[];

/* Builds a record from the table at D_0019B558, folds in the tables below it and sends the result to arg2. */
s32 func_01EE7904(s32 arg0, s32 arg1, u8 *arg2, s32 length) {
    u8 buf[0x80];
    s64 sp80[0x40];

    ((void (*)(s8 *, s8 *, ...))func_0011D920)((s8 *)buf, (s8 *)D_0019B540, arg1);
    __builtin_memcpy(sp80, D_0019B558, 22);
    func_0011A5D0((u8 *)sp80, D_0019B570);
    func_0011A5D0((u8 *)sp80, D_0019B578);
    func_0011A5D0((u8 *)sp80, D_0019B5C8);
    func_0011A5D0((u8 *)sp80, buf);
    func_0011A5D0((u8 *)sp80, D_0019B608);
    func_0011A5D0((u8 *)sp80, D_0019B5C8);
    func_0011A5D0((u8 *)sp80, D_0019B658);
    func_0011A5D0((u8 *)sp80, D_0019B678);
    if ((u32)func_0011AB04((u8 *)sp80) >= 0x200U) {
        func_01F0C090(D_0019B460, 0x5BA);
    }
    func_0011A9EC(arg2, sp80);
    return func_0011AB04(arg2);
}
