#include "pal/object_data.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 pad[3];
    s32 fC;
    u8 rest[0x30];
} MineLinkDrawRecord;

s32 mine_link_first_colors[2] = { (s32)0x80805040, 0x40007EFF };
s32 mine_link_second_colors[2] = { 0x40803020, 0x20000080 };

extern void mine_effects_init(MineLinkDrawRecord *entry, const s32 *first, const s32 *second);

/* Initialize the two draw records in the object's data block. */
void func_00416F60__pal(PalObject *object)
{
    mine_effects_init((MineLinkDrawRecord *)((u8 *)object->data + 0x170),
                  mine_link_first_colors, mine_link_second_colors);
}
