#include "common.h"
#include "names/game_data.h"
typedef struct {
    int f0, flags;
    char pad[0x1398];
    int id;
    unsigned char changed, active;
} State;
extern State D_00321B98[];
extern int is_online_game, D_0021EDD8;
extern void func_00497980(int);
/* In split screen, switches the skin screen to the given player when no swap is in progress, or
   plays the refusal sound when that player is already chosen. */
void func_004DB150(int player)
{
    State *p = D_00321B98;
    if (!is_online_game && D_0021EDD8 == 1 && p->active) {
        if (p->id != player) {
            p->id = player;
            p->flags |= 3;
            p->changed = 1;
            p->active = 0;
            func_00497980(8);
        } else
            func_00497980(4);
    }
}
