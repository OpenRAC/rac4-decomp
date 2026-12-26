/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_15.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x6C];
    s32 moby_index;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *pvars;
};

s32 func_L00_005E6560(s32);
extern s32 moby_array_view[];
#define D_00222694 (D_00222694_[0])

/* Returns 1 when func_L00_005E6560 gives a nonzero result for the moby whose index is at
   pvars+0x6C. */
s32 func_L15_004A0DF8(Type1 *moby) {
    return func_L00_005E6560(moby_array + (moby->pvars->moby_index << 8)) != 0;
}
