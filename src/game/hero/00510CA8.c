#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { u8 pad3[3]; u8 unk3; } Guber;
typedef struct { u8 pad90[0x90]; s32 unk90; u8 pad94[0x28]; s16 class_id; } Moby;
void *moby_get_guber();
extern s32 is_online_game;

// Return 1 when the object is of type 0x171C or 0x23F7 (outside mode 1 of
// `is_online_game`). Otherwise, when its +0x90 word is set, return whether the low
// nibble of the `moby_get_guber` entry's +3 byte is zero (0 when there is no
// entry); 0 when it is not set.
s32 func_00510CA8(Moby *object) {
    s16 type;
    s32 result;
    Guber *entry;

    if ((is_online_game != 1) && ((type = object->class_id, (type == 0x171C)) || (type == 0x23F7))) {
        return 1;
    }
    result = 0;
    if (object->unk90 != 0) {
        entry = moby_get_guber();
        if (entry == NULL) {
            return 0;
        }
        result = (entry->unk3 & 0xF) == 0;
        return result;
    }
    return result;
}
