#include "common.h"
#include "names/game.h"

typedef struct IconSource {
    char pad0[8];
    s32 source;
} IconSource;

// Return the word at +8.
s32 icon_source_get(IconSource *arg0) {
    return arg0->source;
}
