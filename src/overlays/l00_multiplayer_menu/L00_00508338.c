/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004CC538 (src/levels/39_multiplayer_menu/L39_004CC440.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

extern void func_L00_00508338(void *);

typedef struct { void *f0; void *f4; } S_004CC538;
extern void func_L00_004FAD28(void *);

void func_L00_00508338(void *arg0) {
    S_004CC538 *p = arg0;
    if (p != 0) {
        if (p->f4 != 0) {
            func_L00_004FAD28(p->f4);
        }
        func_L00_004FAD28(p);
    }
}
