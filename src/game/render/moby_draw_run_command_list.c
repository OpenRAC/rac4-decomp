#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

/* Clears the state, copies a 0x800-byte block to the scratchpad, then passes two words to the next stage. */
extern void flush_cache(s32);
extern void mem_copy_quadword_pairs(s32 *, s32 *, s32);
extern void moby_draw_process_command_list(s32, s32);
extern u8 angle_cos_sin_table[];
extern s32 D_221310;
extern s32 packet_buffer_moby_end;

/* Waits for DMA, copies 0x800 bytes from `angle_cos_sin_table` to the end of scratchpad and runs the
   command list processor on two globals. */
void moby_draw_run_command_list(void) {
    flush_cache(0);
    mem_copy_quadword_pairs((s32 *)0x70003800, (s32 *)angle_cos_sin_table, 0x800);
    moby_draw_process_command_list(D_221310, packet_buffer_moby_end);
}
