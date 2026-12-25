#include "common.h"

/* Declared without a size so the compiler addresses them with lui/lw, not $gp (-G8). */
extern void (*D_00211F80[])(void);
extern void (*D_00212090[])(void);
#define D_00211F80 (D_00211F80[0])
#define D_00212090 (D_00212090[0])

/* Reply callback for a network request: calls the handler at D_00211F80 if one is installed,
   with the reply arguments passed through unchanged. */
void func_0015D650(void) {
    if (D_00211F80) {
        D_00211F80();
    }
}
