#include "common.h"
#include "names/game.h"

extern void *mission_rewards_find(s32, s32);
// Copies a 24-byte unaligned record from the pointer `mission_rewards_find` returns into arg0.
typedef struct {
    u64 a;
    u64 b;
    u64 c;
} __attribute__((packed)) Rec24;

/* Looks up a 24-byte record with `mission_rewards_find`, using the first two words of the argument as
   keys, and copies it over the argument. */
void mission_rewards_copy(void *record) {
    Rec24 *arg0 = record;
    Rec24 *src;
    src = mission_rewards_find(*(s32 *)arg0, *(s32 *)((u8 *)arg0 + 4));
    *arg0 = *src;
}
