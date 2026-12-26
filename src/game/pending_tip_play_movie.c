#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void tip_movie_request(s32);
extern void movie_play_sequence(s32, s32, s32, s32, s32, s32);
extern void movie_restore_game_state(void);
extern s32 joint_pool_entry_count;
extern s32 movie_buffer_end_address[];

s32 pending_tip_id = 0;

/* Plays the cinematic numbered `pending_tip_id` (`tip_movie_request`), clears `joint_pool_entry_count`, then calls
 * `movie_play_sequence` with the 0x2C0000-byte block that ends at `movie_buffer_end_address`, and `movie_restore_game_state`. */
void pending_tip_play_movie(void) {
    tip_movie_request(pending_tip_id);
    joint_pool_entry_count = 0;
    movie_play_sequence(0, 0, 0, 0, movie_buffer_end_address[0] - 0x2C0000, 0x2C0000);
    movie_restore_game_state();
}
