#include "common.h"
#include "names/levels.h"

typedef struct Type1 {
    u8 pad[0x62];
    s16 f62;
} Type1;
extern Type1 D_003B3F10[];
extern u8 D_003B3F90[];
extern u8 D_003B3FB0[];
extern s32 D_0023F674[];
extern void *D_0022FEA0[];

/* Select a table pointer depending on a limit compare. */
void scene_screen_set_source_by_frame_limit(void) {
    Type1 *a = D_003B3F10;
    s32 lim = D_0023F674[0];
    if (!(a->f62 < lim)) {
        D_0022FEA0[1] = a;
        D_0022FEA0[2] = D_003B3F90;
    } else {
        D_0022FEA0[1] = D_003B3FB0;
    }
}
