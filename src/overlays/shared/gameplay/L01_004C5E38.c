#include "common.h"

// On event 1, clear pvar+0xF0 and call func_004C6030(moby, 5).

typedef struct Type2 {
    char _p0[0xF0];
    s32 dormant;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *vars;
} Type1;

extern void func_004C6030(Type1 *arg0, s32 arg1);

/* On message 1, clears the moby's dormant word and puts it in state 5. */
void func_L01_004C5E38(Type1 *moby, s32 message) {
    Type2 *vars = moby->vars;

    if (message == 1) {
        vars->dormant = 0;
        func_004C6030(moby, 5);
    }
}
