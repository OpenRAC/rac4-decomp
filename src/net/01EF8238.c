/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern s32 func_0011A8A0(const char *, const char *);
extern void func_01EE60F8(void *, void *);
typedef struct { char _p0[0x54]; void (*f54)(void *, s32, s32, s32, s32); } VTab;
typedef struct { VTab *vt; } Obj;
extern Obj *func_01EEE1FC(void);
extern void *func_01EF3E04(void *);
extern void func_01EF8A64(void *arg0, s32 arg1, s32 arg2);
extern void func_01F075F4(char *arg0);
extern void func_01F0760C(void *arg0, s32 arg1);
extern u16 func_01F07688(void *arg0);
extern u16 func_01F07690(void *arg0);
extern s32 func_01F076A4(void *arg0);
extern void func_01F0C090(char *arg0, s32 arg1);
extern u8 D_0019D070[];
extern char D_0019D0D0[];

void func_01EF8238(s32 arg0, s32 arg1, s32 arg2, void *arg3)
{
    u8 buf[0x270];
    s32 s0;
    s32 temp;
    s32 s2;
    s32 s3;
    Obj *s1;
    void **p;

    if (arg1 == 0) {
        func_01F0C090((char *)D_0019D070, 0x6A);
    }
    s2 = 0;
    func_01F075F4((char *)buf);
    func_01EE60F8(arg3, buf);
    p = (void **)(*(s32 *)((char *)arg3 + 0x6358) + 8);
    for (s3 = 0; s3 < 0x100; s3++) {
        s2 = *(s32 *)p;
        p = (void **)((char *)p + 4);
        if (func_0011A8A0((char *)func_01EF3E04((void *)s2), D_0019D0D0) != 0)
            continue;
        temp = *(s32 *)((char *)s2 + 0x140);
        if (temp == func_01F076A4(buf))
            break;
    }
    if (s2 == 0) {
        func_01F0C090((char *)D_0019D070, 0x7D);
    }
    func_01EF8A64((void *)s2, arg1, arg2);
    if (arg0 != 0xC8) {
        func_01F0C090((char *)D_0019D070, 0x87);
    }
    s1 = func_01EEE1FC();
    s0 = func_01F076A4(buf);
    s2 = func_01F07688(buf);
    s3 = func_01F07690(buf);
    s1->vt->f54(s1, s0, arg1, s2, s3);
    func_01F0760C(buf, 2);
}
