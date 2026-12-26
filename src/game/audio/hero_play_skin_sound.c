#include "common.h"
#include "names/game.h"

typedef struct Moby {
    char _p0[0xBC];
    s16 fBC;
} Moby;

typedef struct Hero {
    char _p0[0x2EF0];
    Moby *moby;
} Hero;

extern s32 sound_play_moby(s32 arg0, s32 arg1, void *arg2);

/* Picks a sound index from the class of the hero's moby, with 0x13 as the default, and plays it
   on that moby. */
void hero_play_skin_sound(Hero *hero)
{
    s32 sound_index;

    switch (hero->moby->fBC) {
    case 0x251D: case 0x2581: sound_index = 0x26; break;
    case 0x251E: case 0x2582: sound_index = 0x27; break;
    case 0x251F: case 0x2583: sound_index = 0x28; break;
    case 0x2520: case 0x2584: sound_index = 0x29; break;
    case 0x2521: case 0x2585: sound_index = 0x2A; break;
    case 0x2522: case 0x2586: sound_index = 0x2B; break;
    case 0x2523: case 0x2587: sound_index = 0x2C; break;
    case 0x2524: case 0x2588: sound_index = 0x2D; break;
    case 0x2525: case 0x2589: sound_index = 0x2E; break;
    case 0x2526: case 0x258A: sound_index = 0x2F; break;
    case 0x2527: case 0x258B: sound_index = 0x30; break;
    case 0x2528: case 0x258C: sound_index = 0x31; break;
    case 0x2529: case 0x258D: sound_index = 0x32; break;
    case 0x252A: case 0x258E: sound_index = 0x33; break;
    case 0x252B: case 0x258F: sound_index = 0x34; break;
    case 0x252C: case 0x2590: sound_index = 0x35; break;
    case 0x252D: case 0x2591: sound_index = 0x36; break;
    case 0x252E: case 0x2592: sound_index = 0x37; break;
    case 0x252F: case 0x2593: sound_index = 0x38; break;
    case 0x23F7: case 0x251C: case 0x2580: sound_index = 0x13; break;
    default: sound_index = 0x13; break;
    }
    sound_play_moby(sound_index, 0, hero->moby);
}
