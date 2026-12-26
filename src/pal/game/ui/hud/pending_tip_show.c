#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
int pending_tip_id = 0;
typedef struct MusicState {
    char p[7];
    unsigned char f7;
} MusicState;
extern MusicState music_state[];
extern int game_state;
extern void pending_tip_play_movie(void);
extern void func_004F6498(void);
/* Apply the pending panel choice and clear its request. */
void pending_tip_show(void)
{
    if (pending_tip_id) {
        music_state[0].f7 = 0;
        if (pending_tip_id < 25)
            pending_tip_play_movie();
        else
            func_004F6498();
        music_state[0].f7 = 1;
        game_state = 6;
        pending_tip_id = 0;
    }
}
