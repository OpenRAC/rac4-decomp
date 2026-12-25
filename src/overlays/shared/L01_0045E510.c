/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x30];
    f32 f30;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
};

extern s32 D_0021E824_[];
extern s32 D_0021E828_[];
extern f32 D_00222A50_[];
#define D_0021E824 (D_0021E824_[0])
#define D_0021E828 (D_0021E828_[0])
#define D_00222A50 (D_00222A50_[0])

/* Unless D_0021E824 is 0 and D_0021E828 is 1, sets `camera_blend_weights` to 1 minus the pvar float at +0x30
   clamped to 0 to 1. */
void func_L01_0045E510(Type1 *moby) {
    f32 value;

    if ((D_0021E824 != 0) || (D_0021E828 != 1)) {
        value = moby->fAC->f30;
        if (value > 1.0f) {
            value = 1.0f;
        } else if (value < 0.0f) {
            value = 0.0f;
        }
        camera_blend_weights = 1.0f - value;
    }
}
