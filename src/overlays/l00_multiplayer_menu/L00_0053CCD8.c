/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_00500EC8. */
#include "common.h"

extern s32 func_L00_00516F10(void);
extern void func_L00_004F84C8(s32, s32, s32, s32, s32);
extern s32 func_0011AB04(const char *);
extern s32 func_0011D920(char *, const char *, ...);
extern s32 func_00127368(const char *, void *);
extern char D_L00_004B0420[];
extern char D_L00_004B0428[];
extern char D_L00_004B0438[];

typedef struct S_004DB110 {
    s32 unk0;
    char *buf;
} S_004DB110;

typedef struct L {
    s32 unk0;
    s32 count;
    char **names;
    s32 *values;
    s32 capacity;
} L;

typedef struct T {
    s32 unk0;
    s32 unk4;
} T;

typedef struct S {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    L *list;
    T *unk10;
} S;

typedef struct A {
    s32 unk0;
    void *unk4;
    char pad8[0x14];
    char unk1C[0x14];
    void *unk30;
    char pad34[0x1C];
} A;

typedef struct C {
    s32 mode;
    void *arg;
} C;

extern void func_L00_00516F68(S_004DB110 *);
extern s32 func_L00_00516FC0(S_004DB110 *, s32);
extern long func_L00_0052D600(void *);
extern s32 func_L00_0053D010(S *, char *, s32);
extern s32 func_L00_004FAAC0(s32, s32, char *, s32);
extern s32 *func_L00_004F8BE0(s32, C *);

s32 func_L00_0053CCD8(S *self, s32 mode, void *arg, s32 *out) {
    A a;
    char st[0x70];
    C c;
    s32 result;
    long id;
    S_004DB110 *ctx;
    L *list;
    s32 i;
    s32 j;
    s32 *r;
    const char *postfix = D_L00_004B0420;

    ctx = 0;
    result = 0;
    if (arg == 0) {
        return 0;
    }
    c.mode = mode;
    if (mode == 1) {
        a.unk30 = arg;
        a.unk4 = a.unk1C;
        c.arg = &a;
    } else if (mode != 2) {
        func_L00_004F84C8(0xB, 0xD8, 0xA5, 0, 0);
        goto end;
    }
    ctx = (S_004DB110 *)func_L00_00516F10();
    if (ctx == 0) {
        func_L00_004F84C8(0xB, 0xD8, 0x807, 0, 0);
        goto end;
    }
    list = self->list;
    id = func_L00_0052D600(arg);
    for (i = 0; i < list->count; i++) {
        if (func_L00_00516FC0(ctx, func_0011AB04(list->names[i]) + 0x11) == 0) {
            func_L00_004F84C8(0xB, 0xD8, 0x21, 0, 0);
            goto end;
        }
        j = 0;
        for (;;) {
            func_0011D920(ctx->buf, D_L00_004B0428, list->names[i], id, postfix, j);
            j++;
            if (func_00127368(ctx->buf, st) < 0) {
                break;
            }
            if (mode == 1) {
                if (func_L00_0053D010(self, ctx->buf, list->values[i]) == 0) {
                    break;
                }
            }
        }
        func_L00_004FAAC0(5, 0xB, D_L00_004B0438, 0x135);
        r = func_L00_004F8BE0(self->unk10->unk4, &c);
        func_L00_004FAAC0(6, 0xB, D_L00_004B0438, 0x138);
        if (r != 0) {
            result = 1;
            out[0] = r[0];
            out[1] = r[1];
            goto end;
        }
    }
end:
    if (ctx != 0) {
        func_L00_00516F68(ctx);
    }
    return result;
}
