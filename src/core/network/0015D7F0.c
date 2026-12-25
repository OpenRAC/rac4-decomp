#include "common.h"

/* Declared without a size so the compiler addresses them with lui/lw, not $gp (-G8). */
extern void (*D_002120CC[])(void);
extern void (*D_00212090[])(void);
#define D_002120CC (D_002120CC[0])
#define D_00212090 (D_00212090[0])

/* Reply callback for a network request: calls the handler at D_002120CC if one is installed,
   with the reply arguments passed through unchanged. */
void func_0015D7F0(void) {
    if (D_002120CC) {
        D_002120CC();
    }
}
