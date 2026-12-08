/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. BYTES 12/284 (6 words differ).
 *
 * The row rejection uses a different branch-likely form.
 * Loads from the registered callback carrier and stores into its event buffer are scheduled differently.
 * The raw row lookup and the callback registrar still need a shared contract before a match can land.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01ED1C78__pal nonmatching/pal/net/func_01ED1C78.c --diff
 */
#include "common.h"

typedef struct Buf Buf;
typedef struct { u32 f0; char _p4[0xC]; u32 f10; u32 f14; char _p18[0x30];
                 void (*f48)(Buf *); u32 f4C; char _p50[0x3C]; u16 *f8C; u8 *f90; } Obj;
typedef struct { u16 f0; u8 f2; } Msg;
struct Buf { u32 f0; u32 f4; char _p8[0xC]; u32 f14; };

extern void *func_0011A518(void *, s32, s32);
typedef struct Type1 Type1;
typedef struct Type2 Type2;
typedef struct {
    s32 f0, f4;
    char _p8[0xF8];
} ResetEntry;
typedef struct {
    s32 f0;
    u32 f4;
    s32 f8, fC;
    ResetEntry e[64];
} ResetObject;

extern void *func_01ED0BE0(s32, u32);
extern Type2 *func_01ED2458(Type1 *);
extern void func_01ED3B08(ResetObject *);

s32 func_01ED1C78__pal(void *arg0, s32 arg1, s32 arg2, Msg *arg3) {
    Obj *obj;
    u16 *row;
    u16 *p;
    u8 *slot;
    u16 key;
    u32 i;
    u32 n;
    u32 j;
    Buf buf;

    obj = (Obj *)func_01ED2458((Type1 *)arg0);
    if (obj == NULL) {
        return 8;
    }
    row = func_01ED0BE0((s32)arg0, arg3->f2);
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
                    func_01ED3B08(*(ResetObject **)(slot + 4));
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
                    obj->f48(&buf);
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
