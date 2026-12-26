#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
int pending_tip_id = 0;
typedef struct MusicState {
    char p[7];
    unsigned char f7;
} MusicState;
extern MusicState music_state[];
extern int game_state;
extern void pending_tip_play_movie(void);
extern void func_004F5418(void);

/* Shows the pending popup, choosing the routine by whether its number is below 25, then clears
   it. */
void pending_tip_show(void)
{
    if (pending_tip_id) {
        music_state[0].f7 = 0;
        if (pending_tip_id < 25)
            pending_tip_play_movie();
        else
            func_004F5418();
        music_state[0].f7 = 1;
        game_state = 6;
        pending_tip_id = 0;
    }
}
