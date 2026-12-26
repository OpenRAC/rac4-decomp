#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
extern int game_state;
extern int popup_queue_pop(char *, int *, int *), game_state_request(s32, s32, s32, s32, u8 *);
extern void popup_queue_clear(char *);
/* Takes the next popup off the queue and opens it, as overlay type 1 or 2 by its kind. Resets
   the queue if opening fails; returns 1 only when the open call returns 0. */
int popup_queue_show_next(char *queue)
{
    if (*(int *)(queue + 0x60)) {
        int id = 0, kind = 0, status = 0, mode;
        *(unsigned char *)(queue + 0x64) = 0;
        *(unsigned char *)(queue + 0x6C) = 1;
        popup_queue_pop(queue, &id, &kind);
        mode = (((u32)game_state - 1) <= 1) ? 2 : 1;
        *(int *)(queue + 0x68) = mode;
        if (kind == 0)
            status = game_state_request(1, mode, 0, id, 0);
        else if (kind == 1)
            status = game_state_request(2, mode, id, 0, 0);
        if (status < 0)
            popup_queue_clear(queue);
        return status == 0;
    }
    return 0;
}
