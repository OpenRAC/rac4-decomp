#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int s128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x8];
    s32 linked_index;
    u8 pad1[0x40 - 0xC];
    s128 rotation;
} TalkingCharacterVars;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad1[0x30 - 0x21];
    u8 update_distance;
    u8 pad2[0x74 - 0x31];
    u16 part_mask;
    u8 pad3[0xAC - 0x76];
    TalkingCharacterVars *pvars;
    u8 pad4[0xF0 - 0xB0];
    s128 rotation;
} MobyView;

extern MobyView *moby_array;

s32 talking_character_played_lines = 0;

void moby_set_state_level(u8 *object, s32 new_state, s32 param);

/* In state 0, copies the moby's rotation to pvar 0x40 and to the linked moby, sets state 1 and
   returns 1; otherwise returns 0. */
int talking_character_init(MobyView *moby) {
    TalkingCharacterVars *pvars;
    if (moby->state != 0) {
        return 0;
    }
    pvars = moby->pvars;
    *(s128 *)((u8 *)pvars + 0x40) = moby->rotation;
    moby_array[pvars->linked_index].rotation = moby->rotation;
    talking_character_played_lines = 0;
    *(u8 *)((u8 *)moby + 0x30) = 0xFF;
    *(u16 *)((u8 *)moby + 0x74) |= 2;
    moby_set_state_level((u8 *)moby, 1, 0);
    return 1;
}
