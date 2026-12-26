/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern char D_00222290[];
extern void func_L00_005E8490(s32 a0, s32 a1, s32 a2, s32 a3, u128 v);

/* Forward the four arguments plus the 16-byte snapshot of the global record. */
void moby_damage_queue_hit_default_direction(s32 a0, s32 a1, s32 a2, s32 a3)
{
    u128 record = *(u128 *)D_00222290;

    func_L00_005E8490(a0, a1, a2, a3, record);
}
