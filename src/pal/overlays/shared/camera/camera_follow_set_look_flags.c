#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x10];
    u32 axes;
} Input;

typedef struct {
    u8 pad00[0x70];
    u8 *data;
    u8 pad74[0x12];
    s16 disabled;
} Object;

typedef struct {
    u8 pad00[0x50];
    Object *object;
    u8 pad54[0x41C];
} Player;

extern Player mp_players_pal[];

/* Sets bits in the look flags of a player's camera of kind 0; -1 sets bits 0 and 1. */
void camera_follow_set_look_flags(s32 player, s32 axes)
{
    Object *object = ((Player *)((u8 *)mp_players_pal + player * sizeof(Player)))->object;
    if (!object->disabled) {
        Input *input = (Input *)(object->data + 0x1E0);
        if (axes == -1) {
            input->axes |= 3;
        } else {
            input->axes |= axes;
        }
    }
}
