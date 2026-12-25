/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_strlen(u8 *);
extern s32 func_01EEC4E8(void *arg0, u8 *arg1, s32 arg2, f32 arg3);
extern void assert_fail(char *arg0, s32 arg1);

extern u8 D_0019C670[];

typedef struct {
    s32 pad0[4];
    void (*f10)(void *, s32, s32, u8 *, s32, f32, f32, s32, s32, s32);
} Type3;

typedef struct {
    Type3 *vtable;
} Type2;

typedef struct {
    s32 f0;
    s32 f4;
    s8 pad8[0x10];
    f32 f18;
    f32 f1C;
    s8 pad20[0x60];
    Type2 **f80;
    s8 pad84[0x1C];
    s32 fA0;
    s8 padA4[0x10];
    s32 fB4;
    s32 fB8;
    s32 fBC;
    f32 fC0;
    u8 fC4[4];
} Type1;

/* Measures or truncates the text at arg0->fC4 and invokes the target object's vtable slot 0x10. */
void func_01EF2A3C(Type1 *arg0) {
    Type2 *obj;
    s32 v;
    s32 len;

    obj = *arg0->f80;
    if (obj == NULL) {
        assert_fail((char *)D_0019C670, 0x99);
    }
    if (arg0->f0 == 0 || arg0->fC4 == NULL) {
        assert_fail((char *)D_0019C670, 0x9A);
    }
    v = arg0->fBC;
    len = libc_strlen(arg0->fC4);
    if (arg0->fC0 > 0.0f) {
        len = func_01EEC4E8(obj, arg0->fC4, arg0->fB4, arg0->fC0);
    }
    obj->vtable->f10(obj, arg0->f4, v, arg0->fC4, len, arg0->f18, arg0->f1C, arg0->fB4, arg0->fB8, arg0->fA0);
}
