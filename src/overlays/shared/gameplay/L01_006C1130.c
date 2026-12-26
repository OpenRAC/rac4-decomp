#include "common.h"
#include "names/level_01.h"
extern char level_challenge_completion_rewards[];
/* Returns the word of the 20-entry table at `level_challenge_completion_rewards` for the index modulo 20. */
s32 func_L01_006C1130(s32 level) {
    return (*(s32 *)((u8 *)(((s32)level_challenge_completion_rewards + ((level % 20) * 4))) + 0));
}
