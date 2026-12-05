#include "common.h"

extern char *func_0011A9EC(char *, char *);

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    s32 f1C;
    u8 pad20[0x3F0];
    u8 f410[10][16];
} Type1;

typedef struct {
    u8 pad0[0x260];
    u8 f260[10][16];
    u8 pad360[0x168];
    s32 f468[10];
} Type2;

extern s32 func_L00_00745360(Type2 *arg0, s32 arg1, s32 arg2);
extern Type1 D_1E0D78[];

void func_L00_007454A0(Type2 *arg0) {
    s32 i;
    s32 j;

    for (i = 0; i < 10; i++) {
        if (D_1E0D78->f410[i][0] != 0) {
            func_0011A9EC((char *)arg0->f260[i], (char *)D_1E0D78->f410[i]);
        } else {
            arg0->f260[i][0] = 0;
        }
        arg0->f468[i] = i;
    }
    if (D_1E0D78->f1C != -1) {
        for (i = 0; i < 10; i++) {
            for (j = i + 1; j < 10; j++) {
                if (func_L00_00745360(arg0, arg0->f468[i], arg0->f468[j])) {
                    s32 tmp = arg0->f468[i];
                    arg0->f468[i] = arg0->f468[j];
                    arg0->f468[j] = tmp;
                }
            }
        }
    }
}
