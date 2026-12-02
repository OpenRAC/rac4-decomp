/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern void func_01EF382C(void *);
extern s32 func_0011A8A0(void *, const u8 *);
extern s32 func_01EE3960(void *arg0);
extern void *func_01EE3A18(s32, void *);
extern s32 func_01EE3AAC(void *arg0);
extern s32 func_01EE3AC0(void *arg0);
extern void *func_01EEDCD0(void *, const void *, s32);
extern s32 func_01EF308C(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EF3164(s32, void *, void *);
extern void func_01EF31D0(s32, void *, void *);
extern void func_01EF328C(s32, void *, void *);
extern void func_01EF3318(s32, void *, void *);
extern s32 func_01EF339C(s32 a,void *b,void *out);
extern void func_01EF5938(void *);
extern void func_01F06988(void *);
extern void func_01F0C090(const char *, s32);
extern u8 D_00170088[];
extern u8 D_0019C900[];
extern u8 D_0019C910[];
extern u8 D_0019C920[];
extern u8 D_0019C928[];
extern u8 D_0019C930[];
extern u8 D_0019C938[];
extern u8 D_0019C948[];
extern u8 D_0019C958[];
extern u8 D_0019C968[];
extern u8 D_0019C980[];
extern u8 D_0019C998[];
extern u8 D_0019C9B0[];
extern u8 D_0019C9B8[];
extern u8 D_0019C9C0[];
extern u8 D_0019C9D0[];
extern u8 D_0019C9D8[];
extern u8 D_0019C9E0[];
extern char D_0019C9F0[];

/* Net object setup: stores its tables and flags, then calls the init helpers. */
void func_01EF5A14(u8 *obj) {
    void *sp0;
    s32 s1;
    void *name;
    void *temp;

    func_01EF382C(obj);
    *(u32 *)(obj + 0xB0) = (u32)D_00170088;
    func_01EF5938(obj);
    func_01EF308C(*(s32 *)obj, (s32)D_0019C900, (s32 *)(obj + 0xB4));
    func_01EF3164(*(s32 *)obj, D_0019C910, obj + 0xBC);
    func_01EF31D0(*(s32 *)obj, D_0019C920, obj + 0xB8);
    name = func_01EE3A18(*(s32 *)obj, D_0019C928);
    if (name != 0 && func_0011A8A0(name, D_0019C930) == 0) {
        *(u32 *)(obj + 0xC4) = 0;
    }
    func_01EF328C(*(s32 *)obj, D_0019C938, obj + 0x30);
    func_01EF328C(*(s32 *)obj, D_0019C948, obj + 0x2C);
    func_01EF328C(*(s32 *)obj, D_0019C958, obj + 0xCC);
    func_01EF328C(*(s32 *)obj, D_0019C968, obj + 0xD0);
    func_01EF328C(*(s32 *)obj, D_0019C980, obj + 0xD4);
    func_01EF328C(*(s32 *)obj, D_0019C998, obj + 0xD8);
    func_01EF339C(*(s32 *)obj, D_0019C9B0, obj + 0xA0);
    temp = func_01EE3A18(*(s32 *)obj, D_0019C9B8);
    *(void **)(obj + 0xC0) = temp;
    if (temp != 0) {
        *(u32 *)(obj + 0x10) = 1;
        func_01F06988((void *)temp);
    } else {
        *(u32 *)(obj + 0x10) = 0;
    }
    sp0 = 0;
    if (func_01EF339C(*(s32 *)obj, D_0019C9C0, &sp0) != 0) {
        s1 = 0;
        if (func_0011A8A0(sp0, D_0019C9D0) == 0 || func_0011A8A0(sp0, D_0019C9D8) == 0) {
            s1 = 1;
        }
        *(s32 *)(obj + 0x10) = s1;
    }
    *(u32 *)(obj + 0xC8) = 0;
    s1 = 0;
    func_01EF3318(*(s32 *)obj, D_0019C9E0, obj + 0xC8);
    if (func_01EE3AC0(*(void **)obj) != 0) {
        s1 = func_01EE3AAC(func_01EE3960(*(void **)obj));
    }
    if (s1 == 0) {
        func_01F0C090(D_0019C9F0, 0x7A);
    }
    obj += 0xDC;
    func_01EEDCD0(obj, s1, 0x80);
    func_01F06988(obj);
}
