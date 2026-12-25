/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x60];
    s32 color;
};
struct Type1 {
    char _p0[0x2B0];
    Type2 *moby;
};

s32 func_006F5670(s32);
s32 func_L00_005F4648(void *, s32);
extern s32 D_0021E6B4_[];
#define D_0021E6B4 (D_0021E6B4_[0])

/* Sets the color value of a vehicle's moby from the color table entry `index`. In multiplayer it
   also passes the moby and index to func_L00_005F4648. */
void func_L00_006F3E60(Type1 *vehicle, s32 color_index) {
    vehicle->moby->color = func_006F5670(color_index);
    if (is_multiplayer == 1) {
        func_L00_005F4648(vehicle->moby, color_index);
    }
}
