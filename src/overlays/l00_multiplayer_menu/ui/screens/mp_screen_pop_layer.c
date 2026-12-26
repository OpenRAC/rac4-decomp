#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_0069DF18(s32);
extern s32 mp_screen_stack_layer_ids[];
s32 D_00220D6C = 0;

/* Steps the counter at D_00220D6C down by one and calls func_0069DF18 with the entry it now points at in `mp_screen_stack_layer_ids`. */
void mp_screen_pop_layer(void)
{
    s32 n;

    n = D_00220D6C - 1;
    D_00220D6C = n;
    func_0069DF18(mp_screen_stack_layer_ids[n]);
}
