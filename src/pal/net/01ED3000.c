/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_00178298. */
#include "common.h"

typedef struct {
    void *(*create)(void);
    void (*f4)(void *);
    void (*f8)(void *);
    s32 (*fC)(void *, void *, s32);
    s32 (*f10)(void *, void *, s32, s32);
} StreamOps;

typedef struct {
    s32 type;
    s32 mode;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    void (*f20)(void *);
    void (*f24)(void *);
    s32 (*f28)(void *, void *, s32);
    s32 (*f2C)(void *, void *, s32, s32);
    u8 pad30[8];
    void *context;
} Stream;

extern s32 func_01EA9550(void *out, unsigned long size);
extern u32 func_01ED3A18(void);
extern void func_01ED3278();
extern void func_01ED3A30(void);
extern void func_01ED3A38(void);
extern s32 func_01ED3A40(void);
extern s32 func_01ED3A48(void);
extern StreamOps *D_00167FC4;
extern StreamOps *D_00167FC8;
extern StreamOps *D_00167FCC;

void *func_01ED3000(s32 type, s32 mode) {
    Stream *s;

    s = 0;
    func_01EA9550(&s, 0xA1C);
    if (s == 0) {
        return 0;
    }
    s->type = type;
    s->mode = mode;
    if (s->mode == 1) {
        switch (s->type) {
        case 0:
        case 1:
            s->context = (void *)func_01ED3A18();
            s->f20 = (void (*)(void *))func_01ED3A38;
            s->f24 = (void (*)(void *))func_01ED3A30;
            s->f8 = 0;
            s->fC = 0;
            s->f10 = 0;
            s->f14 = 0;
            s->f18 = 0;
            s->f1C = 0;
            s->f28 = (s32 (*)(void *, void *, s32))func_01ED3A40;
            s->f2C = (s32 (*)(void *, void *, s32, s32))func_01ED3A48;
            break;
        case 2:
            s->f8 = 0x140;
            s->fC = 0x21;
            s->f10 = 0x140;
            s->f14 = 0x140;
            s->f18 = 0x140;
            s->f1C = 0x140;
            if (D_00167FC4 != 0) {
                s->context = D_00167FC4->create();
                s->f20 = D_00167FC4->f4;
                s->f24 = D_00167FC4->f8;
                s->f28 = D_00167FC4->fC;
                s->f2C = D_00167FC4->f10;
            }
            break;
        case 4:
            s->f8 = 0x168;
            s->fC = 7;
            s->f10 = 0x168;
            s->f14 = 0x168;
            s->f18 = 0x168;
            s->f1C = 0x168;
            if (D_00167FCC != 0) {
                s->context = D_00167FCC->create();
                s->f20 = D_00167FCC->f4;
                s->f24 = D_00167FCC->f8;
                s->f28 = D_00167FCC->fC;
                s->f2C = D_00167FCC->f10;
            }
            break;
        case 3:
            s->f8 = 0x140;
            s->fC = 8;
            s->f10 = 0x140;
            s->f14 = 0x140;
            s->f18 = 0x140;
            s->f1C = 0x140;
            if (D_00167FC8 != 0) {
                s->context = D_00167FC8->create();
                s->f20 = D_00167FC8->f4;
                s->f24 = D_00167FC8->f8;
                s->f28 = D_00167FC8->fC;
                s->f2C = D_00167FC8->f10;
            }
            break;
        }
    } else if (s->mode == 2) {
        switch (s->type) {
        case 0:
        case 1:
            s->context = (void *)func_01ED3A18();
            s->f20 = (void (*)(void *))func_01ED3A38;
            s->f24 = (void (*)(void *))func_01ED3A30;
            s->f8 = 0;
            s->fC = 0;
            s->f10 = 0;
            s->f14 = 0;
            s->f18 = 0;
            s->f1C = 0;
            s->f28 = (s32 (*)(void *, void *, s32))func_01ED3A40;
            s->f2C = (s32 (*)(void *, void *, s32, s32))func_01ED3A48;
            break;
        case 2:
            s->f8 = 0x140;
            s->fC = 0x21;
            s->f10 = 0x140;
            s->f14 = 0x140;
            s->f18 = 0x140;
            s->f1C = 0x140;
            if (D_00167FC4 != 0) {
                s->context = D_00167FC4->create();
                s->f20 = D_00167FC4->f4;
                s->f24 = D_00167FC4->f8;
                s->f28 = D_00167FC4->fC;
                s->f2C = D_00167FC4->f10;
            }
            break;
        case 4:
            s->f8 = 0x168;
            s->fC = 7;
            s->f10 = 0x168;
            s->f14 = 0x168;
            s->f18 = 0x168;
            s->f1C = 0x168;
            if (D_00167FCC != 0) {
                s->context = D_00167FCC->create();
                s->f20 = D_00167FCC->f4;
                s->f24 = D_00167FCC->f8;
                s->f28 = D_00167FCC->fC;
                s->f2C = D_00167FCC->f10;
            }
            break;
        case 3:
            s->f8 = 0x140;
            s->fC = 8;
            s->f10 = 0x140;
            s->f14 = 0x140;
            s->f18 = 0x140;
            s->f1C = 0x140;
            if (D_00167FC8 != 0) {
                s->context = D_00167FC8->create();
                s->f20 = D_00167FC8->f4;
                s->f24 = D_00167FC8->f8;
                s->f28 = D_00167FC8->fC;
                s->f2C = D_00167FC8->f10;
            }
            break;
        }
    } else {
        func_01ED3278(s);
        s = 0;
    }
    if (s != 0 && s->context == 0) {
        func_01ED3278(s);
        s = 0;
    }
    return s;
}
