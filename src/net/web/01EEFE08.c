/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    s32 f14;
};

extern s32 D_0016E688_[];
#define D_0016E688 (D_0016E688_[0])

/* Sets the default values of a small layout record: 245 by 150 position values, sizes 20 and 25,
   a zero first word and a pointer to a fixed table. */
void func_01EEFE08(Type1 *layout) {
    layout->f14 = &D_0016E688;
    layout->fC = 150.0f;
    layout->f4 = 245.0f;
    layout->f8 = 20.0f;
    layout->f10 = 25.0f;
    layout->f0 = 0;
}
