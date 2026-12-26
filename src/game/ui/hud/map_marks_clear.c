#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s16 id;
    u8 pad2[0x12];
    s32 unk14;
    s32 timer;
} MapMark;
extern MapMark map_marks[64];

/* Marks all 64 map marks as unused. */
void map_marks_clear(void)
{
    MapMark *slot = map_marks;

    do {
        slot->id = -1;
        slot->unk14 = 0;
        slot++;
    } while ((s32)slot < (s32)(map_marks + 64));
}
