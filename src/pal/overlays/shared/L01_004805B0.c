#include "common.h"
#include "pal/l01_callback_head.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern s32 D_0039D230[];
extern s32 tracked_moby_slot_lacks_20ab(s32);
extern void func_L01_00441A08(void *);
extern void tracked_mobys_update(void);
extern void callback_list_append_pal(void *, void (*)(), s32);

void func_L01_004805B0(s32 context)
{
    s32 index = 0;
    s32 *slot = D_0039D230;

    do {
        if (tracked_moby_slot_lacks_20ab(index) == 0)
            func_L01_00441A08((void *)*slot);
        index++;
        slot++;
    } while (index < 0x19);

    callback_list_append_pal(&draw_callbacks, tracked_mobys_update, context);
}
