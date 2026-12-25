#include "common.h"
#include "names/pal/game_data.h"
typedef struct {
    u8 prefix[0x2314];
    s32 mode, item;
    u8 gap[0x33C];
    u8 enabled;
    u8 gap2[7];
    u8 blocked;
} Player;
typedef struct {
    u8 prefix[0x30];
    s16 value;
} Descriptor;
extern Descriptor *func_0054A290(s32, s32);
extern s32 func_005136E8(Player *);
extern s32 is_online_game;

/* Returns the animation number for the hero's current weapon: from its item record when
   use_descriptor applies, 0x65 at low health, else one chosen by item; 0 when none fits. */
s32 func_00513728(Player *hero, s32 use_descriptor)
{
    s32 item;
    if (use_descriptor && hero->enabled && !hero->blocked) {
        item = hero->mode == 2 ? hero->item : -1;
        if (item == -1)
            return 0;
        return func_0054A290(item, 0)->value;
    }
    if (func_005136E8(hero) && is_online_game != 1)
        return 0x65;
    item = hero->item;
    if (item == 5)
        return 0x42;
    if (item == 2)
        return 0x40;
    if (item == 4 || item == 10)
        return 0x44;
    if (item == 6 || item == 7 || item == 3 || item == 8 || item == 9 || item == 13)
        return 0x4E;
    return 0;
}
