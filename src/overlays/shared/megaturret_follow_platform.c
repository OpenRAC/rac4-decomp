#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef int u128 __attribute__((mode(TI)));
extern void func_L00_005E7D68(u128 a, s32 b, s32 c, f32 d, f32 e);
extern void func_L00_005EC5D0(u8 *a, s32 b, u128 c, u8 *d, u8 *e, u8 *f);
extern s32 coll_hit_moby_short[];
extern s32 current_level;

/* Passes the object's vector to two helpers, then clears its word at 0x70 when the state is 7 and a flag is zero. */
void megaturret_follow_platform(u8 *a0) {
    u8 *obj = *(u8 **)(a0 + 0xAC);
    func_L00_005EC5D0(a0, *(s32 *)(obj + 0x70), *(u128 *)(a0 + 0x10), a0 + 0xF0, a0 + 0x10, a0 + 0xF0);
    if (current_level == 7) {
        func_L00_005E7D68(*(u128 *)(a0 + 0x10), 0, 0, 0.5f, 32.0f);
        if (coll_hit_moby_short[0] == 0) {
            *(s32 *)(obj + 0x70) = 0;
        }
    }
}
