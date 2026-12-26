#include "common.h"
#include "names/game.h"

extern void text_get(s32);

/* Looks up the text for an id from 0x29 to 0x36 with text_get, using -1 for any other id. The
   result is left in the return register; callers copy it as the loading screen's name string. */
void loading_screen_map_name_get(s32 map_id)
{
    switch (map_id) {
    case 0x29: text_get(0x2EB5); return;
    case 0x2A: text_get(0x2EB6); return;
    case 0x2C: text_get(0x2EB7); return;
    case 0x2D: text_get(0x2EB8); return;
    case 0x2E: text_get(0x2EB9); return;
    case 0x2F: text_get(0x2EBA); return;
    case 0x30: text_get(0x2EBB); return;
    case 0x32: text_get(0x2EBC); return;
    case 0x33: text_get(0x2EBD); return;
    case 0x35: text_get(0x2EBE); return;
    case 0x36: text_get(0x2EBF); return;
    }
    text_get(-1);
}
