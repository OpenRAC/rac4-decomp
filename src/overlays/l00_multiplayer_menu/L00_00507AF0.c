/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

/* C adapted from rac3-decomp func_L39_004CBCF0 */

typedef struct Type1 {
    s32 pad[7];
    s64 *f1C;
} Type1;

typedef struct Type2 {
    Type1 *f0;
    s32 f4;
    s64 *f8;
} Type2;

extern s32 func_L00_00520F08(void);
extern void func_00521010(s32, s32, s32, s32);
extern void *func_L00_00520A68(void *);
extern void func_00520F68(s32);
extern s32 func_L00_004FAAC0(s32, s32, void *, s32);
extern void func_L00_004F8C40(void *, void (*)(void *, void *), void *);
extern void func_L00_00507A38(void *, void *);
extern s32 D_004ACE80[];
extern char D_004ACE68[];

/* Flushes expired sessions while automatic table shrinking is disabled. */
void func_L00_00507AF0(Type1 *arg0, s32 arg1)
{
    Type2 context;
    s64 saved;

    context.f0 = arg0;
    context.f4 = func_L00_00520F08();
    context.f8 = arg0->f1C;
    if (context.f8 != 0) {
        if (arg1 == 0) {
            func_00521010((s32)D_004ACE80, 0x11, 2, context.f4);
        } else {
            func_L00_00520A68((void *)context.f4);
        }
        func_L00_004FAAC0(9, 0xC, D_004ACE68, 0x235);
        saved = context.f8[5];
        context.f8[5] = 0;
        func_L00_004F8C40(context.f8, func_L00_00507A38, &context);
        context.f8[5] = saved;
        func_L00_004FAAC0(0xA, 0xC, D_004ACE68, 0x23A);
        func_00520F68(context.f4);
    }
}
