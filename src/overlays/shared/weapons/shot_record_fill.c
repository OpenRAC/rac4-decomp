#include "common.h"

#include "vu0.h"
#include "names/levels.h"

extern void func_L00_005DE048(void *, s32, void *);

/* Steps the player's two shot counters and packs them into the word at +0xC of the record; for
   record type 8 it also copies the first joint position and a vector from the moby's variables
   into it. The record is probably a network shot message. */
void shot_record_fill(u8 *moby, u8 *record) {
    u8 *pvars;
    u8 *player;
    s32 shot_number;
    s32 shot_slot;
    vu0_q joint_position;

    pvars = *(u8 **)(moby + 0xAC);
    player = *(u8 **)(pvars + 0x54);
    if (player == 0 || player[0x266D] == 0) {
        return;
    }
    shot_number = player[0x31CD];
    shot_slot = player[0x31CE];
    if (shot_slot == 3) {
        shot_number += 2;
    } else {
        shot_number += 1;
    }
    shot_number %= 256;
    shot_slot = (shot_slot + 1) % 4;
    *(s32 *)(record + 0xC) = (shot_number << 8) | shot_slot;
    if (record[3] == 8) {
        func_L00_005DE048(moby, 0, &joint_position);
        vec_unpack((f32 *)(record + 0x1C), *(vu0_q *)(pvars + 0x30));
        vec_unpack((f32 *)(record + 0x10), joint_position);
    }
}
