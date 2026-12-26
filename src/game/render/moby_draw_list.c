#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

extern u8 moby_vu0_program_chain[];
extern s32 D_00221408;
extern void vif0_send_chain_once(u8 *);
extern void gs_add_register_write(s32, u64, s32);
extern void flush_cache(s32);
extern void moby_restore_scratch_table(void);
extern s32 moby_draw_build_packets(s32, s32, s32, s32);
extern void moby_save_scratch_table(void);

/* Draws one moby or list of mobys: sets the GS state, restores the scratch table, builds the
   packets and saves the table again. */
void moby_draw_list(s32 mobys, s32 count, s32 flags)
{
    vif0_send_chain_once(moby_vu0_program_chain);
    gs_add_register_write(0x47, 0x5360B, 0);
    flush_cache(0);
    moby_restore_scratch_table();
    D_00221408 = moby_draw_build_packets(mobys, D_00221408, count, flags);
    moby_save_scratch_table();
    D_00221408 -= 0x10;
}
