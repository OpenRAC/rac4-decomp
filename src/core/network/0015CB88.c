#include "common.h"

/* Declared without a size so the compiler addresses them with lui/lw, not $gp (-G8). */
extern void (*D_00211F6C[])(void);
extern void (*D_00212090[])(void);
#define D_00211F6C (D_00211F6C[0])
#define D_00212090 (D_00212090[0])

/* Calls the function pointer at D_00211F6C if it is set. */
void func_0015CB88(void) {
    if (D_00211F6C) {
        D_00211F6C();
    }
}
