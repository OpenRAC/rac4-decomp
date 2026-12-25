#include "common.h"
#include "names/levels.h"

// Pushes the 16-byte value at +0xA0 into a 32-entry ring (+0x26F0):
// +0x2C78 is the write index, +0x2C7C the count (capped at 32).

typedef int u128 __attribute__((mode(TI)));

typedef struct HeroPositionHistory {
    char _p0[0xA0];
    u128 fA0;
    char _pB0[0x26F0 - 0xB0];
    u128 f26F0[32];
    char _p28F0[0x2C78 - 0x28F0];
    s32 f2C78;
    s32 f2C7C;
} HeroPositionHistory;

/* Appends the hero's position to the 32-entry ring of past positions and advances the write
   index and the count. */
void hero_position_history_push(HeroPositionHistory *hero) {
    s32 count;

    ((u128 *)((u8 *)hero + 0x26F0))[hero->f2C78] = hero->fA0;
    hero->f2C78 = (hero->f2C78 + 1) % 32;
    count = hero->f2C7C + 1;
    hero->f2C7C = (count < 33) ? count : 32;
}
