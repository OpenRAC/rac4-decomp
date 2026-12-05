/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004CBCF0). */
extern s32 func_L00_00520F08(void);
extern void func_L00_00521010(s32 *, s32, s32, s32);
extern void func_L00_00520A68(s32);
extern void func_L00_00520F68(s32);
extern s32 func_L00_004FAAC0(s32, s32, char *, s32);
extern void func_L00_004F8C40(void *, void *, void *);
extern s32 D_004ACE80[];
extern char D_004ACE68[];
extern s32 D_00507A38[];

typedef struct Type2 {
    s32 pad[7];
    s64 *f1C;
} Type2;

typedef struct Type3 {
    Type2 *a;
    s32 b;
    s64 *c;
} Type3;

void func_L00_00507AF0(Type2 *arg0, s32 arg1) {
    Type3 fr;
    s64 saved;

    fr.a = arg0;
    fr.b = func_L00_00520F08();
    fr.c = arg0->f1C;
    if (fr.c != 0) {
        if (arg1 == 0) {
            func_L00_00521010(D_004ACE80, 0x11, 2, fr.b);
        } else {
            func_L00_00520A68(fr.b);
        }
        func_L00_004FAAC0(9, 0xC, D_004ACE68, 0x235);
        saved = fr.c[5];
        fr.c[5] = 0;
        func_L00_004F8C40(fr.c, D_00507A38, &fr);
        fr.c[5] = saved;
        func_L00_004FAAC0(0xA, 0xC, D_004ACE68, 0x23A);
        func_L00_00520F68(fr.b);
    }
}
