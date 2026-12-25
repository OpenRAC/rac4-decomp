#include "common.h"

/* Declared without a size so the compiler addresses them with lui/lw, not $gp (-G8). */
extern void (*D_00212014[])(void);
extern void (*D_00212090[])(void);
#define D_00212014 (D_00212014[0])
#define D_00212090 (D_00212090[0])

/* Reply callback for a network request: calls the handler at D_00212014 if one is installed,
   with the reply arguments passed through unchanged. */
void func_0015D628(void) {
    if (D_00212014) {
        D_00212014();
    }
}
