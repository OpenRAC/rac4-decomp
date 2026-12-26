#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

/* Partial object layout used by the object data accessors. */
typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x34 - 0x20];
    u16 flags;
    u8 pad36[0xAC - 0x36];
    u32 *data;
} PalObject;

s32 moby_pvar_header_word0c(PalObject *object);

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
void mine_link_effects_init(PalObject *object)
{
    mine_effects_init((MineLinkDrawRecord *)((u8 *)object->data + 0x170),
                  mine_link_first_colors, mine_link_second_colors);
}
