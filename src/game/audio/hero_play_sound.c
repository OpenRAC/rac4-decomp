/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

typedef struct Hero Hero;
struct Hero {
    char _p0[0x2EF0];
    s32 moby;
};

s32 sound_play_moby(s32, s32, s32);

/* Plays one of the sounds of the hero moby's class on that moby with the given flags. */
s32 hero_play_sound(Hero *hero, s32 sound, s32 flags) {
    return sound_play_moby(sound, flags, hero->moby);
}
