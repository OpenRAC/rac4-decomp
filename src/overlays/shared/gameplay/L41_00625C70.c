#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Type1;

extern Type1 D_0036E150[];

/* Starts a countdown in the indexed record when none is running: sets the remaining and total
   values and clears two other words. */
void func_L41_00625C70(s32 index, s32 duration) {
    if (D_0036E150[index].f0 <= 0) {
        D_0036E150[index].f0 = duration;
        D_0036E150[index].f4 = duration;
        D_0036E150[index].f8 = 0;
        D_0036E150[index].fC = 0;
    }
}
