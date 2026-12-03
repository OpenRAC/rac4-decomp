/* cflags: @ee296 -O2 -G8 */
#include "common.h"

typedef struct Obj {
    s32 unk0;
    u8 pad[0x30];
    s32 unk34;
    s32 unk38;
    s32 unk3C;
} Obj;

extern void func_0011EAA0(char *file, s32 line, char *expr);
extern Obj *func_01EE15D8(Obj *o);
extern void *func_01EE18D0(s32 a0, s32 a1, s32 a2, s32 a3);
extern void func_01EE1A10(Obj *o);
extern s32 func_01EE1AE8(void *a0, void *a1, s32 a2);

extern s32 D_0016A934[];
extern s32 D_0016A938[];
extern char D_00199F28[];
extern char D_0019A2C8[];
extern char D_0019A2F0[];

s32 func_01EE0430(Obj *arg0, u8 *arg1, u32 arg2) {
    u32 pos = 3;
    u8 *p = arg1;
    u32 v;
    v = *p++;
    v = (v << 8) + *p++;
    v = (v << 8) + *p++;
    if (v + pos != arg2) {
        func_0011EAA0(D_00199F28, 0x440, D_0019A2C8);
    }
    while (pos < arg2) {
        u32 len;
        void *obj;
        s32 r;
        len = *p++;
        len <<= 8;
        len += *p++;
        len <<= 8;
        len += *p++;
        obj = func_01EE18D0(0, D_0016A934[0], D_0016A938[0], arg0->unk3C);
        pos += 3;
        r = func_01EE1AE8(obj, p, len);
        p += len;
        if (r != len) {
            func_0011EAA0(D_00199F28, 0x451, D_0019A2F0);
        }
        pos += len;
        if (arg0->unk34 == 0) {
            arg0->unk34 = (s32)obj;
        } else if (func_01EE15D8(obj) == 0) {
            func_01EE1A10(obj);
        }
    }
    arg0->unk0 = 8;
    return pos;
}
