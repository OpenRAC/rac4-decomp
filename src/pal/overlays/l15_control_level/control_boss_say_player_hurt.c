/* cflags: -O2 -G8 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"
extern int game_frame_count;
extern short message_queue_count[];
extern int rand_pick_no_repeat(int *, int, int, int, int, int, int, int);
extern void message_request_pal(int, int, int, int, float, float, float, float);
void control_boss_say_player_hurt(int a1)
{
    int *p = *(int **)(a1 + 172);
    if (game_frame_count - 3000 >= p[138] && game_frame_count - 750 >= p[135] && !message_queue_count[0]) {
        p[134] = rand_pick_no_repeat(p + 139, 6, 11008, 11013, 11051, 11053, 11070, 11074);
        if (p[134] >= 0) {
            p[138] = game_frame_count;
            p[135] = game_frame_count;
            message_request_pal(*(short *)(p + 134), -1, 2, 0, 0.75f, 1.0f, 0.0f, 64.0f);
        }
    }
}
