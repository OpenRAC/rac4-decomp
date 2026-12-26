#include "common.h"

typedef struct Type2 {
    u8 pad0[0x30];
    f32 f30;
} Type2;

typedef struct Type1 {
    u8 pad0[0xAC];
    Type2 *vars;
} Type1;

typedef struct Type3 {
    u8 pad0[0x40];
    Type1 *f40;
    u8 pad44[0x18];
    f32 f5C;
} Type3;

/* Adds 1.0f to the float at f40->fAC->f30 and copies the sum to f5C; stores 0.0f there when f40 is null. */
void func_L02_00488618(void *a0, Type3 *a1)
{
    if (a1->f40 != 0) {
        Type2 *vars = a1->f40->vars;
        vars->f30 += 1.0f;
        a1->f5C = vars->f30;
    } else {
        a1->f5C = 0.0f;
    }
}
