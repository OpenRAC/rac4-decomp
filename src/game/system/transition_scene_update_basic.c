/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void func_00436C40(void);
extern void func_00436C48(void);
extern void moby_recenter_bounds(u32);
extern s32 transition_scene_advance(void);
extern u32 moby_array;
extern u32 moby_list_start;
extern u8 transition_scene_finished_flags[];

/* Level change update: animates the objects, advances the scene and returns whether it has
   finished. */
s32 transition_scene_update_basic(void)
{
    u32 moby_address;
    s32 result;
    s32 finished;

    for (moby_address = moby_array; moby_address < moby_list_start; moby_address += 0x100) {
        moby_recenter_bounds(moby_address);
    }
    result = transition_scene_advance();
    transition_scene_finished_flags[0] = result;
    finished = (u8)result != 0;
    func_00436C40();
    func_00436C48();
    return finished;
}
