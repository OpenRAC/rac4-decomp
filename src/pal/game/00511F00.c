#include "common.h"
#include "pal/player_slots.h"

typedef struct {
    u8 pad00[0x90];
    u32 playerId;
    u8 pad94[0x28];
    s16 classId;
} Object;

void func_00511F00(Object *object, u8 **owner)
{
    s32 index = 0;
    u8 *player = D_003367B8[0];

    do {
        if (player) {
            player = D_003367B8[index];
            if (player && *(Object **)(player + 0x22F0) == object) {
                *owner = player;
                object->playerId = *(u32 *)player;
                return;
            }
            if (object->classId == 0x1094) {
                player = D_003367B8[index];
                if (player && *(Object **)(player + 0x22F4) == object) {
                    *owner = player;
                    object->playerId = *(u32 *)player;
                    return;
                }
            }
        }
        /* The native loop preloads the next slot even on the last iteration. */
        player = D_003367B8[++index];
    } while (index < PAL_PLAYER_SLOT_COUNT);
    *owner = NULL;
}
