#include "common.h"

extern s32 func_00512748(void *arg0);
extern s32 func_00546BC0();
extern void func_L00_00658710();
extern void func_L00_00680CC0();

typedef struct {
    u8 pad0[0xFA];
    u8 fFA[10];
    u8 f104[10];
    u8 pad1[0x9B];
    u8 f1A9;
} S21DFE8;

typedef struct {
    u8 pad0[0x19];
    u8 f19;
    u8 f1A;
    u8 pad1[2];
    u8 f1D;
    u8 pad2[4];
    s8 f22;
    u8 pad3[0x0F];
    s8 f32;
} S21DFF0;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad[0x4C4];
    f32 f4CC[10];
} S38EAC0;

typedef struct {
    u8 f0;
    u8 pad[15];
} S16;

typedef struct {
    S16 a[10];
    u8 b[10];
} S172963;

extern S21DFE8 *D_0021DFE8;
extern S21DFF0 *D_0021DFF0;
extern S38EAC0 D_0038EAC0;
extern s32 D_00172378[];
extern S172963 D_00172963;
extern u8 *D_003660F8[];
extern u8 D_0038F10C[];

void func_L01_006BD448(void) {
    u8 mode;
    s32 a;
    s32 t;

    t = D_0038EAC0.f0;
    mode = D_0021DFE8->f1A9;
    if (t == -1) {
        func_L00_00680CC0(-1);
    } else {
        a = t - (D_00172378[0] - D_0038EAC0.f4);
        func_L00_00680CC0(a > -1 ? a : 0);
    }

    if (D_0021DFF0->f1D != 0 || mode == 3) {
        if (D_0021DFF0->f22 != 0) {
            S172963 *g = &D_00172963;
            s32 i;
            s32 j;
            for (i = 0; i < 10; i++) {
                f32 sum = 0.0f;
                for (j = 0; j < 10; j++) {
                    if ((D_0021DFE8->f104[j] != 0xFF && D_0021DFE8->fFA[j] == i) ||
                        (g->a[j].f0 != 0 && D_00172963.b[j] == i)) {
                        sum += D_0038EAC0.f4CC[j];
                    }
                }
                func_L00_00658710(i, (s32)sum);
            }
        } else {
            s32 j;
            for (j = 0; j < 10; j++) {
                if (D_0021DFE8->f104[j] != 0xFF && D_003660F8[j] != 0) {
                    func_L00_00658710(*(s32 *)(D_003660F8[j] + 0x2F14), (s32)D_0038EAC0.f4CC[j]);
                }
            }
        }
    } else if (D_0021DFF0->f19 != 0 || mode == 2 || mode == 4) {
        if (D_0021DFF0->f22 != 0 && D_0021DFF0->f32 == 0) {
            S172963 *g = &D_00172963;
            s32 i;
            s32 j;
            for (i = 0; i < 10; i++) {
                s32 total = 0;
                for (j = 0; j < 10; j++) {
                    if ((D_0021DFE8->f104[j] != 0xFF && D_0021DFE8->fFA[j] == i) ||
                        (g->a[j].f0 != 0 && D_00172963.b[j] == i)) {
                        total += func_00546BC0(j);
                    }
                }
                func_L00_00658710(i, total);
            }
        } else {
            s32 j;
            for (j = 0; j < 10; j++) {
                if (D_0021DFE8->f104[j] != 0xFF && D_003660F8[j] != 0) {
                    func_L00_00658710(func_00512748(D_003660F8[j]), func_00546BC0(j));
                }
            }
        }
    } else if (D_0021DFF0->f1A != 0 || mode == 1) {
        s32 j;
        for (j = 0; j < 10; j++) {
            func_L00_00658710(j, D_0038F10C[j]);
        }
    }
}
