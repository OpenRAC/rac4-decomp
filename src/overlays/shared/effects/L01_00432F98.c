/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xAC];
    s32 vars;
};

s32 func_L00_005BBB48(void *, s32, s32, s32);
extern s32 D_00222B28_[];
#define D_00222B28 (D_00222B28_[0])

/* Sets the position of the second end (point 1) of the ribbon held in the moby data. */
void func_L01_00432F98(Type1 *moby, s32 position) {
    func_L00_005BBB48(&draw_camera, moby->vars + 0x40, 1, position);
}
