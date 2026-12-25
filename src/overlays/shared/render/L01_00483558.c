#include "common.h"
#include "names/levels.h"

// Calls `beam_draw_flickering` with the moby and the first 16 bytes of its pvar.

typedef int u128 __attribute__((mode(TI)));

typedef struct Type1 {
    char _p0[0xAC];
    u128 *vars;
} Type1;

extern void beam_draw_flickering(Type1 *arg0, u128 arg1);

/* Calls the beam drawing routine with the moby and the first 16 bytes of its pvars. */
void func_L01_00483558(Type1 *moby) {
    beam_draw_flickering(moby, *moby->vars);
}
