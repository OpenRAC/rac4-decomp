/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"

typedef struct {
    s32 f0[8];
    s32 f20[10];
    s32 f48;
} Type1;

extern Type1 D_00235CD8[64];

void func_00446880(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, const s32 *fields, s32 scale, u32 index) STACK_ARGS;

/* Fills entry index of a table of 64: eight words, ten more from an array, and a time of 45 frames a step (1 frame when b and c are 0). */
void func_00446880(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, const s32 *fields, s32 scale, u32 index) {
    s32 i;

    if (index < 64) {
        D_00235CD8[index].f0[0] = a;
        D_00235CD8[index].f0[1] = b;
        D_00235CD8[index].f0[2] = c;
        D_00235CD8[index].f0[3] = d;
        D_00235CD8[index].f0[4] = e;
        D_00235CD8[index].f0[5] = f;
        D_00235CD8[index].f0[6] = g;
        D_00235CD8[index].f0[7] = h;
        for (i = 0; i < 10; i++) {
            D_00235CD8[index].f20[i] = fields[i];
        }
        D_00235CD8[index].f48 = scale * 45 + 240;
        if (b == 0 && c == 0) {
            D_00235CD8[index].f48 = scale * 45 + 1;
        }
    }
}
