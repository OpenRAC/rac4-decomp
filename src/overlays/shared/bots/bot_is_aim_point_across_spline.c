#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
typedef u128 Quadword;
extern s32 func_005BCA78(u16);
extern Quadword turret_get_aim_position(const u8 *object);
extern s32 path_crossing_count_is_even(u128 *records, u128 vec_a, u128 vec_b);
extern u128 *level_splines_short[];

/* Look up the record at the linked object's 0x3DC index, then test it against the object with the two helpers. */
s32 bot_is_aim_point_across_spline(u8 *arg0)
{
    u8 *linked = *(u8 **)(arg0 + 0xAC);
    s32 idx = func_005BCA78(*(u16 *)(linked + 0x3DC));
    u128 *rec;
    u128 vec;
    Quadword ret;

    if (idx == -1) return 0;
    rec = level_splines_short[idx];
    if (rec == 0) return 0;
    vec = *(u128 *)(arg0 + 0x10);
    ret = turret_get_aim_position(arg0);
    return (path_crossing_count_is_even(rec, vec, ret) ^ 1) & 0xFF;
}
