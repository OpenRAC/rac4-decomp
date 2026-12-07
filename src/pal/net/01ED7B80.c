/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    char f8[0x10];
    s32 f18;
    s32 f1C;
    u8 f20;
    u8 pad21[0xF];
    s32 f30;
    s32 f34;
    u8 f38[0x40];
    char f78[0x11];
    u8 f89;
    u8 pad8A[0x12];
    u8 f9C[0x70];
    s32 f10C;
    s32 f110;
    s32 f114;
    s32 f118;
} Type1;

typedef struct {
    u8 pad0[0xD4];
    u8 fD4[0x70];
    u8 pad144[0x2C];
} Type2;

extern void *func_0011A518(void *, s32, s32);
extern void *func_0011A370(void *, void *, s32);
extern s32 func_0011AB04(char *);
extern char *func_0011AFC8(char *, char *, s32);
extern void func_01EA2750(Type2 *);

void func_01ED7B80(Type1 *arg0, char *arg1, char *arg2, s32 arg3, s32 arg4) {
    Type2 info;

    func_0011A518(arg0, 0, 0x11C);
    func_01EA2750(&info);
    func_0011A370(arg0->f9C, info.fD4, 0x70);
    arg0->f34 = arg4;
    arg0->f0 = 1;
    if (arg1 != 0) {
        func_0011AFC8(arg0->f78, arg1, func_0011AB04(arg1) + 1);
    } else {
        arg0->f78[0] = 0;
    }
    arg0->f10C = 0x100;
    func_0011A518(arg0->f38, 0, 0x40);
    arg0->f89 = 0;
    arg0->f4 = 1;
    func_0011AFC8(arg0->f8, arg2, func_0011AB04(arg2) + 1);
    arg0->f18 = arg3;
    arg0->f1C = 0;
    arg0->f20 = 0;
    arg0->f30 = 0;
    arg0->f110 = 0;
    arg0->f114 = 0;
    arg0->f118 = 0;
}
