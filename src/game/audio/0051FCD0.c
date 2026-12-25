/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

typedef struct HeroSoundOwner HeroSoundOwner;
struct HeroSoundOwner {
    char _p0[0x2EF0];
    s32 moby;
};

s32 sound_stop_by_index(s32, s32);

/* Stops the sound with the given index playing on the hero's moby, probably. */
void func_0051FCD0(HeroSoundOwner *hero, s32 sound) {
    sound_stop_by_index(sound, hero->moby);
}
