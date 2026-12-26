#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;
struct Moby {
    char _p0[0xAC];
    s32 vars;
};

s32 func_005589E0(void *, s32, void *);
extern s32 ribbon_burst_style[];
extern s32 draw_camera[];
#define D_003CFC88 (D_003B1ED0[0])
#define D_221288 (D_00222B28[0])

/* Draws the ribbon held at +0x50 of the moby data. */
void ribbon_burst_draw(Moby *moby) {
    func_005589E0(&thrown_bomb_shadow_scale_short, moby->vars + 0x50, &D_003CFC88);
}
