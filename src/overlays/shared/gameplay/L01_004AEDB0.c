#include "common.h"

typedef struct Inner {
    char pad0[0xA8];
    s32 count;
} Inner;

typedef struct Outer {
    char pad0[0xAC];
    Inner *vars;
} Outer;

extern Outer *func_L01_004AED78(void);

/* Adds one to the count of the objective controller moby, if there is one. */
void func_L01_004AEDB0(void) {
    Outer *controller;
    Inner *vars;

    controller = func_L01_004AED78();
    if (controller != NULL) {
        vars = controller->vars;
        vars->count = vars->count + 1;
    }
}
