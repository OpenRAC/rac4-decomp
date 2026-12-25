/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern s32 D_221454;
extern s32 D_221458;
extern s32 D_22145C;
extern s32 D_221464;
extern s32 D_221468;
extern s32 D_22146C;

s32 D_221460 = 0;

/* Empties the pool of joint matrix blocks. */
void joint_pool_reset(void) {
    D_221458 = D_221454;
    D_22145C = 0x3094;
    D_22146C = 0x7FFFFFFF;
    D_221464 = 0;
    D_221468 = 0;
    D_221460 = 0;
}
