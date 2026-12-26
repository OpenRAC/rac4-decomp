#include "common.h"
#include "names/levels.h"
void func_L01_005D73D0(s32, s32);            /* extern */

/* Calls func_L01_005D73D0 with the value returned by the hero's method at +0x4C of its +0x14
   table, and 0x10. */
void interact_prompt_object_use(s32 moby, s32 hero_index, void *hero) {
    func_L01_005D73D0((*(s32 (**)(void *))((u8 *)((*(void **)((u8 *)(hero) + 0x14))) + 0x4C))(hero), 0x10);
}
