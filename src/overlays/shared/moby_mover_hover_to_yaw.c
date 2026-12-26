#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern void func_L00_005F53C8(u8 *, u128, s32, f32, f32);

/* Calls func_L00_005F53C8 for the object at its own position with mode 1 and the given yaw. */
void moby_mover_hover_to_yaw(u8 *moby, f32 yaw) {
    func_L00_005F53C8(moby, *(u128 *)(moby + 0x10), 1, 0.0f, yaw);
}
