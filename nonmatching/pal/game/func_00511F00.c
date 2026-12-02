/* Not matching yet. SIZE ours 132 / disc 128.
 * Reproduce with
 * python tools/check_func.py --version pal func_00511F00 nonmatching/pal/game/func_00511F00.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad00[0x90];
    u32 playerId;
    u8 pad94[0x28];
    s16 classId;
} Object;

extern u8 *D_003367B8[10];

void func_00511F00(Object *object, u8 **owner)
{
    s32 index = 0;
    u8 **slot = D_003367B8;
    u8 *player = D_003367B8[0];

    for (;;) {
        if (player) {
            player = *slot;
            if (player && *(Object **)(player + 0x22F0) == object) {
                *owner = player;
                object->playerId = *(u32 *)player;
                return;
            }
            if (object->classId == 0x1094) {
                player = *slot++;
                if (player && *(Object **)(player + 0x22F4) == object) {
                    *owner = player;
                    object->playerId = *(u32 *)player;
                    return;
                }
            } else {
                slot++;
            }
        } else {
            slot++;
        }

        if (++index >= 10)
            break;
        player = *slot;
    }
    *owner = NULL;
}
