#include "common.h"
#include "names/game_data.h"

typedef struct {
    s16 id;
    u8 pad2[0x12];
    s32 unk14;
    s32 timer;
} Slot;
extern Slot map_marks[64];

/* Marks all 64 map marks as unused. */
void func_004A9C98(void)
{
    Slot *slot = map_marks;

    do {
        slot->id = -1;
        slot->unk14 = 0;
        slot++;
    } while ((s32)slot < (s32)(map_marks + 64));
}
