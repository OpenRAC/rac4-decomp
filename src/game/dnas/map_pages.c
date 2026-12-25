/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern u32 dnas_heap_limit;
extern u32 dnas_heap_break;
extern s32 dnas_page_shift;
extern s32 dnas_page_adjustment;
extern s32 dnas_first_page_bias;
extern s32 dnas_last_page_index;
extern u32 dnas_page_slots;
/* Moves the heap break up by a pages and updates the last page index. Returns the old break, or
   0 when the heap limit or the directory capacity would be exceeded. */
u32 map_pages(s32 page_count) {
    u32 old_break = dnas_heap_break;
    u32 new_break = old_break + (page_count << dnas_page_shift);
    u32 end_index;
    if (dnas_heap_limit < new_break) return 0;
    dnas_heap_break = new_break;
    end_index = ((new_break + dnas_page_adjustment) >> dnas_page_shift) - dnas_first_page_bias;
    dnas_last_page_index = end_index - 1;
    return end_index < dnas_page_slots ? old_break : 0;
}
