/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef union {
    s32 i;
    void *p;
} Type3;

typedef struct {
    s32 pad[8];
    s32 (*f20)(void);
} Type2;

typedef struct {
    void *f0;
    Type2 *f4;
    s32 pad[5];
    Type3 *f1C;
} Type1;

extern void func_L00_0051AEE0(Type3 *);
extern Type3 *func_L00_0051AE10(void);

s32 func_L00_00518738(Type1 *arg0) {
    s32 ret;
    s32 value;

    if (arg0->f1C != 0) {
        func_L00_0051AEE0(arg0->f1C);
        arg0->f1C = 0;
    }
    arg0->f1C = func_L00_0051AE10();
    if (arg0->f1C == 0) {
        ret = 0x2715;
    } else {
        value = arg0->f4->f20();
        arg0->f1C->i = value;
        ret = (value == 0) ? 0x2711 : 0;
    }
    return ret;
}
