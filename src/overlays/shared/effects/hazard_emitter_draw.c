/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x588];
    s32 draw_mode;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *pvars;
};

s32 hazard_emitter_draw_flashes();
s32 hazard_emitter_draw_spheres();

/* Draw callback of the hazard emitter: calls one of two drawing routines depending on
   pvars+0x588. */
void hazard_emitter_draw(Type1 *moby) {
    if (moby->pvars->draw_mode != 0) {
        hazard_emitter_draw_flashes();
        return;
    }
    hazard_emitter_draw_spheres();
}
