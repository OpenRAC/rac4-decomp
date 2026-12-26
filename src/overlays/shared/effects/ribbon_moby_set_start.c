/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;
struct Moby {
    char _p0[0xAC];
    s32 vars;
};

s32 func_L00_005BBB48(void *, s32, s32, s32);
extern s32 draw_camera_view[];
#define D_00222B28 (D_00222B28_[0])

/* Sets the position of the first end (point 0) of the ribbon held in the moby data. */
void ribbon_moby_set_start(Moby *moby, s32 position) {
    func_L00_005BBB48(&draw_camera, moby->vars + 0x40, 0, position);
}
