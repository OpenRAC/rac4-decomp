/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004CC480). */
typedef struct { s32 n; void **p; } Type2;
void func_L00_00508280(Type2 *a0, void (*fn)(void *)) {
    s32 i;
    if (a0 != 0) {
        for (i = 0; i < a0->n; i++) {
            if (a0->p[i] != 0) {
                fn(a0->p[i]);
            }
        }
        func_L00_00508240((void *)a0);
    }
}
