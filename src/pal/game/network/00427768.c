#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

extern void moby_joint_world_position_pal(u8 *obj, s32 flag, void *out);

/* Fills an outgoing message with a sequence word from the hero's two counters and, for message
   type 8, the moby's joint position and the vector at pvars +0x30. */
void func_00427768(u8 *moby, u8 *message)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *hero = *(u8 **)(vars + 0x54);
    vu0_q position;
    s32 counter;
    s32 sequence;

    if (hero == NULL || hero[0x266D] == 0) {
        return;
    }
    sequence = hero[0x31CE];
    counter = hero[0x31CD];
    if (sequence == 3) {
        counter += 2;
    } else {
        counter++;
    }
    counter %= 256;
    sequence = (sequence + 1) % 4;
    *(s32 *)(message + 0xC) = (counter << 8) | sequence;
    if (message[3] != 8) {
        return;
    }
    moby_joint_world_position_pal(moby, 0, &position);
    vec_unpack((f32 *)(message + 0x1C), *(vu0_q *)(vars + 0x30));
    vec_unpack((f32 *)(message + 0x10), position);
}
