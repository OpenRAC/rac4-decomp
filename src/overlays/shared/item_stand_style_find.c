#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct { s32 key; s32 f4; s32 f8; } ItemStandStyle;
extern ItemStandStyle item_stand_styles[];
extern ItemStandStyle item_stand_style_payloads[];

// Find the 12-byte entry whose key matches, return its payload (entry 0 if none).
ItemStandStyle *item_stand_style_find(s32 key) {
    s32 found = 0;
    s32 i;
    for (i = 0; i < 16; i++) {
        if (item_stand_styles[i].key == key) {
            found = i;
            break;
        }
    }
    return &item_stand_style_payloads[found];
}
