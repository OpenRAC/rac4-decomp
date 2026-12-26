/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "pal/global_00222894.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
extern u8 *moby_array_end;
s32 moby_pvar_list_add_unique(void *, s32);

s32 moby_group_add_moby(void *arg0, u8 *arg1)
{
    u8 *current = D_00222894;
    s32 result = 0, index = 0;
    while (current != moby_array_end) {
        if (current == arg1) {
            result = moby_pvar_list_add_unique(arg0, index);
            break;
        }
        index++;
        current += 0x100;
    }
    return result;
}
