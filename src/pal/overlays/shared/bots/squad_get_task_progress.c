#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 squad_get(void);

/* Returns how much of the timer is left used up: 1 - count/total of the squad member working on
   the object, 1 for a dead or flagged object, 0 when nobody is on it. */
f32 squad_get_task_progress(void *object)
{
    s32 squad;
    void **members;
    void *member;
    u8 *vars;
    void *order;
    s32 i;
    u8 state;

    squad = squad_get();
    if (object != NULL) {
        if ((*(u8 *)((u8 *)object + 0xBE) & 4) ||
            ((state = *(u8 *)((u8 *)object + 0x20)) == 0xFE) ||
            ((members = (void **)((u8 *)squad + 0x1D0)), state == 0xFD)) {
            return 1.0f;
        }
        goto search;

matched:
        return 1.0f - (f32)*(s16 *)(vars + 0x6AE) / (f32)*(s16 *)(vars + 0x6B0);

search:
        i = 0;
        do {
            member = *members;
            if (member != NULL) {
                vars = *(u8 **)((u8 *)member + 0xAC);
                order = *(void **)(vars + 0x6BC);
                if (order != NULL && *(s32 *)order == 2) {
                    if (*(void **)((u8 *)order + 4) == object) {
                            goto matched;
                    }
                }
            }
            i++;
            members++;
        } while (i < 4);
    }
    return 0.0f;
}
