#include "common.h"
#include "names/game.h"

extern const char *text_get(s32);

/* Looks up the text for an id from 0x29 to 0x36 with text_get, using -1 for any other id. The
   caller copies the text as the loading screen's name string. */
const char *loading_screen_map_name_get(s32 map_id)
{
    const char *name;

    switch (map_id) {
    case 0x29: name = text_get(0x2EB5); break;
    case 0x2A: name = text_get(0x2EB6); break;
    case 0x2C: name = text_get(0x2EB7); break;
    case 0x2D: name = text_get(0x2EB8); break;
    case 0x2E: name = text_get(0x2EB9); break;
    case 0x2F: name = text_get(0x2EBA); break;
    case 0x30: name = text_get(0x2EBB); break;
    case 0x32: name = text_get(0x2EBC); break;
    case 0x33: name = text_get(0x2EBD); break;
    case 0x35: name = text_get(0x2EBE); break;
    case 0x36: name = text_get(0x2EBF); break;
    default: name = text_get(-1); break;
    }
    return name;
}
