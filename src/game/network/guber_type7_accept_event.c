/* Reference: OpenRAC/rac3-decomp@cd0e7c20fd8a93116566ba2e024fa2f3536bd30c
 * src/levels/shared/L39_0066C748.c func_L39_0066D888.
 * Independently reconstructed from RAC4 PAL retail. */
#include "common.h"
#include "names/game.h"

typedef struct {
    u8 prefix[0x44];
    union {
        u8 byte;
        s32 word;
    } team;
    u8 gap[8];
    u8 sequence;
} Guber;
extern s32 net_state_contains_id(s32);
/* Returns whether a control event should be taken: it comes from a different, valid deciding
   client (which is then stored), or from the same one with a newer sequence number, allowing for
   wrap-around. */
s32 guber_type7_accept_event(Guber *guber, u8 sequence, u8 decider)
{
    s32 changed = 0;
    s32 same = 1;
    if (decider != guber->team.byte) {
        same = 0;
        if (net_state_contains_id(decider) != 0) {
            guber->team.word = decider;
            changed = 1;
        }
    }
    if (same) {
        if (guber->sequence < sequence)
            changed = 1;
        else if (guber->sequence >= 193 && sequence <= 63)
            changed = 1;
    }
    return changed;
}
