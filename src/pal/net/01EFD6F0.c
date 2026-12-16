/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Type1 {
    void *f0;
    u8 _p4[0xC];
    s32 f10;
    u8 _p14[0x8C];
    s32 fA0;
    u8 _pA4[0xC];
    u8 *fB0;
    s32 fB4;
    s32 fB8;
    char fBC[0x64];
    char f120[0x64];
    s32 f184;
    s32 f188;
    s32 f18C;
    s32 f190;
    s32 f194;
} Type1;

extern void func_01EF382C(void *, s32, s32);
extern void func_01EFD674(u8 *);
extern s32 func_01EF308C(s32, s32, s32 *);
extern s32 func_01EF328C(s32, s32, s32 *);
extern s32 func_01EF339C(s32, void *, void *);
extern s32 func_01EE3A18(void *, const u8 *);
extern char *func_0011A9EC(char *, char *);
extern void func_01F0C090(char *, s32);
extern s32 func_01EF30EC(s32, s32, s32 *);
extern s32 func_01EE3AC0(void *);
extern s32 func_01EE3960(void *);
extern s32 func_01EE3AAC(void *);
extern void func_01F06988(s8 *);
extern s32 func_01EE394C(s32 *);
extern void func_01EFDC88();
extern u8 D_001707B8[];
extern u8 D_0019D898[];
extern u8 D_0019D8A8[];
extern u8 D_0019D838[];
extern u8 D_0019D8C8[];
extern u8 D_0019D8D0__pal[];
extern char D_0019D858[];
extern u8 D_0019D8F0[];
extern u8 D_0019D8F8[];
extern u8 D_0019D908[];
extern u8 D_0019D920[];

/* Builds the object at arg0: base setup and defaults, then reads its settings by name from the table in f0. */
void func_01EFD6F0__pal(Type1 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 name;
    s32 *p;

    func_01EF382C(arg0, arg1, arg3);
    arg0->fB0 = D_001707B8;
    func_01EFD674((u8 *)arg0);
    func_01EF308C((s32)arg0->f0, (s32)D_0019D898, &arg0->fB4);
    func_01EF328C((s32)arg0->f0, (s32)D_0019D8A8, &arg0->f184);
    func_01EF328C((s32)arg0->f0, (s32)D_0019D838, &arg0->f188);
    func_01EF339C((s32)arg0->f0, D_0019D8C8, &arg0->fA0);
    name = func_01EE3A18(arg0->f0, D_0019D8D0__pal);
    if (name != 0) {
        func_0011A9EC(arg0->f120, (char *)name);
    } else {
        func_01F0C090(D_0019D858, 0x45);
    }
    if (func_01EE3A18(arg0->f0, D_0019D8F0) != 0) {
        arg0->fB8 = 1;
    }
    p = &arg0->f10;
    if (func_01EF30EC((s32)arg0->f0, (s32)D_0019D8F8, p) == 0) {
        *p = 1;
    }
    if (func_01EE3AC0(arg0->f0) != 0) {
        func_0011A9EC(arg0->fBC, (char *)func_01EE3AAC((void *)func_01EE3960(arg0->f0)));
    }
    if (arg0->fBC == 0) {
        func_01F0C090(D_0019D858, 0x5A);
    }
    func_01F06988((s8 *)arg0->fBC);
    p = &arg0->f190;
    if (func_01EF30EC((s32)arg0->f0, (s32)D_0019D908, p) == 0) {
        *p = 0;
    }
    p = &arg0->f194;
    if (func_01EF30EC((s32)arg0->f0, (s32)D_0019D920, p) == 0) {
        *p = 0;
    }
    func_01EFDC88(arg0, func_01EE394C(arg0->f0), arg2);
}
