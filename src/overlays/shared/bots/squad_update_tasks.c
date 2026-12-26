#include "common.h"
#include "names/levels.h"

void squad_assign_tasks(u8 *owner, u8 *node, s32 v);

/* Assigns members to the squad's own tasks and to the tasks of each of its waves. */
void squad_update_tasks(u8 *squad) {
    u8 *wave;

    if (squad == 0) {
        return;
    }
    squad_assign_tasks(squad, 0, *(s32 *)(squad + 0x3EC));
    wave = *(u8 **)(squad + 0x3F0);
    while (wave != 0) {
        squad_assign_tasks(squad, wave, *(s32 *)(wave + 0x1A8));
        wave = *(u8 **)(wave + 0x1AC);
    }
}
