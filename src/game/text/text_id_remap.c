#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern s32 current_level;
typedef struct {
    s32 result, key;
} Pair;
extern Pair text_id_replacements[];
/* Maps a text id to its replacement: two ids depend on whether the level is 14 or 34, the others
   are looked up in a table. Returns the id itself when there is no entry. */
s32 text_id_remap(s32 key)
{
    s32 i = 0;
    Pair *p;
    if (key == 0x2726) {
        if (current_level == 14 || current_level == 34)
            return 0x246A;
        return 0x2133;
    }
    if (key == 0x2727) {
        if (current_level == 14 || current_level == 34)
            return 0x246D;
        return 0x2130;
    }
    for (; text_id_replacements[i].result != -1; i++)
        if (key == text_id_replacements[i].key)
            return text_id_replacements[i].result;
    return key;
}
