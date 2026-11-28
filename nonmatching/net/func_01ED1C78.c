/* Not matching yet: BYTES 12/284 (tools/try_func.py func_01ED1C78 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { u32 f0; char _p4[0xC]; u32 f10; u32 f14; char _p18[0x30];
                 s32 (*f48)(); u32 f4C; char _p50[0x3C]; u16 *f8C; u8 *f90; } Obj;
typedef struct { u16 f0; u8 f2; } Msg;
typedef struct { u32 f0; u32 f4; char _p8[0xC]; u32 f14; } Buf;

extern void func_0011A518(void *, s32, s32);
extern u16 *func_01ED0BE0(void *, u8);
extern Obj *func_01ED2458(void *);
extern void func_01ED3B08(s32);

s32 func_01ED1C78(void *arg0, s32 arg1, s32 arg2, Msg *arg3) {
    Obj *obj;
    u16 *row;
    u16 *p;
    u8 *slot;
    u16 key;
    u32 i;
    u32 n;
    u32 j;
    Buf buf;

    obj = func_01ED2458(arg0);
    if (obj == NULL) {
        return 8;
    }
    row = func_01ED0BE0(arg0, arg3->f2);
    if (row != NULL) {
        i = 0;
        n = obj->f14;
        if (n != 0) {
            key = arg3->f0;
            p = row;
            slot = obj->f90;
            do {
                if (key == *p || key == *(u16 *)(slot + 8)) {
                    *p = -2;
                    *(u16 *)(slot + 8) = -2;
                    func_01ED3B08(*(s32 *)(slot + 4));
                    if (obj->f48 == NULL) {
                        return 8;
                    }
                    j = 0;
                    for (;;) {
                        if (j >= obj->f0) {
                            return 8;
                        }
                        if (*(u16 *)((u8 *)obj->f8C + j * 2) == arg3->f0) {
                            break;
                        }
                        j++;
                    }
                    func_0011A518(&buf, 0, 0x18);
                    buf.f4 = j;
                    buf.f14 = obj->f4C;
                    ((void (*)(void *))obj->f48)(&buf);
                    return 8;
                }
                slot += 12;
                p++;
                i++;
            } while (i < n);
        }
    }
    return 8;
}
