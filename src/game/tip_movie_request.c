/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/frontbin/3A87D8.c (func_003A88B8). */
extern s32 func_004E2AF8(s32);
extern s32 movie_data_size;
extern u8 tip_seen_bits[];
extern s32 popup_queue[];
extern u8 language_setting[];
extern u8 disc_file_table[];
extern void popup_queue_mark_pending(s32 *);
extern void tip_movie_load(s32, s32, s32, s32, s32);
/* Marks an id in a bit set and a popup queue, looks up its entry in a data table and starts the
   request for it; a negative id only clears the request. */
void tip_movie_request(s32 id) {
    u32 *seen_bits;
    s32 table_index;
    s32 v;
    s32 d;
    s32 x;
    s32 arr;
    u8 *q;
    s32 f;
    if (id < 0) {
        movie_data_size = 0;
        return;
    }
    table_index = func_004E2AF8(id);
    seen_bits = (u32 *)(tip_seen_bits + (((u32)id >> 5) << 2));
    *seen_bits |= 1 << (id & 0x1F);
    popup_queue_mark_pending(popup_queue);
    q = disc_file_table;
    arr = (s32)q + 8;
    x = (table_index * 4 + 2) << 2;
    v = *(s32 *)(x + arr);
    d = language_setting[0];
    if (popup_queue[0]) d = 0;
    f = table_index == 0x18;
    tip_movie_load(v + *(s32 *)(q + 4), *(s32 *)(disc_file_table + x + 0xC), (table_index << 4) + arr, d, f);
}
