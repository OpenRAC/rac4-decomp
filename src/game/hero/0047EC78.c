#include "common.h"
#include "names/game.h"

extern void *local_hero_get(s32);
typedef struct {
    u8 pad[0x5F0];
    u8 f5F0[10];
} Type1;
extern Type1 D_354630[];

// Returns byte f5F0[idx] of D_354630 for idx = the word at 0x2F14 of `local_hero_get`'s object, or 0 when null or idx >= 10.
u8 func_0047EC78(s32 player) {
    u8 value;
    void *hero;
    u32 index;

    value = 0;
    hero = local_hero_get(player);
    if (hero == 0) {
        return 0;
    }
    index = *(u32 *)((u8 *)hero + 0x2F14);
    if (index < 0xA) {
        value = D_354630[0].f5F0[index];
    }
    return value;
}
